#include <Arduino.h>
#include <SD.h>
#include <esp_log.h>
#include <SPI.h>
#include <esp_random.h>
#include <hal/gpio_ll.h>
#include <string.h>

#include "BoardConfig.h"
#include "FixtureTests.h"
#include "TestOutput.h"

namespace
{
// Match the standalone Arduino sketch on the powered GP39 fixture.
constexpr unsigned long OneWireConversionMs = 1000;
portMUX_TYPE oneWireTiming = portMUX_INITIALIZER_UNLOCKED;

// GPIO39 remains open drain throughout the test. HIGH releases the line
// so the external pull-up and sensor can control the bus.
bool resetOneWire()
{
  portENTER_CRITICAL(&oneWireTiming);
  gpio_ll_set_level(&GPIO, OptoPwmPin, 0);
  delayMicroseconds(480);
  gpio_ll_set_level(&GPIO, OptoPwmPin, 1);
  delayMicroseconds(70);
  const bool present = gpio_ll_get_level(&GPIO, OptoPwmPin) == 0;
  portEXIT_CRITICAL(&oneWireTiming);
  delayMicroseconds(410);
  return present && gpio_ll_get_level(&GPIO, OptoPwmPin) != 0;
}

// Protect slot timing from interrupts until the line has been sampled or released.
void writeOneWire(uint8_t value)
{
  for (unsigned bit = 0; bit < 8; ++bit)
  {
    const bool one = value & 1;
    portENTER_CRITICAL(&oneWireTiming);
    gpio_ll_set_level(&GPIO, OptoPwmPin, 0);
    delayMicroseconds(one ? 6 : 60);
    gpio_ll_set_level(&GPIO, OptoPwmPin, 1);
    portEXIT_CRITICAL(&oneWireTiming);
    delayMicroseconds(one ? 64 : 10);
    value >>= 1;
  }
}

uint8_t readOneWire()
{
  uint8_t value = 0;
  for (unsigned bit = 0; bit < 8; ++bit)
  {
    portENTER_CRITICAL(&oneWireTiming);
    gpio_ll_set_level(&GPIO, OptoPwmPin, 0);
    delayMicroseconds(3);
    gpio_ll_set_level(&GPIO, OptoPwmPin, 1);
    // Sample about 12 us from the falling edge, within the 15 us window.
    delayMicroseconds(9);
    const bool one = gpio_ll_get_level(&GPIO, OptoPwmPin) != 0;
    portEXIT_CRITICAL(&oneWireTiming);
    value |= static_cast<uint8_t>(one) << bit;
    delayMicroseconds(55);
  }
  return value;
}

// Dallas/Maxim CRC-8, reflected polynomial 0x8C.
uint8_t oneWireCrc(const uint8_t *bytes, size_t count)
{
  uint8_t crc = 0;
  while (count--)
  {
    crc ^= *bytes++;
    for (unsigned bit = 0; bit < 8; ++bit)
      crc = (crc >> 1) ^ ((crc & 1) ? 0x8C : 0);
  }
  return crc;
}

bool readProbe(float &celsius)
{
  if (!resetOneWire())
    return false;

  // The fixture has exactly one powered DS18B20; Read ROM identifies it.
  writeOneWire(0x33);
  uint8_t rom[8];
  for (auto &value : rom)
    value = readOneWire();
  const uint8_t romCrc = oneWireCrc(rom, 7);
  if (romCrc != rom[7])
  {
    Serial.printf("  ROM CRC mismatch (read %02X, expected %02X)\n",
                  static_cast<unsigned>(rom[7]), static_cast<unsigned>(romCrc));
    return false;
  }
  if (rom[0] != 0x28 || !resetOneWire())
    return false;

  writeOneWire(0xCC); // Skip ROM, valid for the single-probe fixture.
  writeOneWire(0x44); // Convert T with power supplied at the probe's VDD lead.
  delay(OneWireConversionMs);
  if (!resetOneWire())
    return false;

  writeOneWire(0xCC);
  writeOneWire(0xBE); // Read scratchpad.
  uint8_t scratchpad[9];
  for (auto &value : scratchpad)
    value = readOneWire();

  const uint8_t scratchpadCrc = oneWireCrc(scratchpad, 8);
  if (scratchpadCrc != scratchpad[8])
  {
    Serial.printf("  Scratchpad CRC mismatch (read %02X, expected %02X)\n",
                  static_cast<unsigned>(scratchpad[8]), static_cast<unsigned>(scratchpadCrc));
    Serial.print("  Scratchpad:");
    for (const auto value : scratchpad)
      Serial.printf(" %02X", static_cast<unsigned>(value));
    Serial.println();
    return false;
  }
  if ((scratchpad[4] & 0x9F) != 0x1F)
    return false;

  const uint16_t raw = (static_cast<uint16_t>(scratchpad[1]) << 8) | scratchpad[0];
  const unsigned unusedBits = 3 - ((scratchpad[4] >> 5) & 0x03);
  const uint16_t mask = static_cast<uint16_t>((1u << unusedBits) - 1);
  celsius = static_cast<int16_t>(raw & ~mask) / 16.0f;
  return celsius >= -55.0f && celsius <= 125.0f;
}
}

