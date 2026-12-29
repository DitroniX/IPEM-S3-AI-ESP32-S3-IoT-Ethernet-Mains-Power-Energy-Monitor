/* DitroniX.net | IPEM S3-AI MQTT E36 Metering 0.1.0-dev.1
 * Editable installation, names and calibration. No secrets belong here.
 */
#pragma once
#include <stdint.h>

/* 0 = Single phase, 1 = Split phase (AC1 + AC3), 2 = Three phase.
 * Arduino IDE: edit the default below. PlatformIO: select a named environment.
 * This selects published voltages, not physical jumpers or CT wiring.
 */
#ifndef IPEM_METER_PROFILE
#define IPEM_METER_PROFILE 0
#endif
namespace meter_cfg {
constexpr int PROFILE=IPEM_METER_PROFILE;
static_assert(PROFILE>=0&&PROFILE<=2,"Select profile 0, 1 or 2");
constexpr const char *PROFILE_NAMES[]={"Single phase","Split phase","Three phase"};
constexpr const char *CURRENT_NAMES[]={"House tails","Inverter / battery","EV Charger","Fourth CT"};
constexpr const char *VOLTAGE_NAMES[]={"V1 RMS voltage","V2 RMS voltage","V3 RMS voltage"};
constexpr int LINE_HZ=50, SPI_HZ=200000;
constexpr uint32_t READ_MS=1000;
/* DAT01A 12 V tap (~19 V RMS off-load), 100 A / 50 mA CT starting values.
 * These are example defaults, not universal calibration. Gain codes are
 * written to the E36; multipliers are applied ONCE in software afterwards.
 * I1 retains the tested bench convention (16750 x 2); other CTs start at 33500.
 * Set each multiplier and gain for the actual CT, burden and transformer.
 */
constexpr uint16_t VOLTAGE_GAIN[]={20200,20200,20200};
constexpr uint16_t CURRENT_GAIN[]={16750,33500,33500,33500};
constexpr float VOLTAGE_MULTIPLIER[]={1,1,1};
constexpr float CURRENT_MULTIPLIER[]={2,1,1,1};
constexpr uint16_t MMODE1=0x5555;
static_assert(LINE_HZ==50||LINE_HZ==60,"Select 50 or 60 Hz");
static_assert(SPI_HZ>=200000&&SPI_HZ<=1000000,"Use 200 kHz to 1 MHz SPI");
inline bool voltageEnabled(int channel){return PROFILE==2||channel==0||(PROFILE==1&&channel==2);}
}
