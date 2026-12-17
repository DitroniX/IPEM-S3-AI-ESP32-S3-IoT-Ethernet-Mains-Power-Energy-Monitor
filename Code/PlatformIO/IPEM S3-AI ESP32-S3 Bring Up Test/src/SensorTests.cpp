// IPEM S3-AI I2C tests adapted from the DitroniX Arduino examples.
#include <Arduino.h>
#include <Wire.h>
#include <ADS1115_WE.h>
#include <SparkFunTMP102.h>

#include "SensorTests.h"
#include "BoardConfig.h"
#include "TestOutput.h"

namespace
{
constexpr uint8_t AdcConversionRegister = 0x00;
constexpr uint8_t AdcConfigRegister = 0x01;
constexpr uint16_t AdcConfigMask = 0x7FE0; // MUX, gain, mode and sample rate.
constexpr unsigned AdcReadAttempts = 3;
constexpr unsigned long AdcRetryDelayMs = 2;
constexpr uint8_t RtcSecondsRegister = 0x00;
constexpr uint8_t RtcStatusRegister = 0x0F;
constexpr uint8_t OscillatorStopFlag = 0x80;
constexpr float AdcVoltsPerCount = 4.096f / 32768.0f;

// Send the register or memory pointer, then read without releasing the I2C bus.
bool readI2c(uint8_t device, const uint8_t *pointer, size_t pointerSize,
             uint8_t *data, size_t size)
{
  Wire.beginTransmission(device);
  Wire.write(pointer, pointerSize);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(device, size) != size)
    return false;

  for (size_t index = 0; index < size; ++index)
    data[index] = Wire.read();
  return true;
}

// Check the returned byte count. A failed read cannot count as a zero-volt sample.
bool readAdcWord(uint8_t reg, uint16_t &value)
{
  for (unsigned attempt = 0; attempt < AdcReadAttempts; ++attempt)
  {
    uint8_t bytes[2];
    if (readI2c(AdcAddress, &reg, 1, bytes, sizeof(bytes)))
    {
      value = (static_cast<uint16_t>(bytes[0]) << 8) | bytes[1];
      return true;
    }
    delay(AdcRetryDelayMs);
  }
  return false;
}

bool averageAdc(ADS1115_WE &adc, ADS1115_MUX channel, const char *input, float &volts)
{
  // The library selects the channel and waits for its first settled conversion.
  adc.setCompareChannels(channel);
  const uint16_t expected = static_cast<uint16_t>(channel) | ADS1115_RANGE_4096 |
                            ADS1115_CONTINUOUS | ADS1115_128_SPS;
  uint16_t config;
  if (!readAdcWord(AdcConfigRegister, config))
  {
    Serial.printf("  ADS1115 %s: configuration register unreadable\n", input);
    return false;
  }
  if ((config & AdcConfigMask) != expected)
  {
    Serial.printf("  ADS1115 %s: configuration 0x%04X, expected 0x%04X under mask 0x%04X\n",
                  input, static_cast<unsigned>(config), static_cast<unsigned>(expected),
                  static_cast<unsigned>(AdcConfigMask));
    return false;
  }

  int32_t sum = 0;
  for (unsigned sample = 0; sample < AverageSamples; ++sample)
  {
    uint16_t value;
    if (!readAdcWord(AdcConversionRegister, value))
    {
      Serial.printf("  ADS1115 %s: conversion %u/%u unreadable after %u attempts\n",
                    input, sample + 1, AverageSamples, AdcReadAttempts);
      return false;
    }
    sum += static_cast<int16_t>(value);
    delay(SampleDelayMs);
  }
  volts = sum * AdcVoltsPerCount / AverageSamples;
  return true;
}

