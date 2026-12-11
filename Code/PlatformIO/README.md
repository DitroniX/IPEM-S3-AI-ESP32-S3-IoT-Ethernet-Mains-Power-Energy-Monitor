# IPEM S3-AI PlatformIO Examples

<!-- ditronix-code-index -->
## Example index

Open the individual example folder containing `platformio.ini`. Read that file for the board, dependencies and serial settings. Build with `pio run`, upload with `pio run -t upload`, and open the monitor with `pio device monitor`. Select the correct port if auto-detection fails.

### Getting started

| Example or folder | What it provides |
| --- | --- |
| [IPEM S3-AI ESP32-S3 Basic](IPEM%20S3-AI%20ESP32-S3%20Basic/) | Check basic board initialization, pin assignments and serial output before testing individual peripherals. |
| [IPEM S3-AI ESP32-S3 Bring Up Test](IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/) | Check basic board initialization, pin assignments and serial output before testing individual peripherals. |

### Firmware and reference

| Example or folder | What it provides |
| --- | --- |
| [IPEM S3-AI ESP32-S3 Test](IPEM%20S3-AI%20ESP32-S3%20Test/) | Board-specific firmware source and setup files. |
<!-- /ditronix-code-index -->

This folder contains example code for the IPEM S3-AI ESP32-S3 IoT Ethernet Mains Power Energy Monitor.

## PlatformIO projects

### Bring-Up Test firmware

[Bring-Up Test](IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/) runs the production checks on assembled rev 104 boards before packaging and shipping. It reports PASS, FAIL and SKIP over serial and shows live voltage and current for all three phases on an optional 0.9-inch I²C OLED.

### Other test firmware

- [Basic](IPEM%20S3-AI%20ESP32-S3%20Basic/) provides a starting point for IPEM S3-AI development.
- [Test](IPEM%20S3-AI%20ESP32-S3%20Test/) exercises the main GPIOs and reads measurements from the ATM90E36 energy meter.

## Getting started

Open the individual project folder in PlatformIO. Its `platformio.ini` selects the board and declares the library dependencies. The bring-up project README lists the fixture setup and pass criteria.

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
