/*
 * DitroniX IPEM S3-AI SPI Monitor 0.1.0 | https://ditronix.net
 * Conversion/checksum helpers retained from the SPI Monitor.
 * Adapted for MQTT E36 Metering 0.1.0-dev.1; no energy totals are computed.
 * Repository licence and notices apply.
 */
#pragma once
#include <stdint.h>
#include <stddef.h>

namespace home_math {
/* ATM calibration checksum: low byte is the byte sum, high byte the byte XOR. */
inline uint16_t checksum(const uint16_t *words, size_t count) {
  uint32_t sum = 0;
  uint8_t x = 0;
  for (size_t n = 0; n < count; ++n) {
    const uint8_t hi = words[n] >> 8, lo = words[n] & 255;
    sum += hi + lo;
    x ^= hi ^ lo;
  }
  return (uint16_t(x) << 8) | (sum & 255);
}
/* The lower register contributes its upper eight bits. Signed power is two's
 * complement; sign extension must happen before adding the fractional byte.
 * In particular, 0xFFFF is a valid negative power word, not an error marker.
 */
inline double measurement(uint16_t hi, uint16_t lo, bool signed_value) {
  const int32_t whole = signed_value && (hi & 0x8000)
      ? int32_t(hi) - 65536 : int32_t(hi);
  return whole + (lo >> 8) / 256.0;
}
}
