/*
 * IPEM S3-AI TinyML Power Analysis 0.1.0-dev.4
 * Dave Williams, DitroniX | https://ditronix.net | repository LICENSE applies.
 * Board rev 1.2611.104. Guide: /projects/ipem-s3-ai/TinyML-Voltage-and-Current
 * Change pin assignments only after checking the actual hardware revision.
 */
#pragma once
#include <stdint.h>
namespace board {
constexpr char VERSION[]="0.1.0-dev.4";
constexpr uint8_t ATM_CS=4,ATM_MOSI=6,ATM_MISO=5,ATM_CLK=7,ATM_DMA=42;
constexpr uint8_t SD_CS=21,PANEL_SD_CS=3;
constexpr uint8_t ETH_CS=10,ETH_MOSI=11,ETH_MISO=13,ETH_CLK=12,ETH_RESET=15;
constexpr uint8_t SDA=8,SCL=9,STATUS_LED=2,RGB=48,RGB_LEVEL=8;
constexpr uint32_t SAMPLE_MS=500;
constexpr unsigned WINDOW_SAMPLES=8;
/* User display cutoff in inferred mains RMS volts, after register/software
   scaling. Values strictly below this level display as zero. Raw values and
   model features stay unchanged; current has no cutoff. The serial command
   threshold voltage <V> overrides this default and persists it in S3 NVS. */
constexpr float DEFAULT_DISPLAY_VOLTAGE_CUTOFF_V=10.0f;
/* Presentation switch only. Serial: mute current on/off. Keep raw current and
   model features independent of the voltage display policy. */
constexpr bool DEFAULT_MUTE_CURRENT_AT_ZERO_VOLTAGE=true;
/* Software scaling is separate from the E36's analogue PGA and digital gain
   codes. Start with unity until the actual CT and calibration are checked.
   No noise-floor subtraction is applied: retain the measured idle baseline. */
constexpr float DEFAULT_VOLTAGE_SCALE=1.0f,DEFAULT_CURRENT_SCALE=1.0f;
constexpr unsigned DEFAULT_PHASE=0; // Zero-based: V1 / CT1 (I1).
}
