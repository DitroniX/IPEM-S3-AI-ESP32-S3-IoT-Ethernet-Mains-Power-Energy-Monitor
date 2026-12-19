/*
  Dave Williams, DitroniX 2019-2026 (ditronix.net)
  IPEM S3-AI production bring-up and test firmware for rev 104.
  Run on assembled boards before packaging and shipping.

  Firmware checks:
  - ATM90E36A register status and three-phase RMS measurements.
  - ADS1115, TMP102, EEPROM and RTC over I2C.
  - Ethernet DHCP and two gateway pings, OneWire CRC and microSD read/write.
  - Optional 0.9-inch OLED with live voltage and current for all three phases.
  - One PASS/FAIL/SKIP report per reset, with fixture checks listed separately.
  See README.md for setup and pass criteria.
  Distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND.
*/
#include "Hardware.h"
#include "EthernetTest.h"
#include "FixtureTests.h"
#include "SensorTests.h"
#include "TestOutput.h"

namespace
{
constexpr char FirmwareVersion[] = "1.2612.03";
ATM90E36A meter;
BoardOled *testDisplay = nullptr;
uint8_t detectedOledAddress = 0;
const char *oledVerdict = "TEST";
bool meterReadingsValid = false;
unsigned long lastOledRefresh = 0;
Adafruit_NeoPixel rgbLed(1, RGB_LED, NEO_GRB + NEO_KHZ800);
constexpr unsigned ChecksumErrorMask = 0x5500; // SysStatus0: CS0Err through CS3Err.

// Hold the normal idle states before exercising the output pins.
void configureBoard()
{
  pinMode(User_Button, INPUT_PULLUP);
  // Deselect every SPI slave before clocking the shared ATM/SD bus.
  pinMode(AtmChipSelect, OUTPUT);
  digitalWrite(AtmChipSelect, HIGH);
  pinMode(SdChipSelect, OUTPUT);
  digitalWrite(SdChipSelect, HIGH);
  // GPIO3 is a strapping pin. Drive it only after the ESP32-S3 has booted.
  pinMode(PanelSdChipSelect, OUTPUT);
  digitalWrite(PanelSdChipSelect, HIGH);
  pinMode(OptoPwmPin, INPUT);
  pinMode(USER_LED, OUTPUT);
  pinMode(ENLP, OUTPUT);
  digitalWrite(USER_LED, HIGH);
  digitalWrite(ENLP, LOW);
  Wire.begin(I2C_SDA, I2C_SCL);
  Serial1.begin(Rs485Baud, SERIAL_8N1, RXLP, TXLP);
}

// Report the configured voltage topology without inferring the wiring from readings.
void printMeterConfiguration()
{
  printTestSection("Hardware Configuration for ATM90E36A");
#if ATM_SPLIT_PHASE
  Serial.println("AC Voltage Inputs:      V1 and V3 - split-phase configuration");
  Serial.println("Split AC Voltage:       Enabled");
  Serial.println("CT Current Clamps:      CT1 and CT3, with CTN for neutral");
#elif ATM_SINGLE_PHASE
  Serial.println("AC Voltage Inputs:      Single phase - V1 gain used for V1, V2 and V3");
  Serial.println("Split AC Voltage:       Disabled");
  Serial.println("CT Current Clamps:      CT1, CT2 and CT3, with CTN for neutral");
#else
  Serial.println("AC Voltage Inputs:      Separate V1, V2 and V3 - three-phase or three single-phase inputs");
  Serial.println("Split AC Voltage:       Disabled");
  Serial.println("CT Current Clamps:      CT1, CT2 and CT3, with CTN for neutral");
#endif
}

// Zero voltage, current or frequency can be valid without bench excitation.
bool testMeter()
{
  printMeterConfiguration();
  meter.begin(LineFreq, PGAGain, VoltageGain1, VoltageGain2, VoltageGain3,
              CurrentGainCT1, CurrentGainCT2, CurrentGainCT3, CurrentGainCTN);
  delay(MeterSettleMs);

  // Status reads can clear latched flags. Print and validate the same snapshot.
  const unsigned sys0 = meter.GetSysStatus0();
  const unsigned sys1 = meter.GetSysStatus1();
  const unsigned energy0 = meter.GetMeterStatus0();
  const unsigned energy1 = meter.GetMeterStatus1();
  Serial.println("\n[Status Values]");
  Serial.printf("System Status:          S0:0x%04X         S1:0x%04X\n", sys0, sys1);
  Serial.printf("Meter Status:           E0:0x%04X         E1:0x%04X\n", energy0, energy1);
  if (!meter.meterConfigurationMatches() || sys0 == 0xFFFF || sys1 == 0xFFFF ||
      energy0 == 0xFFFF || energy1 == 0xFFFF)
  {
    printTestResult("ATM90E36A", false, "SPI/configuration readback");
    return false;
  }
  if (sys0 & ChecksumErrorMask)
  {
    printTestResult("ATM90E36A", false, "checksum flag set");
    return false;
  }

  printTestResult("ATM90E36A", true, "SPI/configuration readback");
  const double v1 = meter.GetLineVoltage1();
  const double v2 = meter.GetLineVoltage2();
  const double v3 = meter.GetLineVoltage3();
  auto noiseFloor = [](double amps) { return fabs(amps) < CurrentNoiseFloorAmps ? 0.0 : amps; };
  const double ct1 = noiseFloor(meter.GetLineCurrentCT1() * CurrentScaleCT1);
  const double ct2 = noiseFloor(meter.GetLineCurrentCT2());
  const double ct3 = noiseFloor(meter.GetLineCurrentCT3());
  const double neutral = noiseFloor(meter.GetLineCurrentCTN());
  const double frequency = meter.GetFrequency();
  const double chipTemperature = meter.GetTemperature();

  printTestSection("Mains RMS Voltage");
  Serial.printf("Voltage 1: %.2f V\nVoltage 2: %.2f V\nVoltage 3: %.2f V\n", v1, v2, v3);
  Serial.println("------------------------------------------------------------");
  Serial.printf("Average Voltage: %.2f V (V1~V2~V3)\n", (v1 + v2 + v3) / 3.0);

  printTestSection("Mains RMS Current");
  Serial.printf("Current CT1: %.2f A\tPower %.0f W\nCurrent CT2: %.2f A\tPower %.0f W\n"
                "Current CT3: %.2f A\tPower %.0f W\nCurrent CTN: %.2f A\n",
                ct1, v1 * ct1, ct2, v2 * ct2, ct3, v3 * ct3, neutral);
  Serial.println("------------------------------------------------------------");
  Serial.printf("Actual Total Current: %.2f A (CT1~CT2~CT3)\n", ct1 + ct2 + ct3);
  Serial.printf("Line Frequency: %.2f Hz\nATM Die Temperature: %.0f C\n", frequency, chipTemperature);
  return true;
}


void updateOledFrame(BoardOled &display)
{
  if constexpr (BOARD_OLED_CONTROLLER == SSH1106_128x64)
    display.update();
  else
  {
    // Write every column, including the right edge, without ending either
    // region at GyverOLED's 16-byte split boundary.
    constexpr int bottom = BOARD_OLED_CONTROLLER == SSD1306_128x32 ? 31 : 63;
    display.update(0, 0, 126, bottom);
    display.update(127, 0, 127, bottom);
  }
}

bool oledResponds(uint8_t address)
{
  Wire.beginTransmission(address);
  if (Wire.endTransmission() == 0)
    return true;

  // This panel can NACK the first address probe after the bus has been idle.
  delay(2);
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

// Send the SSD1306 command stream and verify that the panel acknowledges it.
bool sendOledCommands(uint8_t address, const uint8_t *commands, size_t size)
{
  for (unsigned attempt = 0; attempt < 3; ++attempt)
  {
    Wire.beginTransmission(address);
    Wire.write(0x00);
    const size_t queued = Wire.write(commands, size);
    const uint8_t result = Wire.endTransmission();
    if (queued == size && result == 0)
      return true;
    delay(2);
  }
  return false;
}

bool initializeSsd1306(uint8_t address)
{
  constexpr bool is32Rows = BOARD_OLED_CONTROLLER == SSD1306_128x32;
  // Match the standalone test: configure geometry and the charge pump
  // while the display is off. Enable the panel after loading the first frame.
  constexpr uint8_t init[] = {
      0xAE,                          // Display off.
      0xD5, 0x80,                    // Display clock.
      0xA8, is32Rows ? 0x1F : 0x3F,  // Multiplex ratio.
      0xD3, 0x00, 0x40,              // Zero display offset and start line.
      0x8D, 0x14,                    // Internal charge pump.
      0x20, 0x01,                    // Vertical RAM addressing for GyverOLED.
      0xA1, 0xC8,                    // Segment remap and COM scan direction.
      0xDA, is32Rows ? 0x02 : 0x12,  // COM pin configuration.
      0x81, 0x7F,                    // Text contrast.
      0xD9, 0xF1,                    // Precharge with internal charge pump.
      0xDB, 0x40,                    // VCOMH deselect level.
      0x2E, 0xA6                     // Disable scroll and select normal polarity.
  };
  return sendOledCommands(address, init, sizeof(init));
}

// Probe the configured addresses and keep the selected display for live updates.
BoardOled *showOledTestMessage()
{
  for (const uint8_t address : OledAddresses)
  {
    if (!oledResponds(address))
      continue;

    detectedOledAddress = address;
    Serial.printf("OLED detected at 0x%02X\n", static_cast<unsigned>(address));
    static BoardOled display(address);
    if constexpr (BOARD_OLED_CONTROLLER == SSH1106_128x64)
      display.init(I2C_SDA, I2C_SCL);
    else if (!initializeSsd1306(address))
    {
      Serial.println("OLED initialization command failed");
      return nullptr;
    }
    display.clear();
    display.setScale(2);
    display.setCursor(0, 0);
    display.print("IPEM S3AI");
    display.setCursor(0, 2);
    display.print("Test");
    updateOledFrame(display);
    if constexpr (BOARD_OLED_CONTROLLER != SSH1106_128x64)
    {
      constexpr uint8_t showText[] = {0xA4, 0xAF}; // Show RAM and turn the panel on.
      if (!sendOledCommands(address, showText, sizeof(showText)))
      {
        Serial.println("OLED display-on command failed");
        return nullptr;
      }
      Serial.println("OLED display-on command acknowledged");
    }
    return &display;
  }
  return nullptr;
}

// The default 128x32 display has four rows at scale 1. Keep the first
// row for the board verdict and pair each voltage with its phase current.
void refreshOled()
{
  lastOledRefresh = millis();
  testDisplay->setScale(1);
  testDisplay->setCursor(0, 0);
  testDisplay->printf("IPEM S3AI %s   ", oledVerdict);

  if (meterReadingsValid)
  {
    const double voltage[] = {meter.GetLineVoltage1(), meter.GetLineVoltage2(), meter.GetLineVoltage3()};
    const double current[] = {
        meter.GetLineCurrentCT1() * CurrentScaleCT1,
        meter.GetLineCurrentCT2(),
        meter.GetLineCurrentCT3(),
    };
    for (unsigned index = 0; index < 3; ++index)
    {
      testDisplay->setCursor(0, index + 1);
      testDisplay->printf("L%u %6.1fV %6.2fA   ", index + 1, voltage[index], current[index]);
    }
  }
  else
  {
    testDisplay->setCursor(0, 1);
    testDisplay->print("Meter unavailable");
  }
  if (!oledResponds(detectedOledAddress))
    return;
  updateOledFrame(*testDisplay);
}

// Outputs without readback need visual inspection or a serial peer.
void exerciseOutputs()
{
  rgbLed.begin();
  rgbLed.clear();
  rgbLed.show();

  // GPIO39 is a shared connector. Drive it only in opto/PWM mode.
  if (!TestOneWire)
  {
    pinMode(OptoPwmPin, OUTPUT);
    digitalWrite(OptoPwmPin, HIGH);
    delay(OptoPulseMs);
    digitalWrite(OptoPwmPin, LOW);
  }

  // Keep the transmitter enabled until the UART has shifted the last byte.
  digitalWrite(ENLP, HIGH);
  Serial1.println("IPEM S3-AI RS-485 test");
  Serial1.flush();
  digitalWrite(ENLP, LOW);
}
}

void setup()
{
  Serial.begin(MONITOR_BAUD, SERIAL_8N1);
  delay(250);
  printTestSection("IPEM S3-AI bring-up");
  Serial.printf("Firmware v%s\n", FirmwareVersion);
  configureBoard();
  if (EnableOled)
    delay(1000); // Allow the optional panel to power up before probing.
  testDisplay = EnableOled ? showOledTestMessage() : nullptr;

  meterReadingsValid = testMeter();
  if (testDisplay)
  {
    testDisplay->clear(); // Leave the splash screen as soon as the meter is ready.
    refreshOled();
  }

  printTestSection("I2C devices");
  const SensorResults sensors = runSensorTests();

  printTestSection("W5500 Ethernet");
  const bool ethernetPassed = TestEthernet && runEthernetTest(sensors.vdc);
  if (!TestEthernet)
    Serial.println("SKIP  W5500 Ethernet - disabled in BoardConfig.h");

  printTestSection("Fixture interfaces");
  const bool oneWirePassed = TestOneWire && runOneWireTest();
  constexpr char OnboardSdName[] = "Onboard microSD";
  constexpr char PanelSdName[] = "Display panel microSD";
  const auto onboardSd = TestMicroSd ? runMicroSdTest(OnboardSdName, SdChipSelect)
                                     : MicroSdResult::Skipped;
  const auto panelSd = RequirePanelMicroSd ? runMicroSdTest(PanelSdName, PanelSdChipSelect)
                                           : MicroSdResult::Skipped;

  printTestSection("Manual checks");
  if (testDisplay)
    Serial.println("CHECK OLED - verify board result and live phase readings");
  else
    Serial.println(EnableOled ? "SKIP  OLED - optional display absent" : "SKIP  OLED - disabled");
  Serial.println("CHECK GPIO2 LED and dim blue RGB heartbeat");
  if (!TestOneWire)
    Serial.println("CHECK opto/PWM output pulse");
  Serial.println("CHECK USER and RESET buttons, PoE power and connector fixtures");
  Serial.println("CHECK RS-485 - verify the test message at the receiver");
  Serial.println("INFO USB-C UART - serial output active; host connection is not detectable");
  exerciseOutputs();

  // Keep the execution order independent of the summary order.
  const struct
  {
    const char *name;
    bool passed;
    bool skipped = false;
  } results[] = {
      {"ATM90E36A", meterReadingsValid},
      {"ADS1115", sensors.adc},
      {"TMP102", sensors.temperature},
      {"24LC64 EEPROM", sensors.eeprom},
      {"DS3231SN RTC", sensors.rtc},
      {"W5500 Ethernet", ethernetPassed,
       !TestEthernet || (!ethernetPassed && ethernetNoPhysicalLink())},
      {"OneWire DS18B20", oneWirePassed, !TestOneWire},
      {OnboardSdName, onboardSd == MicroSdResult::Passed,
       onboardSd == MicroSdResult::Skipped || onboardSd == MicroSdResult::NoCard ||
           onboardSd == MicroSdResult::Unavailable},
      {PanelSdName, panelSd == MicroSdResult::Passed, panelSd == MicroSdResult::Skipped},
  };

  unsigned passed = 0;
  unsigned failed = 0;
  unsigned skipped = 0;
  for (const auto &result : results)
  {
    skipped += result.skipped;
    passed += !result.skipped && result.passed;
    failed += !result.skipped && !result.passed;
  }

  printTestSection("Board summary");
  for (const auto &result : results)
    if (!result.skipped && !result.passed)
      printTestResult(result.name, false);

  const char *supplyNote = "unavailable";
  if (!isnan(sensors.vdc))
  {
    if (sensors.vdc >= 4.5f && sensors.vdc <= 5.0f)
      supplyNote = "USB input range (approx. 4.5-5 V)";
    else if (sensors.vdc < 11.0f)
      supplyNote = "external DC input range (approx. 5-11 V)";
    else if (sensors.vdc <= 13.0f)
      supplyNote = "PoE or 12 V DC input range (approx. 11-13 V)";
    else
      supplyNote = "external DC or AC input range (>13 V)";
  }
  Serial.printf("VDC %.2f V | Supply indication: %s\n", sensors.vdc, supplyNote);

  if (EnableSerialColours) Serial.print(failed ? "\033[31m" : "\033[32m");
  Serial.printf("\n%s  Overall - %u passed | %u skipped | %u failed",
                failed ? "FAIL" : "PASS", passed, skipped, failed);
  if (EnableSerialColours) Serial.print("\033[0m");
  Serial.println();
  if (failed)
    Serial.println("       Please try pressing RESET/restart and run the test again.");

  if (skipped)
  {
    printTestSection("Skipped checks");
    for (const auto &result : results)
      if (result.skipped)
        Serial.printf("SKIP  %s\n", result.name);
  }

  if (passed)
    printTestSection("Passed checks");
  for (const auto &result : results)
    if (!result.skipped && result.passed)
      printTestResult(result.name, true);

  Serial.println("------------------------------------------------------------");
  Serial.printf("TEST COMPLETED - %s\n", failed ? "FAILURES PRESENT" : "ALL CHECKS COMPLETE");

  oledVerdict = failed ? "FAIL" : "PASS";
  if (testDisplay)
    refreshOled();
}

void loop()
{
  // Keep the display and heartbeat active without rerunning the fixture tests.
  if (testDisplay && meterReadingsValid && millis() - lastOledRefresh >= OledRefreshMs)
    refreshOled();

  static const unsigned long started = millis();
  static bool wasOn = false;
  const bool on = (millis() - started) % HeartbeatPeriodMs < HeartbeatOnMs;
  if (on != wasOn)
  {
    digitalWrite(USER_LED, on ? LOW : HIGH);
    rgbLed.setPixelColor(0, rgbLed.Color(0, 0, on ? HeartbeatBlue : 0));
    rgbLed.show();
    wasOn = on;
  }
  delay(10);
}
