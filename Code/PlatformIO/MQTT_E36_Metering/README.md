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

Follow the [complete guide](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/) for the exact setup, expected output and validation limits. This entry does not add any new hardware-test claims.

---
DitroniX.net
