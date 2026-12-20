**PlatformIO environment** · `esp32s3` (board `esp32-s3-devkitc-1`). Use this project’s `platformio.ini`. Build with `pio run -e esp32s3`, then add `-t upload` to upload.

  

# IPEM S3-AI - DitroniX Power Energy Monitor Firmware

## Project files

<!-- ditronix-project-tree -->
```text
IPEM S3-AI ESP32-S3 Test/
├── include/
│   ├── ATM90E3x.h
│   └── Hardware.h
├── src/
│   ├── ATM90E3x.cpp
│   └── main.cpp
├── Configuration Header Examples.md
├── Example Output E36.md
├── platformio.ini
└── README.md
```
<!-- /ditronix-project-tree -->

## Firmware tree

```text
Code/
├── Arduino/      23 standalone peripheral and interface sketches
└── PlatformIO/
    ├── IPEM S3-AI ESP32-S3 Basic/
    ├── IPEM S3-AI ESP32-S3 Test/       this project
    └── IPEM S3-AI ESP32-S3 Bring Up Test/  v1.2612.04
```

## Reference documents

- [Board devices and functions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Board-Devices-and-Functions)
- [CT clamps](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E36A firmware example values](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values)
- [ATM90E36A register reference](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-Registers)

## Development Code Variants

  

The release, and it's purpose, is to test the **IPEM S3-AI** board main GPIO's and ATM90E36, on reading data and outputting.

All **IPEM S3-AI** boards are tested using this firmware, in order to have a baseline test prior to shipping.
  
Powering up the board, will see LEDs flashing and the display, if connected, display the test text.

### ATM90E36
  

-  **[IPEM S3-AI Power Energy Monitor](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor)**

This code remains in Development as a means of Test and Bring-up Code. This accompanies the various Arduino code examples, which can be found [here](https://github.com/DitroniX/IPEM-Plus-ESP32-C5-LoRa-LoRaWAN-IoT-Mains-Power-Energy-Monitor).

## **Test Setup**

  

The test setup is an **IPEM S3-AI** board, either with, or without an OLED display plugged in.

The board jumpers are configured for single phase.  [Please see this information.](https://ditronix.github.io/projects/ipem-s3-ai/Jumper-Configurations.html)

Connect three CT Clamps, Input 1-3. Placed on a single phase. known resistive load live connection. The test baseline is using the YHDC SCT013000 100A / 50mA

My test lab setup uses 300W Resistive loads and an DAT01 Mains transformer, using the 12V AC output.

The Single Phase jumpers are inserted, so the 12V AC RMS voltage on input one, is also connected to input 2 and 3.

  
  

## **Jumpers**

It is important to ensure the 2mm jumpers are inserted as shown below.

[Jumper Configurations](https://ditronix.github.io/projects/ipem-s3-ai/Jumper-Configurations.html)
  

## **The Code**


The code is developed using PlatformIO
 
Launch PlatformIO and open the **IPEM S3-AI Test Code** [PlatformIO Folder](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code)
  

## **Firmware Options**

In the IPEM S3-AI Test Code, you have some initial test options.

# Software Switches

## Hardware.h

-  **EnableBasicLoop**

*- Set to true to display, in Serial Monitor, loop readings and displaying only one per reset cycle. Default false.*

-  **EnableDisplayBoardConfiguration**

*- Set to true to display, in Serial Monitor, board software configuration Information if DisplayFull is true. Default true.*

-  **EnableOLEDLoop**

*- Set to false to enable OLED Display in Loop. Over-ride via I2C Scan. Check OLED Instance below, for OLED Selection.* Default true.

  

**OLED**

If you connect an OLED Display, the firmware should automatically detect this in the I2C Scan and enable the OLED 'driver'.

  

**Current Clamp Inputs**

By Default the IPEM S3-AI is setup for standard YHDC SCT013000 100A / 50mA

https://ditronix.github.io/projects/ipem-s3-ai/AC-Current-and-Power-Monitoring.html 

https://ditronix.github.io/projects/ipem-s3-ai/AC-Mains-Voltage-Sense-Input.html 

## SDK Boards

  

- The **[IPEM S3-AI](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor)** Development Code contains a number of features, which may be either used purely for development, a basis for your own firmware, or with features enabled (via software switches), provide a complete firmware solution, publishing to the outside World.

This firmware has evolved over time and although originally was purely for bring-up testing, it has expanded into much more. It has developed way past its original bring-up task and is now quite comprehensive. It is though, still work in progress and free to be adapted and used.

This test code is OPEN SOURCE and formatted for easier viewing. It may be freely used, or modified as needed. You may use as is, use for bring-up development, simply use the bits you like! final use and for full IoT publishing. It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

  

## **FLeX Updates**

- 260817 - Initial 260817 Release for IPEM S3-AI ATM90E36

  

**Continual Development**

  

Due to the nature of this firmware, this code remains under development and is subject to change, improvements and additions.

During any development, the firmware is carefully tested on the range of supported boards. However, should you notice a gremlin, please feel free to let us know!

**Acknowledgements**

Base 90E36 register formulation is based on the original excellent ground work from Tisham Dhar, whatnick \| ATM90E36 Energy Monitor Core. This then being adapted over time where needed.

VSCode / Platform IO base, ATM90E36 Registers/Code Merged, Adapted, Updated, Software Logic/Routines, Bring Up Firmware, Comprehensive Functions and Wi-Fi integration such as OTA, Domoticz Integration etc. by Date Williams.

[Project README](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor#readme)

## Further information

| Project resources | Community and support |
| --- | --- |
| [Code examples](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code) for firmware and sketches | [Discussions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/discussions) for questions and feedback |
| [Datasheets and information](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Datasheets%20and%20Information) for hardware documentation | [Issues](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/issues) for bug reports and fixes |
| [Certification](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Certification) for project and component records | [Contact DitroniX](https://ditronix.net/pages/contact) |
| [Project documentation](https://ditronix.github.io/projects/ipem-s3-ai/) · [Product brochure](https://ditronix.github.io/projects/ipem-s3-ai/brochure/) | [Other DitroniX projects](https://github.com/DitroniX?tab=repositories) |

[Hackster](https://www.hackster.io/DitroniX) · [X / Twitter](https://twitter.com/DitroniX) · [LinkedIn](https://www.linkedin.com/in/g8puo/) · [Support the STEM projects](https://www.buymeacoffee.com/DitroniX)

**Dave Williams · Maidstone, UK**

Electronics engineer, software developer, R&D support, RF engineering, product certification and testing, and STEM ambassador.

## STEM

**Supporting [STEM Learning](https://www.stem.org.uk/)**

Life is one long exciting learning curve, help others by setting the seed to knowledge.

<p align="center"><a href="https://www.stem.org.uk/"><img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Learning.png" alt="DitroniX supporting STEM Learning" width="49%"></a> <img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Ambassadors%20Volunteer.png" alt="STEM Ambassadors Volunteer" width="49%"></p>
