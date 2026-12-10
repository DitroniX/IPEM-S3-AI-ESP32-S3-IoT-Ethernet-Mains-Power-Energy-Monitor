#pragma once

#include <Arduino.h>

// Keep test output readable on serial terminals without Unicode support.
inline void printTestSection(const char *title)
{
  Serial.printf("\n------------------------------------------------------------\n%s\n", title);
}

// Present the same status vocabulary in individual checks and the summary.
inline void printTestResult(const char *device, bool passed, const char *detail = nullptr)
{
  Serial.printf("%s  %s", passed ? "PASS" : "FAIL", device);
  if (detail)
    Serial.printf(" - %s", detail);
  Serial.println();
}
