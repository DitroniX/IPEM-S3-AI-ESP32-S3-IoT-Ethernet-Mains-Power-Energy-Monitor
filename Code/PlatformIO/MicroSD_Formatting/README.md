# IPEM S3-AI MicroSD Formatting - PlatformIO

**Formatting example 0.1.0-dev.3.** This PlatformIO folder contains the same Arduino sketch and build configuration as the Arduino example.

[Complete formatting guide](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MicroSD_Formatting/) | [microSD hardware and preparation](https://docs.ditronix.net/projects/ipem-s3-ai/MicroSD) | [Revision notes](VERSION.md)

## Get the example

- Use this folder from the repository, or [download the shared formatting ZIP](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/IPEM-S3AI-MicroSD-Formatting.zip).
- Extract the ZIP and open its `MicroSD_Formatting` folder in PlatformIO. The folder contains `platformio.ini` and `MicroSD_Formatting.ino`.
- PlatformIO builds the `.ino` sketch using the Arduino framework. The configuration pins espressif32 6.9.0, Arduino 2.0.17 and the OLED library.
- Arduino IDE users can instead open `MicroSD_Formatting.ino` directly. PlatformIO is optional.

## Build with PlatformIO

Open a PlatformIO terminal in the `MicroSD_Formatting` folder:

```text
pio run -e microsd_format
```

This builds for the onboard card, using GPIO21 for card select. No formatting occurs during a computer build.

After following the [hardware preparation and upload instructions](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MicroSD_Formatting/#setup), upload with PlatformIO's Upload action or:

```text
pio run -e microsd_format -t upload
```

Open Serial Monitor at **115200 baud**. Uploading replaces the board's current firmware.

## What to expect

- Reboot opens a 60-second confirmation window. It does not erase the card automatically.
- A fresh three-second USER-button hold confirms formatting. **Formatting erases the selected card volume: back up the card first.**
- The firmware requests FAT32, mounts the result and checks a newly created 4 KiB test file byte-for-byte.
- A heartbeat, dim RGB cues and the optional OLED show progress and the result.

Use the [complete guide](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MicroSD_Formatting/) for the serial commands, confirmation/cancel behaviour and external-card option. The onboard formatting/read-write path is physically tested on production 104; external-card operation is compile-checked only.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
MicroSD_Formatting/
├── BUILD_VALIDATION.json
├── LICENSE
├── MicroSD_Formatting.ino
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->

DitroniX.net
