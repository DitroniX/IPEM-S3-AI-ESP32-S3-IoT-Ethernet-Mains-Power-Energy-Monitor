/*
  Dave Williams, DitroniX 2019-2026 (ditronix.net)
  IPEM S3-AI - ESP32-S3 | ATM90E36A | WiFi 2.4 | Ethernet (W5500 with PoE) | RS-485 | DS3231SN RTC | IoT Mains Power Energy Monitor
  IPEM S3-AI standalone OneWire temperature test.

  Board: ESP32S3 Dev Module. Serial monitor: 115200 baud.
  Required onboard jumpers for OneWire:
  - OPTO GND OFF (JP35 open).
  - JP3 1+2 routes 3.3 V to OUT2 for probe VDD.
  - JP2 1+2 routes GP39 (OPTO_PWM) to OUT1 for probe DQ.

  Connect probe GND to board GND separately.
  Fit a 1 kOhm to 2.2 kOhm pull-up between 3V3 and GP39 data (DQ).
  On rev 104, check the R37 pull-down and confirm DQ idles near 3.3 V
  with the fixture connected. The default is a three-wire powered probe.

  Remember!
  - Set the BOARD to Use ESP32S3 Dev Module (or similar).
  - You can also set the BAUD rate up to 921600 to speed up flashing.
  - The SDK does NOT need external power to flash.  It will take Power from the USB 5V.
  - The Serial Monitor is configured for BAUD 115200

  The purpose of this test code is to cycle through the various main functions of the board as part of bring up testing.

  This test code is OPEN SOURCE and formatted for easier viewing.  Although is is not intended for real world use, it may be freely used, or modified as needed.
  It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

  For board configuration, see https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Arduino-IDE

  Further information, details and examples can be found on our website or github.com/DitroniX

  * ditronix.net
  * github.com/DitroniX
  * github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
  * github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki
  * hackster.io/DitroniX/ipem-s3-ai-esp32-s3-atm90e36a-iot-ethernet-mains-pwr-monitor-698f14
*/

// IPEM S3-AI OneWire temperature test - GP39 (OPTO_PWM)
// Jumpers: OPTO GND OFF | JP3 1+2 | JP2 1+2
// ROM 28 28 48 CA 00 00 00 FC
// PASS - DS18B20: 20.75 C / 69.35 F
// ROM 28 28 48 CA 00 00 00 FC
// PASS - DS18B20: 20.69 C / 69.24 F

#include <Arduino.h>
#include <hal/gpio_ll.h>

