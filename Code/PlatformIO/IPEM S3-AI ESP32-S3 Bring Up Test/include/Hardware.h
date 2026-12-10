#pragma once

/*
  Dave Williams, DitroniX 2019-2026 (ditronix.net)
  IPEM S3-AI bring-up board configuration. See README.md for test setup.
  Distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND.
*/

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#include <GyverOLED.h>
#include "ATM90E36A.h"
#include "BoardConfig.h"

using BoardOled = GyverOLED<BOARD_OLED_CONTROLLER, OLED_BUFFER>;
