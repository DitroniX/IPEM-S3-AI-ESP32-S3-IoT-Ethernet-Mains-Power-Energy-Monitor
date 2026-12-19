#pragma once

#include <Arduino.h>
#include "BoardConfig.h"

namespace TestOutput {
constexpr const char* Green = "\033[32m";
constexpr const char* Red = "\033[31m";
constexpr const char* Reset = "\033[0m";

inline void statusLabel(const char* label, bool passed) {
  if (EnableSerialColours) Serial.print(passed ? Green : Red);
  Serial.print(label);
  if (EnableSerialColours) Serial.print(Reset);
}
}

// Keep test output readable on serial terminals without Unicode support.
inline void printTestSection(const char *title)
{
  Serial.printf("\n------------------------------------------------------------\n%s\n", title);
}

// Present the same status vocabulary in individual checks and the summary.
inline void printTestResult(const char *device, bool passed, const char *detail = nullptr)
{
  TestOutput::statusLabel(passed ? "PASS" : "FAIL", passed);
  Serial.printf("  %s", device);
  if (detail)
    Serial.printf(" - %s", detail);
  Serial.println();
  if (!passed)
    Serial.println("       Please try pressing RESET/restart and run the test again.");
}