namespace
{
constexpr uint8_t OneWirePin = 39; // GP39, OPTO_PWM on the IPEM S3-AI.
constexpr unsigned long MonitorBaud = 115200;
constexpr unsigned long ConversionMs = 1000;
constexpr unsigned long ScanPauseMs = 250;
// Use externally powered probes with JP3 1+2. Enable only for parasite wiring.
constexpr bool ParasitePower = false;
portMUX_TYPE busTiming = portMUX_INITIALIZER_UNLOCKED;

// The released bus is pulled high externally. A probe acknowledges reset by
// pulling it low, then releases it again before the next time slot.
bool resetBus()
{
  portENTER_CRITICAL(&busTiming);
  gpio_ll_set_level(&GPIO, OneWirePin, 0);
  delayMicroseconds(480);
  gpio_ll_set_level(&GPIO, OneWirePin, 1);
  delayMicroseconds(70);
  const bool present = gpio_ll_get_level(&GPIO, OneWirePin) == 0;
  portEXIT_CRITICAL(&busTiming);
  delayMicroseconds(410);
  return present && gpio_ll_get_level(&GPIO, OneWirePin) != 0;
}

void writeBit(bool value, bool powerAfter = false)
{
  portENTER_CRITICAL(&busTiming);
  gpio_ll_set_level(&GPIO, OneWirePin, 0);
  delayMicroseconds(value ? 6 : 60);
  gpio_ll_set_level(&GPIO, OneWirePin, 1);
  if (powerAfter)
    gpio_ll_od_disable(&GPIO, OneWirePin); // Strong pull-up for parasite power.
  portEXIT_CRITICAL(&busTiming);
  delayMicroseconds(value ? 64 : 10);
}

bool readBit()
{
  portENTER_CRITICAL(&busTiming);
  gpio_ll_set_level(&GPIO, OneWirePin, 0);
  delayMicroseconds(3);
  gpio_ll_set_level(&GPIO, OneWirePin, 1);
  // Sample about 12 us from the falling edge, inside the 15 us window.
  delayMicroseconds(9);
  const bool value = gpio_ll_get_level(&GPIO, OneWirePin) != 0;
  portEXIT_CRITICAL(&busTiming);
  delayMicroseconds(55);
  return value;
}

// OneWire transmits the least-significant bit first.
void writeByte(uint8_t value, bool powerAfter = false)
{
  for (unsigned bit = 0; bit < 8; ++bit)
  {
    writeBit(value & 1u, powerAfter && bit == 7);
    value >>= 1;
  }
}

uint8_t readByte()
{
  uint8_t value = 0;
  for (unsigned bit = 0; bit < 8; ++bit)
    value |= static_cast<uint8_t>(readBit()) << bit;
  return value;
}

// Dallas/Maxim CRC-8 applies to the ROM address and the scratchpad.
uint8_t busCrc(const uint8_t *data, size_t size)
{
  uint8_t crc = 0;
  while (size--)
  {
    crc ^= *data++;
    for (unsigned bit = 0; bit < 8; ++bit)
      crc = (crc >> 1) ^ ((crc & 1u) ? 0x8C : 0);
  }
  return crc;
}

// Search ROM: follow the previous branch up to the last discrepancy, then
// take its alternate branch. A zero discrepancy after a read ends the scan.
bool findProbe(uint8_t (&rom)[8], unsigned &discrepancy)
{
  if (!resetBus())
    return false;
  writeByte(0xF0);

  unsigned lastZero = 0;
  for (unsigned position = 1; position <= 64; ++position)
  {
    const bool bit = readBit();
    const bool complement = readBit();
    if (bit && complement)
      return false;

    uint8_t &part = rom[(position - 1) / 8];
    const uint8_t mask = 1u << ((position - 1) % 8);
    bool direction = bit;
    if (!bit && !complement)
    {
      direction = position < discrepancy ? (part & mask) != 0 : position == discrepancy;
      if (!direction)
        lastZero = position;
    }

    if (direction)
      part |= mask;
    else
      part &= ~mask;
    writeBit(direction);
  }
  discrepancy = lastZero;
  return true;
}

// Match ROM selects one probe even when several share the bus.
bool selectProbe(const uint8_t (&rom)[8])
{
  if (!resetBus())
    return false;
  writeByte(0x55);
  for (const auto part : rom)
    writeByte(part);
  return true;
}

void reportProbe(const uint8_t (&rom)[8])
{
  Serial.print("ROM");
  for (const auto part : rom)
    Serial.printf(" %02X", static_cast<unsigned>(part));
  Serial.println();

  const uint8_t romCrc = busCrc(rom, 7);
  if (romCrc != rom[7])
  {
    Serial.printf("FAIL - ROM CRC mismatch (read %02X, expected %02X)\n", static_cast<unsigned>(rom[7]), static_cast<unsigned>(romCrc));
    return;
  }

  const char *family = rom[0] == 0x10 ? "DS18S20/DS1820"
                       : rom[0] == 0x28 ? "DS18B20"
                       : rom[0] == 0x22 ? "DS1822" : nullptr;
  if (!family)
  {
    Serial.println("FAIL - unsupported temperature sensor family");
    return;
  }

  if (!selectProbe(rom))
  {
    Serial.println("FAIL - probe did not acknowledge reset");
    return;
  }
  writeByte(0x44, ParasitePower); // Convert T.
  delay(ConversionMs);
  gpio_ll_od_enable(&GPIO, OneWirePin); // Release the strong pull-up before reset.

  if (!selectProbe(rom))
  {
    Serial.println("FAIL - probe disappeared after conversion");
    return;
  }
  writeByte(0xBE); // Read scratchpad.
  uint8_t data[9];
  for (auto &value : data)
    value = readByte();
  const uint8_t scratchpadCrc = busCrc(data, 8);
  if (scratchpadCrc != data[8])
  {
    Serial.printf("FAIL - scratchpad CRC mismatch (read %02X, expected %02X)\n",
                  static_cast<unsigned>(data[8]), static_cast<unsigned>(scratchpadCrc));
    Serial.print("Scratchpad:");
    for (const auto value : data)
      Serial.printf(" %02X", static_cast<unsigned>(value));
    Serial.println();
    return;
  }

  // Decode the signed temperature. DS18S20 uses half-degree counts.
  int32_t raw = static_cast<int16_t>((static_cast<uint16_t>(data[1]) << 8) | data[0]);
  if (rom[0] == 0x10)
  {
    raw *= 8;
    if (data[7] == 0x10)
      raw = (raw & ~0x0F) + 12 - data[6];
  }
  else
  {
    // Mask unused bits at 9-, 10- or 11-bit resolution.
    const unsigned unusedBits = 3 - ((data[4] >> 5) & 3u);
    raw &= ~static_cast<int32_t>((1u << unusedBits) - 1);
  }

  const float celsius = raw / 16.0f;
  Serial.printf("PASS - %s: %.2f C / %.2f F\n", family, celsius, celsius * 1.8f + 32.0f);
}
}

void setup()
{
  Serial.begin(MonitorBaud);
  pinMode(OneWirePin, OUTPUT_OPEN_DRAIN);
  gpio_ll_set_level(&GPIO, OneWirePin, 1);
  Serial.println("\nIPEM S3-AI OneWire temperature test - GP39 (OPTO_PWM)");
  Serial.println("Jumpers: OPTO GND OFF | JP3 1+2 | JP2 1+2");
}

void loop()
{
  if (!gpio_ll_get_level(&GPIO, OneWirePin))
  {
    Serial.println("FAIL - GP39 idle low; check pull-up, jumpers and probe wiring");
    delay(ScanPauseMs);
    return;
  }
  uint8_t rom[8] = {};
  unsigned discrepancy = 0;
  bool found = false;
  do
  {
    if (!findProbe(rom, discrepancy))
      break;
    found = true;
    reportProbe(rom);
  } while (discrepancy != 0);

  if (!found)
    Serial.println("FAIL - no OneWire probe found on GP39 (OPTO_PWM)");
  delay(ScanPauseMs);
}
