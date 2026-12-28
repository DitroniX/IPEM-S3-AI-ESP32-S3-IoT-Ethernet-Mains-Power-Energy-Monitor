# IPEM S3-AI PlatformIO Examples

## Shared utilities

- [MicroSD Formatting](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/MicroSD_Formatting/): the PlatformIO view of the same Arduino sketch, with the pinned build configuration, shared ZIP and links to the complete formatting guide. Use its `microsd_format` environment.

- [MQTT Basics](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_Basics/): shared Arduino sketch with `mqtt_wifi`, `mqtt_ethernet` and `mqtt_wifi_tls` environments.
- [BLE Basics - Ping-Pong](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Basics/): shared Arduino sketch with peripheral, central and faster central environments.

- [BLE Data Transfer](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Data_Transfer/): shared Arduino sketch with sender and receiver environments.
- [BLE Scanner](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Scanner/): shared Arduino sketch with the `ble_scanner` environment.

## Reference documents

- [Board devices and functions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Board-Devices-and-Functions)
- [CT clamps](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E36A firmware example values](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values)
- [ATM90E36A register reference](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-Registers)

<!-- ditronix-code-index -->
## Example index

**PlatformIO environment** · `esp32s3` (board `esp32-s3-devkitc-1`). Open the example folder containing `platformio.ini`. Build with `pio run -e esp32s3`, then add `-t upload` to upload.

### Getting started

| Example or folder | What it provides |
| --- | --- |
| [IPEM S3-AI ESP32-S3 Basic](IPEM%20S3-AI%20ESP32-S3%20Basic/) | Check basic board initialization, pin assignments and serial output before testing individual peripherals. |
| [IPEM S3-AI ESP32-S3 Bring Up Test](IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/) | Check basic board initialization, pin assignments and serial output before testing individual peripherals. |

### Firmware and reference

| Example or folder | What it provides |
| --- | --- |
| [MicroSD Formatting](MicroSD_Formatting/) | Format and verify a card using the shared Arduino-framework example and pinned PlatformIO configuration. |
| [IPEM S3-AI ESP32-S3 Test](IPEM%20S3-AI%20ESP32-S3%20Test/) | Board-specific firmware source and setup files. |
<!-- /ditronix-code-index -->



<!-- wired-communication-examples -->
## RS485 and DMX examples

- [RS485 Ping Pong](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/RS485_Ping_Pong/): numbered requests/replies and a peer RGB control command.
- [RS485 Bus Scanner](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/RS485_Bus_Scanner/): addressed discovery for the example protocol.
- [RS485 Throughput](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/RS485_Throughput/): acknowledged binary blocks, CRC and measured payload rates.
- [DMX Controller Receiver](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/DMX_Controller_Receiver/): standard-rate DMX RGB controller and receiver.
- [DMX Bus Monitor](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/DMX_Bus_Monitor/): receive-only DMX slot and activity inspection.
- [DMX Throughput](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/DMX_Throughput/): standard-rate short/full frame integrity and throughput.

