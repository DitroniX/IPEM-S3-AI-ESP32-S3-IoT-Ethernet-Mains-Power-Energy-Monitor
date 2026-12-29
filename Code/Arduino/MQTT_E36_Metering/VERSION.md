# MQTT E36 Metering - version notes

## 0.1.0-dev.1

- Initial ordinary-SPI RMS voltage and four-CT MQTT example.
- One maintained source with selectable single-, split- and three-phase profiles.
- Editable names, three voltage gains, four CT gains and separate software multipliers.
- Checked configuration, SPI echo and coherent upper/lower RMS reads.
- Home Assistant discovery with connection and measurement availability.
- Optional Arduino IDE / PlatformIO builds, Wi-Fi / W5500 Ethernet, heartbeat and dim RGB.

### Earlier build and no-input validation

- All six single/split/three Wi-Fi and Ethernet builds compile with Arduino ESP32 2.0.17.
- No physical split- or three-phase source or CT4 reference load has been validated. Firmware profile coverage does not imply calibration accuracy.
- Board 102 / COM3: each profile supplies four valid fresh RMS sets with the expected voltage keys and all four CT current keys. Each set after the startup publish matches the direct Home Assistant broker subscriber. Failed SPI read-set count is zero.
- One initial publish per profile is unavailable because network connection makes the cached set stale; this exercises the intended freshness guard, not an SPI failure.
- Home Assistant's device interface shows four CT entities and the selected split/three-phase voltage entities.
- Inputs are off during these earlier board 102 checks; they establish schema/communication coverage rather than loaded accuracy.
- The original SPI Monitor full-flash image is restored after the bounded test.

### Documentation update - calibration and loaded Ethernet validation

Firmware stays **0.1.0-dev.1**. No firmware logic, generic gain defaults or software multipliers change in this documentation update.

- Add a reproducible one-point V1 procedure for Arduino IDE and PlatformIO, including where to edit the gain and why the final code must not be corrected a second time in software.
- Production board 104: DAT01A 12 V tap / approximately 19 V RMS secondary, single phase, ordinary 200 kHz SPI, USB and W5500 Ethernet.
- V1 six-set mean 247.4648 V at UgainA 20200; a manual 243.5 V reference gives final code 19876 at 0x61, software multiplier 1. Fresh six-set mean 243.7233 V; later manual DMM reading 243.8 V. Unsynchronized windows and mains variation limit the comparison; no accuracy specification is inferred.
- CT1 two nominal 360 ohm resistors in parallel: about 1.37 A against about 1.35 A from V/180 ohm, approximately 1.53% difference in the initial window. This is a nominal-load cross-check, not independent current calibration. IgainA 16750 / software multiplier 2 stays unchanged.
- Direct loaded JSON matches: Domoticz 16/16, Home Assistant 13/13. Both interfaces display the loaded current and voltage; all four CT fields appear. Zero failed SPI read sets in the loaded windows; load-off returns CT1 to about 0.003625 A.
- The metering core is exercised with a private UART calibration/broker-switch/settings-preservation helper. Its commands are not in the public sketch. Reproduce through the documented shared-header edit/rebuild workflow.
- All four original E36 groups are restored/read-checked; original TinyML 0.1.0-dev.4 and its original register/software settings match the backup. Twenty-five valid live records confirm restoration.
- Loaded CT2–CT4 accuracy, real split/three-phase supplies, full rated-current range, maximum MQTT throughput and a live TLS broker remain unverified.
- Add selected actual JSON snapshots for voltage-only and loaded checks, with register settings and validity-field explanations. Private connection details are omitted.
- Arduino and PlatformIO entries link the same source, ZIP, procedure and results. Credentials, raw private logs and firmware backups are excluded.

DitroniX.net