// Set OPTO GND OFF (JP35 open), JP3 1+2 (3V3 to OUT2) and JP2 1+2 (GP39 to OUT1).
// Fit a 1 kOhm to 2.2 kOhm pull-up between 3V3 and GP39 data.
// Connect probe ground separately to board GND.
bool runOneWireTest()
{
  pinMode(OptoPwmPin, OUTPUT_OPEN_DRAIN);
  gpio_ll_set_level(&GPIO, OptoPwmPin, 1);
  // Let the external pull-up restore the idle-high level before sampling.
  delay(2);
  float celsius = 0;
  const bool idleHigh = gpio_ll_get_level(&GPIO, OptoPwmPin) != 0;
  const bool passed = idleHigh && readProbe(celsius);
  pinMode(OptoPwmPin, INPUT);

  if (!idleHigh)
    Serial.println("  GP39 idle low; check pull-up, jumpers and probe wiring");

  printTestResult("OneWire DS18B20", passed, passed ? "ROM and scratchpad CRC valid"
                                                  : "no valid probe reading on OPTO_PWM");
  if (passed)
    Serial.printf("  Probe %.2f C\n", celsius);
  return passed;
}

namespace
{
// Use an unused 8.3 name so the test never truncates a pre-existing file.
const char *verifyCardReadWrite()
{
  char path[14]; // "/" + eight hex digits + ".TST" + NUL.
  bool available = false;
  for (unsigned attempt = 0; attempt < 4 && !available; ++attempt)
  {
    snprintf(path, sizeof(path), "/%08lX.TST", static_cast<unsigned long>(esp_random()));
    available = !SD.exists(path);
  }
  if (!available)
    return "could not reserve a test filename";

  uint8_t expected[512];
  esp_fill_random(expected, sizeof(expected));
  File file = SD.open(path, FILE_WRITE);
  const bool written = file && file.write(expected, sizeof(expected)) == sizeof(expected);
  file.close();

  const char *failure = nullptr;
  if (!written)
    failure = "test file write failed";
  else
  {
    // Reopen to verify the saved sector-sized payload and exact length.
    uint8_t actual[sizeof(expected)];
    file = SD.open(path, FILE_READ);
    if (!file || file.size() != sizeof(expected) ||
        file.read(actual, sizeof(actual)) != sizeof(actual) ||
        memcmp(expected, actual, sizeof(actual)) != 0)
      failure = "test file readback failed";
    file.close();
  }

  if ((written || SD.exists(path)) && !SD.remove(path))
  {
    Serial.printf("  Could not remove test file %s\n", path);
    if (!failure)
      failure = "test file cleanup failed";
  }
  return failure;
}
}

MicroSdResult runMicroSdTest(const char *device, uint8_t chipSelect)
{
  // Mount one card at a time. Leave the meter and the other slot deselected.
  // A missing card is an expected condition; hide low-level SD driver noise.
  esp_log_level_set("sd_diskio", ESP_LOG_NONE);
  if (!SD.begin(chipSelect, SPI, SdSpiHz))
  {
    digitalWrite(chipSelect, HIGH);
    Serial.printf("NO  %s - no card detected\n", device);
    return MicroSdResult::NoCard;
  }

  const char *failure = verifyCardReadWrite();
  const double cardMb = static_cast<double>(SD.cardSize()) / (1024.0 * 1024.0);
  const double usedMb = static_cast<double>(SD.usedBytes()) / (1024.0 * 1024.0);
  const double totalMb = static_cast<double>(SD.totalBytes()) / (1024.0 * 1024.0);
  SD.end();
  digitalWrite(chipSelect, HIGH);
  if (failure)
  {
    Serial.printf("WARN  %s - card detected, but %s\n", device, failure);
    return MicroSdResult::Unavailable;
  }
  printTestResult(device, true, "512-byte write/read/delete verified");
  Serial.printf("  Capacity %.1f MB | Filesystem %.1f MB used of %.1f MB\n",
                cardMb, usedMb, totalMb);
  return MicroSdResult::Passed;
}
