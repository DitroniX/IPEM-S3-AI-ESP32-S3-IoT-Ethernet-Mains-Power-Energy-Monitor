# IPEM S3-AI MQTT E36 Metering

**Version 0.1.0-dev.1 — development example.** Read voltage and four CT currents from the ATM90E36A using ordinary SPI, then publish them to an MQTT broker. Home Assistant can create the measurement entities through MQTT discovery.

[Download example ZIP](../IPEM-S3AI-MQTT-E36-Metering.zip) · [Version notes](VERSION.md) · [PlatformIO entry](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/MQTT_E36_Metering/)

[Calibration procedure](#one-point-v1-calibration) · [CT current check](#ct-current-check-and-calibration) · [Loaded bench results](#loaded-ethernet-bench-results)

[MQTT introduction and setup](https://docs.ditronix.net/projects/ipem-s3-ai/MQTT) · [MQTT Basics](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_Basics/) · [SPI guide](https://docs.ditronix.net/projects/ipem-s3-ai/SPI)

## Choose an installation

One codebase supplies all three profiles. Set `IPEM_METER_PROFILE` in `meter_config.h`, or select the corresponding PlatformIO environment.

| Profile | Setting | Published voltage fields | Published current fields |
| --- | --- | --- | --- |
| Single phase | `0` | `v1_v` (V1 reference) | `i1_a`, `i2_a`, `i3_a`, `i4_a` |
| Split phase | `1` | `v1_v`, `v3_v` (AC1 and AC3) | All four CTs |
| Three phase | `2` | `v1_v`, `v2_v`, `v3_v` | All four CTs |

- Single phase suits house tails, inverter/battery and EV Charger monitoring, plus an independent fourth CT.
- Split phase uses the board's AC1/AC3 arrangement. AC2 is unused for voltage reporting. Set the names of the CTs to describe their actual circuits.
- Three phase publishes each voltage separately. CT4 can monitor neutral when appropriately installed and calibrated.
- RMS current is unsigned magnitude. It does not show import/export direction. An inverter AC feed is not a direct measurement of battery DC current.
- Selecting a profile does not move jumpers, share voltage inputs or create phase relationships. A shared single-phase bench source is not a three-phase test.
- No current is inferred from another CT or muted just because voltage is low.

## Before connecting

Mains electricity is dangerous. Use suitable isolated sensing equipment and safe installation practices; arrange qualified help where needed. This example is not protective or revenue-grade metering equipment.

1. Disconnect all supplies before changing wiring or jumpers.
2. Set PM0 and PM1 to High / Normal, the marked default positions.
3. Select ordinary SPI with JP9 Low, or the verified open-jumper Low arrangement for your hardware revision. Do not use fixed High/DMA.
4. Follow the [jumper guide](https://docs.ditronix.net/projects/ipem-s3-ai/Jumper-Configurations) for the actual input arrangement. 
5. Start the firmware with sensing and CT loads off. Confirm `meter_valid` before applying a known isolated sensing input.

The firmware leaves GPIO42 as an input and refuses to start SPI if the mode signal is High. It keeps both SD chip selects High; it does not initialize or write an SD card. W5500 Ethernet uses the other SPI controller.

## Install with Arduino IDE

1. Install Arduino IDE and Espressif's ESP32 board package. The optional PlatformIO build pins Arduino ESP32 2.0.17; other versions require validation.
2. Open **MQTT_E36_Metering.ino** from this folder, keeping every header beside it.
3. Install **ArduinoMqttClient 0.1.8** and **ArduinoJson 7.4.2**. For Ethernet also install **Ethernet 2.0.2**. Exact source revisions are pinned in `platformio.ini`.
4. Copy `mqtt_secrets.example.h` to `mqtt_secrets.h`. Enter your private Wi-Fi/broker settings. Do not publish that file.
5. Select the profile and names in `meter_config.h`. In `mqtt_config.h`, select Wi-Fi or Ethernet, and the discovery prefix used by your consumer.
6. Select an ESP32-S3 board, enable USB CDC on boot, select its USB port, compile and upload. Only one firmware runs on the board at a time.
7. Open the serial monitor at **115200 baud**. Send `meter` to see the selected profile, gain registers and multipliers.
8. Configure your consumer's MQTT integration to use the same broker. Home Assistant normally uses discovery prefix `homeassistant`; an existing Domoticz discovery gateway may use a different prefix.

A broker address is not the Home Assistant web-page address. Configure MQTT's host and port; do not enter an `http://` URL. Port 1883 is plain TCP; use the Wi-Fi TLS environment and a valid CA for an appropriately configured TLS broker.

## Optional PlatformIO builds

Open this folder as the project. Its configuration is optional; Arduino IDE users open the `.ino` file instead.

| Profile | Wi-Fi environment | Ethernet environment |
| --- | --- | --- |
| Single phase | `meter_single_wifi` | `meter_single_ethernet` |
| Split phase | `meter_split_wifi` | `meter_split_ethernet` |
| Three phase | `meter_three_wifi` | `meter_three_ethernet` |

For example, from this folder:

```powershell
python -m platformio run -e meter_split_wifi
python -m platformio run -e meter_split_wifi -t upload --upload-port COM3
python -m platformio device monitor --port COM3 --baud 115200
```

Replace COM3 with your board's port. On macOS use its `/dev/cu...` port. Close the serial monitor before uploading. The generic `mqtt_wifi_tls` environment uses the profile default from `meter_config.h`.

## Names, gain registers and multipliers

Edit these values in `meter_config.h`, rebuild and upload:

| Setting | E36 register | Example starting value | Software multiplier |
| --- | --- | --- | --- |
| V1 UgainA | `0x61` | 20200 | 1 |
| V2 UgainB | `0x65` | 20200 | 1 |
| V3 UgainC | `0x69` | 20200 | 1 |
| I1 IgainA | `0x62` | 16750 | 2 |
| I2 IgainB | `0x66` | 33500 | 1 |
| I3 IgainC | `0x6A` | 33500 | 1 |
| I4 IgainN | `0x6D` | 33500 | 1 |
| PGA/current digital gain mode | MMode1 `0x34` | `0x5555` | Separate from the software factors |

These defaults follow the DAT01A 12 V tap / approximately 19 V RMS off-load bench configuration and 100 A / 50 mA CT examples. They are not universal calibration values. Calibrate each CT and voltage path against a suitable reference.

- Gain codes change the E36's measurement scaling. The firmware writes complete calibration groups, checks their checksums and reads configuration back.
- Software multipliers then scale the decoded engineering values once. The I1 starting convention uses code 16750 and multiplier 2; retain both parts together until calibrated.
- Do not apply a calibration ratio again after already using the final gain code and multiplier. Doing so double-corrects the reading and scales it away from the reference.
- All RMS engines stay enabled using MMode0 `0x0087` at 50 Hz (`0x1087` at 60 Hz). The profile selects which voltage fields to publish. This example does not use E36 aggregate power/energy totals or implement a three-wire power algorithm.
- Calibration writes replace the previous firmware's volatile E36 settings. Reinstall a firmware that initializes its own settings when returning to another application.

## One-point V1 calibration

Use this procedure with either Arduino IDE or PlatformIO: both build the same source and use **meter_config.h**.

1. Follow the [hardware preparation](#before-connecting). Use a suitable isolated sensing transformer. Never connect mains directly to a low-voltage sense input. Mains reference measurements require suitable equipment and competence.
2. Start with sensing and loads off. Check valid SPI readings. Send `meter` in Serial Monitor and record the profile, gain codes, software multipliers and SPI clock.
3. Enable voltage sensing only, leaving CT loads off. Obtain the reference RMS voltage you want the example to display. In this bench test that is **mains voltage**, not the transformer's approximately 19 V secondary reading.
4. After settling, average at least six fresh `v1_v` readings at the normal five-second MQTT interval. Use raw JSON rather than a rounded dashboard value. Require `meter_valid: true` and no failed read sets; discard stale startup sets.
5. Calculate the new V1 gain while keeping its software multiplier and MMode1/PGA setting unchanged:

```text
new_UgainA = round(old_UgainA * reference_voltage / measured_V1_mean)
```

6. With sensing and loads off again, edit the **first** value in `VOLTAGE_GAIN` in `meter_config.h`. Rebuild and upload using your chosen Arduino IDE or PlatformIO environment. The firmware writes the complete adjustment group, checksum and read-back checks; do not try to write an isolated register through an undocumented serial command.
7. Re-enable voltage sensing, leave CT loads off, and collect a new window. Check a fresh reference reading too: mains voltage changes, so an older manual value is not a synchronized reference.

For the measured bench setup, the calculation is:

```text
round(20200 * 243.5 / 247.464783) = 19876
UgainA register 0x61 = 19876 decimal = 0x4DA4
Voltage software multiplier = 1
```

The corresponding **bench-specific illustration** is:

```cpp
// Only V1 is adjusted here; V2/V3 remain uncalibrated starting codes.
constexpr uint16_t VOLTAGE_GAIN[]={19876,20200,20200};
constexpr float VOLTAGE_MULTIPLIER[]={1,1,1};
```

- **19876 is not a universal DAT01A setting.** Derive the value for your board, transformer and reference. Calibrate V2/V3 separately when your selected profile uses them.
- A gain code must fit the unsigned 16-bit field. Stop if the input is zero, invalid, clipped or implausible; scaling cannot repair clipping or increase the board's permitted input voltage.
- Do not apply `243.5 / 247.464783` again as a software multiplier after using the final gain code. That applies the correction twice and pushes the reading away from the reference.
- A manually read DMM and a sample window are not time-synchronized. A small difference from a later DMM reading is not, by itself, a certified meter-accuracy result.

## CT current check and calibration

1. Finish the voltage check first, then use a steady known load and record the appropriate `i1_a`–`i4_a` field.
2. For **precise current calibration**, use an independent suitable current reference. If keeping the software multiplier fixed, use the same proportional method on the relevant entry in `CURRENT_GAIN`, then rebuild with sensing/loads off and verify a fresh window.
3. A nominal resistor load gives only an approximate cross-check:

```text
nominal_expected_current = measured_voltage / nominal_resistance
Two 360 ohm resistors in parallel: nominal_resistance = 180 ohm
```

Our CT1 check gives about **1.37 A**, compared with about **1.35 A** from the nominal load. That is not enough evidence to force the current calibration to the resistor calculation. We leave **IgainA (0x62) = 16750 / 0x416E** and its **software multiplier = 2** unchanged. Resistor tolerance and reference uncertainty remain part of the comparison; this does not establish the meter's current accuracy.

When changing firmware afterwards, keep a settings backup. **Restoring firmware alone does not restore E36 calibration if that firmware only reads the existing registers.** Restore the original E36 settings too, or use firmware that deliberately initializes its own known configuration.

## What is sent

State topic: `ditronix/ipem_s3ai_meter/<unique-board-id>/state`. These topics are separate from MQTT Basics, so the examples do not overwrite each other's discovery identity.

The following is an **illustrative schema**, not a measured bench result:

```json
{"profile":"Single phase","meter_valid":true,"v1_v":243.5,"i1_a":1.35,"i2_a":0.008,"i3_a":0.008,"i4_a":0.008}
```

- Voltage fields are RMS volts. Current fields are RMS amperes.
- Voltage and I1–I3 combine the E36 upper register with its fractional lower byte, checking for an intervening update.
- CT4 reads **IrmsN1 at 0xD8**, the measured fourth input. It does not use the calculated neutral value at 0xDC.
- Every register read checks the E36 LastSPIData echo. Failed checks set `meter_valid: false` and send null measurement fields; Home Assistant marks those measurements unavailable.
- A connection attempt can make the cached startup set too old. It is then unavailable until a fresh checked set arrives.
- Home Assistant may round the displayed values; adjust an entity's display precision when you need more decimal places. Raw JSON retains the measurement resolution.
- Reads occur once a second; MQTT publishes every five seconds by default. `publish` or USER requests an extra publish of the latest set.
- Diagnostics include uptime, message count, free heap, transport, firmware, profile and failed read sets. Wi-Fi adds RSSI.
- There is no watts, kWh, phase direction or energy calculation in this example. Use the fuller SPI Monitor when you need those quantities.

Retained discovery defines entities; measurements are not retained. Availability uses an MQTT Last Will plus a measurement-validity check. Changing profiles clears only the inactive voltage entities belonging to this metering example. Restart or reload the consumer if its interface still displays an old entity.

## Validation status

- All six single/split/three Wi-Fi and Ethernet builds compile using Arduino ESP32 2.0.17.
- Earlier no-input checks on board 102 verify all three profile schemas over Wi-Fi: four fresh valid sets per profile, correct voltage keys and four CT fields. Startup freshness checks work as intended; failed SPI read-set count is zero.
- The loaded single-phase Ethernet check on production board 104 now verifies real V1/CT1 readings, direct delivery to both consumer brokers and their visible entities/devices. Results and limits follow below.
- Physical split/three-phase supplies, loaded CT2–CT4 references, full rated-current performance and Wi-Fi TLS remain unverified.
- The firmware code and generic starting defaults remain **0.1.0-dev.1**; this update adds calibration guidance and test evidence. See [Version notes](VERSION.md).

## Loaded Ethernet bench results

We use production board **104**, USB power, Ethernet and the single-phase profile. The isolated sensing feed is a DAT01A on its 12 V tap (approximately 19 V RMS secondary), with the existing 100 A / 50 mA CT setup. CT1 measures two nominal 360 ohm resistors in parallel. PM0/PM1 remain High / Normal and JP9 is removed.

| Voltage check | Recorded value |
| --- | --- |
| DMM reference used for adjustment | 243.5 V |
| V1 mean before, six fresh sets | 247.4648 V |
| UgainA at 0x61 | 20200 -> **19876 (0x4DA4)** |
| Voltage software multiplier | 1, unchanged |
| Fresh post-adjustment mean, six sets | 243.7233 V |
| Later manual DMM reading | 243.8 V |

The post-adjustment window is around **243.7 V**. Its comparison with the later 243.8 V DMM reading is limited by unsynchronized observations and mains variation; it is not an accuracy specification.

| Loaded window | Mean V1 | Mean CT1 | Nominal V/180 ohm |
| --- | --- | --- | --- |
| Domoticz, initial 8 sets | 242.9534 V | 1.37045 A | 1.34974 A |
| Home Assistant, 13 sets | 242.8758 V | 1.36830 A | 1.34931 A |

- The initial current window differs from the nominal resistor calculation by about **1.53%**. Current gain/multiplier remain unchanged; no independent current calibration is claimed.
- Direct broker subscribers receive exact copies of **16/16 loaded JSON sets in Domoticz** and **13/13 in Home Assistant**. The initial 8-set Domoticz window above is a subset of those 16 matched sets.
- Both consumer interfaces show about **1.37 A**. All four CT fields appear; CT2/CT3/CT4 are checked only at idle, not against loaded current references.
- There are **zero failed SPI read sets** in the loaded checks. After load-off, CT1 returns to approximately **0.003625 A** while voltage remains present. Raw idle values are retained rather than forced to zero.
- Home Assistant rounds the observed voltage display to whole volts and current to two decimals. Domoticz shows finer precision. Compare raw JSON when checking the actual transmitted values.
- We test the board directly against each broker **in turn**, using each consumer's configured discovery prefix. This example is not a simultaneous connection to two brokers; consumer broker/gateway settings are unchanged.
- The bench uses the published metering core plus a private UART helper for controlled gain changes, broker selection and preserving/restoring settings. Its helper commands are **not** part of the download. The reproducible public procedure is to edit the shared header and rebuild as described above.
- After testing, all four original E36 configuration/calibration groups are restored and read-verified. Original TinyML firmware/settings are restored, with **25 valid live records** confirming operation.

These are bounded single-phase checks. They do not establish CT2–CT4 loaded accuracy, physical split/three-phase accuracy, full rated-current performance, maximum MQTT throughput or TLS operation.

## Captured reading snapshots

These are **actual recorded state fields**, not simulated example numbers. Connection details, board identity and unrelated diagnostics are omitted. Each block is one reading, so it need not equal the window mean in the tables above.

**Voltage sensing on; CT1 load off**

```json
{
  "meter_valid": true, "failed_read_sets": 0,
  "v1_v": 243.7148, "i1_a": 0.003625,
  "i2_a": 0.00182, "i3_a": 0.00182, "i4_a": 0.001
}
```

**CT1 load on; Domoticz broker**

```json
{
  "meter_valid": true, "failed_read_sets": 0,
  "v1_v": 243.4055, "i1_a": 1.371891,
  "i2_a": 0.00182, "i3_a": 0.00182, "i4_a": 0.001
}
```

**CT1 load on; Home Assistant broker**

```json
{
  "meter_valid": true, "failed_read_sets": 0,
  "v1_v": 242.6576, "i1_a": 1.368453,
  "i2_a": 0.00182, "i3_a": 0.00182, "i4_a": 0.001
}
```

The snapshots use UgainA **0x61 = 19876**, voltage multiplier **1**, IgainA **0x62 = 16750**, current multiplier **2**, and MMode1 **0x34 = 0x5555**. `meter_valid: true` means the checked read set is valid; `failed_read_sets: 0` is the cumulative SPI-check count for that run. Neither is an independent calibration certificate.

The small nonzero unloaded currents are retained RMS readings. Only CT1 carries the test load; the other channels are not being load-calibrated here. Brokers are tested in turn, so the loaded snapshots are taken at different times.

## Complete firmware tree

```text
MQTT_E36_Metering/
  MQTT_E36_Metering.ino       Arduino entry point and heartbeat/RGB
  meter_config.h             Profile, channel names and calibration
  meter_reader.h             E36 initialization and checked RMS reads
  spi_bus.h                  Ordinary SPI3 transactions and timing
  meter_math.h               Register conversion and checksums
  mqtt_config.h              Transport, intervals and discovery
  mqtt_transport.h           Wi-Fi / W5500 connection
  mqtt_messages.h            JSON, availability and discovery
  mqtt_secrets.example.h     Private-settings template
  platformio.ini             Optional reproducible builds
  VERSION.md                 Revision notes and validation
  LICENSE                    GPL-3.0 licence for the combined example
  MQTT_BASICS_LICENSE        Original MQTT Basics MIT notice
  SOURCE_MANIFEST.json       Package file hashes
```

[Microchip ATM90E36A information](https://www.microchip.com/en-us/product/atm90e36a). Register implementation is adapted from the DitroniX SPI Monitor; see its source headers and repository licence. MQTT transport code derives from MQTT Basics (MIT); this combined example is distributed under GPL-3.0-only. Retain the supplied source notices.

---
DitroniX.net
