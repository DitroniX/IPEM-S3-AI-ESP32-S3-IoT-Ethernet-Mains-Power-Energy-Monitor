## Getting started

Open an example from this folder, read its local README and source configuration, select the matching board and port, install the required libraries, and upload using the documented serial settings.


[PlatformIO users: browse the shared examples](../PlatformIO/) — compatible sketches are listed in both platform trees and use the same maintained firmware.

## Reference documents

- [Board devices and functions](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Devices-and-Functions)
- [CT clamps](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E36A firmware example values](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-firmware-example-values)
- [ATM90E36A register reference](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Registers)

<!-- ditronix-code-index -->
## Example index

**Arduino IDE board** · Select **ESP32S3 Dev Module** under **Tools → Board → ESP32 Arduino**. Open the example sketch and select the connected port.

### Getting started

| Example or folder | What it provides |
| --- | --- |
| [GetMAC Serial Test](GetMAC_Serial_Test/) | Print the Wi-Fi MAC address and ESP chip identifier on the serial console. |

### Inputs, outputs and I²C peripherals

| Example or folder | What it provides |
| --- | --- |
| [ADS1115 ADC Test](ADS1115_ADC_Test/) | Read and report measurements from the external ADS1115 ADC. |
| [DS3231SN Test](DS3231SN_Test/) | Exercise the DS3231 real-time clock. |
| [EEPROM ReadOnly Test](EEPROM_ReadOnly_Test/) | Read stored EEPROM data and write to address 10 for timing, despite the ReadOnly name. |
| [EEPROM WriteRead Test](EEPROM_WriteRead_Test/) | Exercise EEPROM access. Check the sketch for writes before running on a board with saved settings. |
| [I2C Port Scanner Test](I2C_Port_Scanner_Test/) | List addresses that acknowledge on the I²C bus. |
| [OneWire Temperature Test](OneWire_Temperature_Test/) | Exercise the 1-Wire sensor interface. |
| [OPTO PWM Test](OPTO_PWM_Test/) | Drive the opto-isolated output with a PWM test signal. |
| [RGB LED Test](RGB_LED_Test/) | Exercise the addressable RGB LED output. |
| [TMP102 Test](TMP102_Test/) | Read temperature from the TMP102 sensor. |

### Communications

| Example or folder | What it provides |
| --- | --- |
| [MQTT E36 Metering](MQTT_E36_Metering/) | SPI RMS voltage and four CT currents; single, split and three-phase profiles over Wi-Fi or Ethernet. |
| [MQTT Basics](MQTT_Basics/) | Real diagnostic messages over Wi-Fi or Ethernet, with Home Assistant discovery and optional Domoticz output. |
| [BLE Basics - Ping-Pong](BLE_Basics/) | Two boards exchange numbered Bluetooth LE requests and replies; includes a bounded faster-rate exercise. |
| [BLE Data Transfer](BLE_Data_Transfer/) | Transfer a 256 KiB binary stream with byte offsets, CRC32 and useful payload-rate measurements. |
| [BLE Scanner](BLE_Scanner/) | List nearby BLE advertisements, names where present, service identifiers and RSSI. |
| [Ethernet Basic LAN DHCP Ping](Ethernet_Basic_LAN_DHCP_Ping/) | Check wired network setup using DHCP and a ping test. |
| [Ethernet Basic LAN Test](Ethernet_Basic_LAN_Test/) | Check wired Ethernet link and network setup. |
| [Ethernet Basic Test](Ethernet_Basic_Test/) | Check wired Ethernet link and network setup. |
| [RS-485 EN Toggle Test](RS-485_EN_Toggle_Test/) | Toggle the RS-485 transceiver direction pin for a bench check. |
| [RS 485 Comms Bi-Directional](RS_485_Comms_Bi-Directional/) | Exercise RS-485 transmission and reception. |
| [RS 485 Comms RX Test](RS_485_Comms_RX_Test/) | Receive RS-485 traffic and report incoming data on the serial console. |
| [RS 485 Comms TX Test](RS_485_Comms_TX_Test/) | Send a test message over RS-485 and check it at a receiving device. |
| [SPI Port](SPI_Port/) | Exercise SPI port operation and data transfer. |

### Display and storage

| Example or folder | What it provides |
| --- | --- |
| [MicroSD Formatting](MicroSD_Formatting/) | Explicit USER-confirmed FAT32 formatting, exact file verification, heartbeat, dim RGB and optional OLED. |
| [MicroSD External Test](MicroSD_External_Test/) | Exercise the external microSD interface. |
| [MicroSD OnBoard Test](MicroSD_OnBoard_Test/) | Exercise the onboard microSD interface. |
| [OLED Test](OLED_Test/) | Exercise the OLED display and verify the output shown. |
| [Panel Test](Panel_Test/) | Check the display panel and its controls. |
<!-- /ditronix-code-index -->

** IPEM S3-AI ESP32-S3 IoT Ethernet Mains Power Energy Monitor **

------------

