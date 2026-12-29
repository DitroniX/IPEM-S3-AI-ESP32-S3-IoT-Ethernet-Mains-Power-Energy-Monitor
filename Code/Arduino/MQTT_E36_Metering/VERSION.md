# MQTT E36 Metering - version notes

## 0.1.0-dev.1

- Initial ordinary-SPI RMS voltage and four-CT MQTT example.
- One maintained source with selectable single-, split- and three-phase profiles.
- Editable names, three voltage gains, four CT gains and separate software multipliers.
- Checked configuration, SPI echo and coherent upper/lower RMS reads.
- Home Assistant discovery with connection and measurement availability.
- Optional Arduino IDE / PlatformIO builds, Wi-Fi / W5500 Ethernet, heartbeat and dim RGB.

### Validation

- All six single/split/three Wi-Fi and Ethernet builds compile with Arduino ESP32 2.0.17.
- No physical split- or three-phase source or CT4 reference load has been validated. Firmware profile coverage does not imply calibration accuracy.
- Board 102 / COM3: each profile supplies four valid fresh RMS sets with the expected voltage keys and all four CT current keys. Each set after the startup publish matches the direct Home Assistant broker subscriber. Failed SPI read-set count is zero.
- One initial publish per profile is unavailable because network connection makes the cached set stale; this exercises the intended freshness guard, not an SPI failure.
- Home Assistant's device interface shows four CT entities and the selected split/three-phase voltage entities.
- All inputs are off. Loaded calibration, a real split/three-phase supply, CT4 accuracy, and physical metering-plus-Ethernet testing remain unverified.
- The original SPI Monitor full-flash image is restored after the bounded test.

DitroniX.net