// VIN and the auxiliary inputs use separate resistor-divider ratios.
bool testAdc(float &vdc)
{
  vdc = NAN;
  ADS1115_WE adc(&Wire, AdcAddress);
  bool initialized = false;
  for (unsigned attempt = 0; attempt < AdcReadAttempts && !initialized; ++attempt)
  {
    initialized = adc.init();
    if (!initialized)
      delay(AdcRetryDelayMs);
  }
  if (!initialized)
  {
    printTestResult("ADS1115", false, "I2C initialization failed");
    Serial.printf("  Configured address 0x%02X, SDA GPIO%u, SCL GPIO%u\n",
                  static_cast<unsigned>(AdcAddress), static_cast<unsigned>(I2C_SDA),
                  static_cast<unsigned>(I2C_SCL));
    return false;
  }

  adc.setVoltageRange_mV(ADS1115_RANGE_4096);
  adc.setConvRate(ADS1115_128_SPS);
  adc.setMeasureMode(ADS1115_CONTINUOUS);

  const ADS1115_MUX channels[] = {ADS1115_COMP_0_GND, ADS1115_COMP_1_GND,
                                 ADS1115_COMP_2_GND, ADS1115_COMP_3_GND};
  const char *const inputs[] = {"VIN", "ADC1", "ADC2", "ADC3"};
  float volts[4];
  for (unsigned index = 0; index < 4; ++index)
  {
    if (!averageAdc(adc, channels[index], inputs[index], volts[index]))
    {
      printTestResult("ADS1115", false, "channel validation failed");
      return false;
    }
  }

  float scaled[4];
  for (unsigned index = 0; index < 4; ++index)
  {
    const float value = volts[index] * (index == 0 ? VinScale : InputScale) + DiodeDrop;
    scaled[index] = value < (index == 0 ? 0.010f : 0.65f) ? 0.0f : value;
  }
  vdc = scaled[0];

  printTestResult("ADS1115", true, "configuration and conversions verified");
  Serial.printf("  %u samples per channel\n", AverageSamples);
  Serial.printf("  Raw V     VIN %.3f | ADC1 %.3f | ADC2 %.3f | ADC3 %.3f\n",
                volts[0], volts[1], volts[2], volts[3]);
  Serial.printf("  Scaled V  VIN %.2f | ADC1 %.2f | ADC2 %.2f | ADC3 %.2f\n",
                scaled[0], scaled[1], scaled[2], scaled[3]);
  return true;
}

bool testTemperature()
{
  TMP102 temperature;
  if (!temperature.begin(TemperatureAddress, Wire))
  {
    printTestResult("TMP102", false, "no response at 0x4A");
    return false;
  }

  temperature.wakeup();
  delay(300); // Allow a fresh conversion before using the library's decoded result.
  const float celsius = temperature.readTempC();
  const bool passed = isfinite(celsius) && celsius >= -55.0f && celsius <= 150.0f;
  printTestResult("TMP102", passed, passed ? nullptr : "invalid temperature reading");
  if (passed)
    Serial.printf("  PCB %.2f C | %.2f F\n", celsius, celsius * 1.8f + 32.0f);
  return passed;
}

// The 24LC64 uses a 16-bit memory pointer. No stored bytes are written.
bool testEeprom()
{
  const uint8_t address[] = {0x00, 0x00};
  uint8_t data[8];
  const bool passed = readI2c(EepromAddress, address, sizeof(address), data, sizeof(data));
  printTestResult("24LC64 EEPROM", passed, passed ? "read 8 bytes" : "read failed at 0x50");
  return passed;
}

// Decode packed BCD and reject values outside 00-59.
int readRtcSeconds()
{
  uint8_t raw;
  if (!readI2c(RtcAddress, &RtcSecondsRegister, 1, &raw, 1))
    return -1;
  const int tens = raw >> 4;
  const int units = raw & 0x0F;
  return tens <= 5 && units <= 9 ? tens * 10 + units : -1;
}

bool testRtc()
{
  uint8_t status;
  const int first = readRtcSeconds();
  if (first < 0 || !readI2c(RtcAddress, &RtcStatusRegister, 1, &status, 1))
  {
    printTestResult("DS3231SN RTC", false, "invalid or unreadable registers");
    return false;
  }

  delay(1100);
  const int second = readRtcSeconds();
  // Modulo arithmetic accepts the minute rollover from 59 to 00.
  const int elapsed = (second - first + 60) % 60;
  const bool passed = second >= 0 && elapsed >= 1 && elapsed <= 2;
  printTestResult("DS3231SN RTC", passed, passed ? "clock advances" : "clock did not advance");
  if (status & OscillatorStopFlag)
    Serial.println("  Oscillator-stop flag set. Verify stored time.");
  return passed;
}
}

SensorResults runSensorTests()
{
  // Keep the calibrated VIN/VDC reading for the Ethernet/PoE report.
  float vdc = NAN;
  const bool adc = testAdc(vdc);
  return {adc, vdc, testTemperature(), testEeprom(), testRtc()};
}
