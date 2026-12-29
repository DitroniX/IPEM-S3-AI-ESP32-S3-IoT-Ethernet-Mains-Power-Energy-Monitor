# IPEM S3-AI MQTT Basics - PlatformIO

Connect to a broker and publish real board diagnostics.

[Complete guide and shared source](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_Basics/) · [Download example ZIP](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/IPEM-S3AI-MQTT-Basics.zip) · [Version and test notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_Basics/_files/VERSION.md/) · [PlatformIO index](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/)

## Start with PlatformIO

1. Download the ZIP above and extract it.
2. Open the extracted **MQTT_Basics** folder in PlatformIO. It contains `platformio.ini` and `MQTT_Basics.ino`.
3. Read the complete guide for hardware setup, private settings and the role or transport to select.
4. Choose one of the environments below. Build first, then upload to the intended board and open its serial monitor.

This page is a PlatformIO navigation entry. The shared firmware is maintained in `Code/Arduino/MQTT_Basics` so Arduino IDE and PlatformIO use the same implementation, version and ZIP. Open the extracted source folder, rather than this README-only reference folder.

## Available environments

- `mqtt_wifi`
- `mqtt_ethernet`
- `mqtt_wifi_tls`

For example, from the extracted source folder:

```powershell
pio run -e mqtt_wifi
pio run -e mqtt_wifi -t upload
pio device monitor --baud 115200
```

Choose your board's upload/monitor port in PlatformIO when more than one board is connected. Use the environment appropriate to your wiring and role; a paired example needs the complementary role on the other board.

The project uses the **Arduino framework within PlatformIO**. Its `.ino` file is valid Arduino source; `platformio.ini` provides the PlatformIO configuration and pinned dependencies. An Arduino IDE installation is not required when building through PlatformIO.

Follow the [complete guide](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_Basics/) for the exact setup, expected output and validation limits. This entry does not add any new hardware-test claims.

---
DitroniX.net
