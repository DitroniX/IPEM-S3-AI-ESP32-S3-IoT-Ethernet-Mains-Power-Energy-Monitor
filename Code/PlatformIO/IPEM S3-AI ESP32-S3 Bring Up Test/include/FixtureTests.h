#pragma once

#include <stdint.h>

// Fixture-backed tests on the shared OPTO_PWM and ATM SPI interfaces.
bool runOneWireTest();
// The caller marks fixture checks that were not run as skipped.
enum class MicroSdResult { Skipped, NoCard, Unavailable, Failed, Passed };
MicroSdResult runMicroSdTest(const char *device, uint8_t chipSelect);
