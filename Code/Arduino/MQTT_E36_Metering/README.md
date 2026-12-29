# IPEM S3-AI MQTT E36 Metering

**Version 0.1.0-dev.1 — development example.** Read voltage and four CT currents from the ATM90E36A using ordinary SPI, then publish them to an MQTT broker. Home Assistant can create the measurement entities through MQTT discovery.

[Download example ZIP](../IPEM-S3AI-MQTT-E36-Metering.zip) · [Version notes](VERSION.md)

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

- All six Wi-Fi/Ethernet profile builds compile using Arduino ESP32 2.0.17.
- On board 102 / COM3, each profile delivers four fresh, valid measurement sets over Wi-Fi to the Home Assistant broker. Every received set matches the board's JSON; each includes all four CT fields and the expected voltage fields.
- There are zero failed SPI read sets in these bounded checks. Each connection-startup publish is correctly unavailable because its cached set is too old; subsequent sets are valid.
- Home Assistant shows the four CT entities, V1/V3 in split mode and V1/V2/V3 in three-phase mode.
- Sensing and CT loads are **off** throughout. This verifies communications and register reading, not voltage/current accuracy or a physical split/three-phase installation.
- Ethernet variants compile; the new metering application has not yet been physically checked over Ethernet. MQTT Basics separately proves the W5500 messaging route.
- SPI Monitor is restored afterwards. See [Version notes](VERSION.md) for details and remaining validation.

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