Each folder contains an Arduino `.ino` sketch and optional pinned PlatformIO builds. Start with its README to choose the host/node or controller/receiver role.
<!-- /wired-communication-examples -->

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
PlatformIO/
├── IPEM S3-AI ESP32-S3 Basic/
│   ├── src/
│   │   └── main.cpp
│   ├── platformio.ini
│   └── README.md
├── IPEM S3-AI ESP32-S3 Bring Up Test/
│   ├── include/
│   │   ├── ATM90E36A.h
│   │   ├── BoardConfig.h
│   │   ├── EthernetTest.h
│   │   ├── FixtureTests.h
│   │   ├── Hardware.h
│   │   ├── SensorTests.h
│   │   └── TestOutput.h
│   ├── src/
│   │   ├── ATM90E36A.cpp
│   │   ├── EthernetTest.cpp
│   │   ├── FixtureTests.cpp
│   │   ├── main.cpp
│   │   └── SensorTests.cpp
│   ├── tools/
│   │   └── flash_existing.ps1
│   ├── Output.md
│   ├── platformio.ini
│   ├── README.md
│   └── REVISIONS.md
├── IPEM S3-AI ESP32-S3 Test/
│   └── README.md
├── MicroSD_Formatting/
│   ├── BUILD_VALIDATION.json
│   ├── LICENSE
│   ├── MicroSD_Formatting.ino
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
└── README.md
```
<!-- /ditronix-project-tree -->

This folder contains example code for the IPEM S3-AI ESP32-S3 IoT Ethernet Mains Power Energy Monitor.

## PlatformIO projects

### Bring-Up Test firmware

[Bring-Up Test](IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/) runs the production checks on assembled rev 104 boards before packaging and shipping. It reports PASS, FAIL and SKIP over serial and shows live voltage and current for all three phases on an optional 0.9-inch I²C OLED.

### Other test firmware

- [Basic](IPEM%20S3-AI%20ESP32-S3%20Basic/) provides a starting point for IPEM S3-AI development.
- [Test](IPEM%20S3-AI%20ESP32-S3%20Test/) exercises the main GPIOs and reads measurements from the ATM90E36 energy meter.

## Getting started

Open the individual project folder in PlatformIO. Its `platformio.ini` selects the board and declares the library dependencies. The bring-up project README lists the fixture setup and pass criteria.

The [Bring Up Test project](IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/) also provides direct links to its revision history, captured output, board configuration, source and flash tools.

- For ESP32-S3, use the ESP32-S3 Dev Module board profile or the equivalent for your setup.
- Set the upload speed to 921600 baud if your connection supports it.
- USB 5 V can power the board during flashing.

[Back to code examples](../README.md)

## About the example code

The test code exercises the main board functions during bring-up.

This test code is OPEN SOURCE and formatted for easier viewing.  Although is is not intended for real world use, it may be freely used, or modified as needed.
It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

## Further information

Additional information, and other technical details on this project, may be found in the related repository pages.

### Repository folders

 - **Code** *(Code examples for Arduino  IDE, Raspberry Pi and PlatformIO)*
 -  **Datasheets and Information** *(Component Datasheets, Schematics, Board Layouts, Photos, Technical Documentation)*
 - **Certification** *(Related Repository Project or Part, Certification Information)*

### Repository tabs

 - **Wiki** *(Related Repository Wiki pages and Technical User Information)*
 - **Discussions** *(Related Repository User Discussion Forum)*
 - **Issues** *(Related Repository Technical Issues and Fixes)*

### Community and support

[Project README](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor#readme)

## Further information

| Project resources | Community and support |
| --- | --- |
| [Code examples](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code) for firmware and sketches | [Discussions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/discussions) for questions and feedback |
| [Datasheets and information](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Documents) for hardware documentation | [Issues](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/issues) for bug reports and fixes |
| [Certification](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Documents/Certification) for project and component records | [Contact DitroniX](https://ditronix.net/pages/contact) |
| [Project documentation](https://ditronix.github.io/projects/ipem-s3-ai/) · [Product brochure](https://ditronix.github.io/projects/ipem-s3-ai/brochure/) | [Other DitroniX projects](https://github.com/DitroniX?tab=repositories) |

[Hackster](https://www.hackster.io/DitroniX) · [X / Twitter](https://twitter.com/DitroniX) · [LinkedIn](https://www.linkedin.com/in/g8puo/) · [Support the STEM projects](https://www.buymeacoffee.com/DitroniX)

**Dave Williams · Maidstone, UK**

Electronics engineer, software developer, R&D support, RF engineering, product certification and testing, and STEM ambassador.

## STEM

**Supporting [STEM Learning](https://www.stem.org.uk/)**

Life is one long exciting learning curve, help others by setting the seed to knowledge.

<p align="center"><a href="https://www.stem.org.uk/"><img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Learning.png" alt="DitroniX supporting STEM Learning" width="49%"></a> <img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Ambassadors%20Volunteer.png" alt="STEM Ambassadors Volunteer" width="49%"></p>

DitroniX.net
