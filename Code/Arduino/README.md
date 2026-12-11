<!-- ditronix-code-index -->
## Example index

Open the selected sketch from its own folder in Arduino IDE. Use the board, libraries and serial settings specified in the sketch or its own README, then select the board and port before uploading.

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
  - Set the BOARD to ESP32-S3 DEV MODULE (or similar).
  - You may set the BAUD rate to 921600 to speed up flashing.
  - The SDK does NOT need external power to flash and will take Power from the USB 5V.
  
  This test code is OPEN SOURCE and formatted for easier viewing.  Although is is not intended for real world use, it may be freely used, or modified as needed.
  It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

## **Further Information**

Additional information, and other technical details on this project, may be found in the related repository pages.

**Repository Folders**

 - **Code** *(Code examples for Arduino  IDE, Raspberry Pi and PlatformIO)*
 -  **Datasheets and Information** *(Component Datasheets, Schematics, Board Layouts, Photos, Technical Documentation)*
 - **Certification** *(Related Repository Project or Part, Certification Information)*

**Repository Tabs**

 - **Wiki** *(Related Repository Wiki pages and Technical User Information)*
 - **Discussions** *(Related Repository User Discussion Forum)*
 - **Issues** *(Related Repository Technical Issues and Fixes)*

***

We value our Customers, Users of our designs and STEM Communities, all over the World . Should you have any other questions, or feedback to share to others, please feel free to:

* Visit the related [Project](https://github.com/DitroniX?tab=repositories) *plus the related* **Discussions** and **Wiki** Pages.  See tab in each separate repository.
* **Project Community Information** can be found at https://www.hackster.io/DitroniX
* [DitroniX.net Website - Contact Us](https://ditronix.net/contact/)
* **Twitter**: [https://twitter.com/DitroniX](https://twitter.com/DitroniX)
* [Supporting the STEM Projects - BuyMeACoffee](https://www.buymeacoffee.com/DitroniX)
*  **LinkedIN**: [https://www.linkedin.com/in/g8puo/](https://www.linkedin.com/in/g8puo/)

***Dave Williams, Maidstone, UK.***

Electronics Engineer | Software Developer | R&D Support | RF Engineering | Product Certification and Testing | STEM Ambassador

## STEM

**Supporting [STEM Learning](https://www.stem.org.uk/)**

Life is one long exciting learning curve, help others by setting the seed to knowledge.

![DitroniX Supporting STEM](https://hackster.imgix.net/uploads/attachments/1606838/stem_ambassador_-_100_volunteer_badge_edxfxlrfbc1_bjdqharfoe1_xbqi2KUcri.png?auto=compress%2Cformat&w=540&fit=max)
