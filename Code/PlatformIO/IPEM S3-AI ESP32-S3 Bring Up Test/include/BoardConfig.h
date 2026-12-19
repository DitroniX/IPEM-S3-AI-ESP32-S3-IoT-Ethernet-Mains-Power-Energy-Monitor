#pragma once

#include <stdint.h>

// ---------------- User-adjustable test and calibration options ----------------
// A disabled fixture check is reported as SKIP and excluded from the verdict.
constexpr bool TestOneWire = false;
constexpr bool TestMicroSd = true;
// Set false for a light bring-up run when Ethernet cabling or PoE is absent.
constexpr bool TestEthernet = false;
// Enable the panel microSD test only when its slot and a fixture card are fitted.
constexpr bool RequirePanelMicroSd = false;
// ANSI colours are supported by the VS Code integrated terminal. Disable this
// if a serial monitor displays the escape sequences instead of rendering them.
// PlatformIO's serial monitor displays ANSI escape codes literally, so keep
// this disabled for the normal monitor. Enable it for a colour-capable terminal.
constexpr bool EnableSerialColours = false;

// ATM90E36A configuration.
#define ATM_SINGLE_PHASE true
#define ATM_SPLIT_PHASE false
// Typical ATM90E36A line-frequency register values shared by voltage/current:
// 389 for 50 Hz, or 4485 for 60 Hz.
constexpr uint16_t LineFreq = 389;

// ATM90E36A voltage register values.
// Factory baseline: calibrated with 12 V AC applied to the isolated input,
// producing approximately 18 V RMS at the 240 V measurement-input setting.
// Reference starting points: about 20200 for 240 V, or 9700 for 120 V.
// As a guide, changing the gain by about 100 counts changes the reading by ~1 V.
constexpr uint16_t PGAGain = 0x5555;
constexpr uint16_t VoltageGain1 = 20200;
constexpr uint16_t VoltageGain2 = 20200;
constexpr uint16_t VoltageGain3 = 20200;

// ATM90E36A current register values and post-readout scaling.
// Factory baseline: calibrated for an SCT-013-000 100 A / 50 mA CT clamp.
// As a guide, changing the gain by about 500 counts changes the reading by ~0.01 A.
// The ATM voltage register is represented with a /100 scale and current with /1000;
// CurrentScaleCT1 then converts the CT1 reading to primary current.
constexpr uint16_t CurrentGainCT1 = 16750;  // Bench starting value: 33500 / 2
constexpr double CurrentScaleCT1 = 2.0;    // Convert the CT1 readout to primary amperes
constexpr double CurrentNoiseFloorAmps = 0.7; // Readings below this magnitude are treated as noise
constexpr uint16_t CurrentGainCT2 = 33500;
constexpr uint16_t CurrentGainCT3 = 33500;
constexpr uint16_t CurrentGainCTN = 33500;
constexpr unsigned long MeterSettleMs = 1000;

// ---------------- Fixed rev 1.2611.104 board hardware ----------------
// Do not change these pin and bus definitions unless the PCB revision changes.
// Shared ATM/microSD SPI pins. Each device has its own chip select.
constexpr uint8_t AtmSpiMiso = 5;
constexpr uint8_t AtmSpiMosi = 6;
constexpr uint8_t AtmSpiClock = 7;
constexpr uint8_t AtmChipSelect = 4;
constexpr uint8_t SdChipSelect = 21;
constexpr uint8_t PanelSdChipSelect = 3; // IPEM J5 EXT_CS to panel J3 /CS_EXT.
constexpr uint32_t SdSpiHz = 4000000;

// W5500 uses the second SPI controller and separate board traces.
constexpr int EthernetPhyAddress = 1;
constexpr int EthernetChipSelect = 10;
constexpr int EthernetMosi = 11;
constexpr int EthernetClock = 12;
constexpr int EthernetMiso = 13;
constexpr int EthernetInterrupt = 14;
constexpr int EthernetReset = 15;
constexpr unsigned long DhcpTimeoutMs = 15000;
constexpr unsigned long PingTimeoutMs = 5000;
constexpr uint32_t GatewayPingCount = 2;

// I2C fixture settings and ADS1115 calibration.
constexpr uint8_t I2C_SDA = 8;
constexpr uint8_t I2C_SCL = 9;
constexpr uint8_t AdcAddress = 0x49;
constexpr uint8_t TemperatureAddress = 0x4A;
constexpr uint8_t EepromAddress = 0x50;
constexpr uint8_t RtcAddress = 0x68;
// A 25-sample/20 ms averaging window is a useful reference; this bring-up
// test uses 50 samples at 10 ms for a similar one-half-second window.
constexpr unsigned AverageSamples = 50;
constexpr unsigned long SampleDelayMs = 10;
constexpr float VinScale = 9.0588235f;
constexpr float InputScale = 24.105f;
constexpr float DiodeDrop = 0.54f;
#define BOARD_OLED_CONTROLLER SSD1306_128x32
constexpr uint8_t OledAddresses[] = {0x3C, 0x3D};
constexpr bool EnableOled = true;
constexpr unsigned long OledRefreshMs = 1000;
static_assert(OledRefreshMs > 0);

// RS-485, dual-use output, and indicators.
constexpr uint8_t RXLP = 18;
constexpr uint8_t TXLP = 17;
constexpr uint8_t ENLP = 45;
constexpr uint8_t OptoPwmPin = 39;
constexpr uint8_t USER_LED = 2; // Active low.
constexpr uint8_t RGB_LED = 48;
constexpr uint8_t User_Button = 0;
constexpr unsigned long Rs485Baud = 9600;
constexpr unsigned long OptoPulseMs = 100;

// Heartbeat uses GPIO2 and the blue channel of the WS2812B.
constexpr uint8_t HeartbeatBlue = 8; // 0-255
constexpr unsigned long HeartbeatPeriodMs = 2000;
constexpr unsigned long HeartbeatOnMs = 100;
static_assert(HeartbeatOnMs > 0 && HeartbeatOnMs < HeartbeatPeriodMs);
