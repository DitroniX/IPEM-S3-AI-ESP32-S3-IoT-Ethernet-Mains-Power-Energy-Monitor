#pragma once

// Results from the four onboard I2C devices, in report order.
struct SensorResults
{
  bool adc;
  float vdc;
  bool temperature;
  bool eeprom;
  bool rtc;
};

// Exercise the sensors on the shared Wire bus after board setup.
SensorResults runSensorTests();
