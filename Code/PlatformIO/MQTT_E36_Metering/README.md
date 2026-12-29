# IPEM S3-AI MQTT E36 Metering - PlatformIO

Publish E36 RMS voltage and four CT currents, with selectable single-, split- and three-phase profiles.

[Complete guide and shared source](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/) · [Download example ZIP](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/IPEM-S3AI-MQTT-E36-Metering.zip) · [Version and test notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/_files/VERSION.md/) · [PlatformIO index](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/)

## Start with PlatformIO

1. Download the ZIP above and extract it.
2. Open the extracted **MQTT_E36_Metering** folder in PlatformIO. It contains `platformio.ini` and `MQTT_E36_Metering.ino`.
3. Read the complete guide for hardware setup, private settings and the role or transport to select.
4. Choose one of the environments below. Build first, then upload to the intended board and open its serial monitor.

This page is a PlatformIO navigation entry. The shared firmware is maintained in `Code/Arduino/MQTT_E36_Metering` so Arduino IDE and PlatformIO use the same implementation, version and ZIP. Open the extracted source folder, rather than this README-only reference folder.

## Available environments

- Single phase: `meter_single_wifi` or `meter_single_ethernet`.
- Split phase: `meter_split_wifi` or `meter_split_ethernet`.
- Three phase: `meter_three_wifi` or `meter_three_ethernet`.
- Generic `mqtt_wifi`, `mqtt_ethernet` and `mqtt_wifi_tls` builds use the profile default in `meter_config.h`.

For example, from the extracted source folder:

```powershell
pio run -e meter_single_wifi
pio run -e meter_single_wifi -t upload
pio device monitor --baud 115200
```

Choose your board's upload/monitor port in PlatformIO when more than one board is connected. Select the environment for your wiring and network transport.

The project uses the **Arduino framework within PlatformIO**. Its `.ino` file is valid Arduino source; `platformio.ini` provides the PlatformIO configuration and pinned dependencies. An Arduino IDE installation is not required when building through PlatformIO.

## Calibration and measured results

Use the [same V1 calibration procedure](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/#one-point-v1-calibration) and **meter_config.h** as the Arduino IDE build:

1. Start with sensing/loads off and valid SPI data; record the configured gains and software multipliers with `meter`.
2. Enable voltage sensing only, take a suitable mains RMS reference and average six fresh raw MQTT voltage readings. Dashboard rounding is not the raw measurement.
3. With the software multiplier fixed, calculate `round(old_gain * reference / measured_mean)`.
4. Switch sensing/loads off, edit the first `VOLTAGE_GAIN` value, rebuild/upload, then verify a fresh window and reference.

Our bench calculation is `round(20200 * 243.5 / 247.464783) = 19876`. This puts **19876 / 0x4DA4** in **UgainA (0x61)**, with voltage multiplier **1**. It is specific to the measured setup; the generic download defaults are unchanged. Do not apply the explanatory ratio again as a software multiplier.

| Shared bench result | Observation |
| --- | --- |
| Fresh V1 mean / later manual DMM | 243.7233 V / 243.8 V; unsynchronized, not an accuracy specification |
| CT1 resistor-load reading | About 1.37 A versus about 1.35 A from nominal 180 ohm |
| Current correction | IgainA 0x62 = 16750; multiplier 2; unchanged |
| Exact loaded MQTT receipt | Domoticz 16/16 sets; Home Assistant 13/13 |
| Failed SPI read sets | 0 in the loaded windows |
| Return to idle | About 0.003625 A after load-off |

The current check is **approximate**: no independent current reference is supplied. Read the [CT calibration limits](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/#ct-current-check-and-calibration) before adjusting current gain. Mains variation and manual reference timing also limit the voltage comparison.

The Ethernet test uses production board 104 and the single-phase profile. Brokers are tested in turn; both interfaces show the readings. All four CT fields appear, but only CT1 is loaded. Private bench helper commands are not included in the public download: use the documented header-edit/rebuild procedure. Original E36 settings and TinyML are restored afterwards and verified with 25 valid records.

[Full measured results and remaining test scope](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/#loaded-ethernet-bench-results) · [Version and test notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/_files/VERSION.md/)

## Reading snapshots

See the [actual captured voltage-only and loaded JSON readings](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/#captured-reading-snapshots), with their gain settings and an explanation of the validity fields. They show what reaches the broker without exposing private connection details.

---
DitroniX.net