This folder contains Example Source Code.

  The purpose of the test code is to cycle through the various main functions of the board, as shown below, as part of board bring up testing.

  PlatformIO code will automatically load required libraries and configure board.   See platformio.ini for information,

  Remember!  If ESP32-S3 based:
  - You may set the BAUD rate to 921600 to speed up flashing.
  - The SDK does NOT need external power to flash and will take Power from the USB 5V.
  
  This test code is OPEN SOURCE and formatted for easier viewing.  Although is is not intended for real world use, it may be freely used, or modified as needed.
  It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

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
Arduino/
├── ADS1115_ADC_Test/
│   └── ADS1115_ADC_Test.ino
├── BLE_Basics/
│   ├── .gitignore
│   ├── BLE_Basics.ino
│   ├── ble_config.h
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
├── BLE_Data_Transfer/
│   ├── .gitignore
│   ├── BLE_Data_Transfer.ino
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   ├── transfer_config.h
│   └── VERSION.md
├── BLE_Scanner/
│   ├── .gitignore
│   ├── BLE_Scanner.ino
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── scanner_config.h
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
├── DMX_Bus_Monitor/
│   ├── .gitignore
│   ├── dmx_app.h
│   ├── DMX_Bus_Monitor.ino
│   ├── dmx_config.h
│   ├── integrity.h
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
├── DMX_Controller_Receiver/
│   ├── .gitignore
│   ├── dmx_app.h
│   ├── dmx_config.h
│   ├── DMX_Controller_Receiver.ino
│   ├── integrity.h
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
├── DMX_Throughput/
│   ├── .gitignore
│   ├── dmx_app.h
│   ├── dmx_config.h
│   ├── DMX_Throughput.ino
│   ├── integrity.h
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
├── DS3231SN_Test/
│   └── DS3231SN_Test.ino
├── EEPROM_ReadOnly_Test/
│   └── EEPROM_ReadOnly_Test.ino
├── EEPROM_WriteRead_Test/
│   └── EEPROM_WriteRead_Test.ino
├── Ethernet_Basic_LAN_DHCP_Ping/
│   └── Ethernet_Basic_LAN_DHCP_Ping.ino
├── Ethernet_Basic_LAN_Test/
│   └── Ethernet_Basic_LAN_Test.ino
├── Ethernet_Basic_Test/
│   └── Ethernet_Basic_Test.ino
├── GetMAC_Serial_Test/
│   └── GetMAC_Serial_Test.ino
├── I2C_Port_Scanner_Test/
│   └── I2C_Port_Scanner_Test.ino
├── MicroSD_External_Test/
│   └── MicroSD_External_Test.ino
├── MicroSD_Formatting/
│   ├── .gitignore
│   ├── BUILD_VALIDATION.json
│   ├── LICENSE
│   ├── MicroSD_Formatting.ino
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
├── MicroSD_OnBoard_Test/
│   └── MicroSD_OnBoard_Test.ino
├── MQTT_Basics/
│   ├── .gitignore
│   ├── LICENSE
│   ├── MQTT_Basics.ino
│   ├── mqtt_config.h
│   ├── mqtt_messages.h
│   ├── mqtt_secrets.example.h
│   ├── mqtt_transport.h
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   └── VERSION.md
├── MQTT_E36_Metering/
│   ├── .gitignore
│   ├── LICENSE
│   ├── meter_config.h
│   ├── meter_math.h
│   ├── meter_reader.h
│   ├── MQTT_BASICS_LICENSE
│   ├── mqtt_config.h
│   ├── MQTT_E36_Metering.ino
│   ├── mqtt_messages.h
│   ├── mqtt_secrets.example.h
│   ├── mqtt_transport.h
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   ├── spi_bus.h
│   └── VERSION.md
├── OLED_Test/
│   └── OLED_Test.ino
├── OneWire_Temperature_Test/
│   └── OneWire_Temperature_Test.ino
├── OPTO_PWM_Test/
│   └── OPTO_PWM_Test.ino
├── Panel_Test/
│   └── Panel_Test.ino
├── RGB_LED_Test/
│   └── RGB_LED_Test.ino
├── RS-485_EN_Toggle_Test/
│   └── RS-485_EN_Toggle_Test.ino
├── RS485_Bus_Scanner/
│   ├── .gitignore
│   ├── integrity.h
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── rs485_app.h
│   ├── RS485_Bus_Scanner.ino
│   ├── rs485_config.h
│   ├── SOURCE_MANIFEST.json
│   ├── VERSION.md
│   └── wire_format.h
├── RS485_Ping_Pong/
│   ├── .gitignore
│   ├── integrity.h
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── rs485_app.h
│   ├── rs485_config.h
│   ├── RS485_Ping_Pong.ino
│   ├── SOURCE_MANIFEST.json
│   ├── VERSION.md
│   └── wire_format.h
├── RS485_Throughput/
│   ├── .gitignore
│   ├── integrity.h
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── rs485_app.h
│   ├── rs485_config.h
│   ├── RS485_Throughput.ino
│   ├── SOURCE_MANIFEST.json
│   ├── VERSION.md
│   └── wire_format.h
├── RS_485_Comms_Bi-Directional/
│   └── RS_485_Comms_Bi-Directional.ino
├── RS_485_Comms_RX_Test/
│   └── RS_485_Comms_RX_Test.ino
├── RS_485_Comms_TX_Test/
│   └── RS_485_Comms_TX_Test.ino
├── SPI_Port/
│   └── SPI_Port.ino
├── TMP102_Test/
│   └── TMP102_Test.ino
├── IPEM-S3AI-BLE-Basics.zip
├── IPEM-S3AI-BLE-Data-Transfer.zip
├── IPEM-S3AI-BLE-Scanner.zip
├── IPEM-S3AI-DMX-Bus-Monitor.zip
├── IPEM-S3AI-DMX-Controller-Receiver.zip
├── IPEM-S3AI-DMX-Throughput.zip
├── IPEM-S3AI-MicroSD-Formatting.zip
├── IPEM-S3AI-MQTT-Basics.zip
├── IPEM-S3AI-MQTT-E36-Metering.zip
├── IPEM-S3AI-RS485-Bus-Scanner.zip
├── IPEM-S3AI-RS485-Ping-Pong.zip
├── IPEM-S3AI-RS485-Throughput.zip
└── README.md
```
<!-- /ditronix-project-tree -->

DitroniX.net
