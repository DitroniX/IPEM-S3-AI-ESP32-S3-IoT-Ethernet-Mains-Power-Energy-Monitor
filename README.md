# IPEM S3-AI ESP32-S3 ATM90E36A IoT Ethernet Mains Power Energy Monitor

**IPEM S3-AI** monitors mains voltage, current, power and energy for home, solar and industrial projects, combining an ESP32-S3, CT or Rogowski sensor inputs, Ethernet, Wi-Fi and isolated PoE.

<!-- ditronix-guide-links -->
## Find a guide

[Getting started](https://docs.ditronix.net/projects/ipem-s3-ai/ABC-of-Set-Up-and-Configuration) · [Jumper settings](https://docs.ditronix.net/projects/ipem-s3-ai/Jumper-Configurations) · [FAQ](https://docs.ditronix.net/projects/ipem-s3-ai/FAQ) · [Board devices](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Devices-and-Functions) · [Board updates](https://docs.ditronix.net/projects/ipem-s3-ai/Updates) · [Discussions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/discussions)
<!-- /ditronix-guide-links -->

## Board at a glance

| What it offers | Details |
| --- | --- |
| Power and energy monitoring | ATM90E36A metering, with jumper configurations for single-phase, split-phase and three-phase installations. |
| Current sensors | Four current inputs for CT clamps or Rogowski coils, with per-channel selection. |
| Networking | W5500 Ethernet on a dedicated SPI bus, plus ESP32-S3 Wi-Fi and Bluetooth LE. |
| Power options | USB, external AC/DC input or isolated Power over Ethernet. |
| Interfaces and control | RS485, ADS1115 ADC inputs, expansion headers and jumper-selected OPTO/PWM or OneWire operation. |
| Time and storage | DS3231SN real-time clock with optional battery backup, plus a microSD socket. |
| Development | Arduino examples and PlatformIO projects for testing, custom firmware and integration. |

## Production board

<p class="board-photos">
<a href="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Board.png" target="_blank" rel="noopener noreferrer"><img src="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Board.png" alt="IPEM S3-AI production board - component side" width="420"></a>
<a href="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Board%20Bottom.png" target="_blank" rel="noopener noreferrer"><img src="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Board%20Bottom.png" alt="IPEM S3-AI production board - underside" width="240"></a>
</p>

Component side and underside of the black production board. Select either photo for the full-size view.

## Repository folders

- [Images](Images/) - product photos, board images and branding.
- [Documents](Documents/) - schematics, datasheets, diagrams, jumper illustrations, guides, register references and certification.
- [Code](Code/) - Arduino examples and PlatformIO projects.

The main repository stores the shared graphics used by the Wiki and documentation website.

## Flash an existing build

The Bring-Up Test includes an optional **Flash Existing Build** shortcut for uploading the last compiled firmware without rebuilding it. After building once, run the supplied VS Code task, or use its status-bar button with the Simple Task Buttons extension. Following a successful flash, the helper opens the serial monitor for checking the board's output.

See [reflashing an existing build](Code/PlatformIO/IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/#reflash-an-existing-build) for setup, port selection and the Windows/ESP32-S3 assumptions. Rebuild first whenever you want source changes included.

## Reference documents

- [ATM90E36A register reference](https://ditronix.github.io/projects/ipem-s3-ai/ATM90E36A-Registers)

**Supporting STEM Electronic Internet of Things & Home Automation Technology for Smart Energy Monitoring**

![IPEM S3-AI](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/blob/main/Images/IPEM%20S3-AI%20-%20Overview.png)

[Firmware and examples](Code/) · [CT Clamps](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---CT-Clamps) · [Rogowski Coils](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---Rogowski-Coils) · [ATM90E36A firmware example values](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values) · [Project updates](#updates)

<p align="center"><a href="#purchase"><img src="https://img.shields.io/badge/Purchase-IPEM%20S3--AI-176B3A?style=for-the-badge" alt="Purchase IPEM S3-AI"></a></p>

<p align="center">  </p>

<p align="center"><a href="https://ditronix.net/pages/contact"><img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/Customised%20Boards.png" alt="Customised Boards and R&amp;D Support" width="32%"></a>  </p>

## Main devices and interfaces

-   Espressif ESP32-S3-WROOM-1U-N16R8
-   Microchip (ATMEL) ATM90E36A
-   Ethernet (on Dedicated SPI Port) W5500
-   Ethernet PoE (Isolated) SI3402
-   RS-485 (DMX/MODBUS) CS48520AD
-   RTC DS3231SN
-   MicroSD Socket
-   Galvanically Isolated OPTO Output
-   OneWire support on the shared GPIO39 (OPTO_PWM) pin
-   ADC ADS1115
-   Flexible Board Power (DC/AC/PoE)
-   DIN Mountable with Interface Connectors

### ATM90E32 Variant

An ATM90E32AS version of **IPEM S3-AI** could be provided, if required, as a custom board.

## Additions to the IPEM family

-   The IPEM S3-Ai Expands the popular IPEM Mains Energy Monitors even further by including the powerful ESP32-S3.
-   For Home Assistant (ESPHome), users, the Ethernet W5500 interface and ATM90E36A are now on separate SPI ports.
-   For Power Analysis users, by incorporating the powerful Espressif S3 MCU, with it's Dual-core Tensilica Xtensa LX7 processor (up to 240 MHz), you are able to take advantage of it's built-in vector instruction sets to accelerate machine-learning math operations.
-   LLM, AI and TinyML integration includes the option to run quantized, lightweight models locally, such as TensorFlow Lite Micro.
-   For remote users, the Ethernet with PoE enables the board to be powered separately from the local supply.
-   The DS3231SN Real-Time-Clock, with optional battery backup, ensures any timestamps are accurate.
-   A MicroSD card interface is included (under-board), for any special configurations and logging, where needed.

## Board and enclosure

![IPEM S3-AI](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/blob/main/Images/IPEM%20S3-AI%20-%20DIN%20Enclosure.png)



## About IPEM S3-AI

### What is IPEM S3-AI?

**IPEM S3-AI**  is an acronym for  **IoT Power Energy Monitor**

**IPEM S3-AI**  is a compact and powerful STEM Community board which is designed for IoT monitoring of mains power circuits.

Incorporating the popular ATM90E36A, this high-precision, poly-phase energy metering IC is designed for advanced power monitoring in residential, commercial, and industrial systems.

By incorporating the powerful Espressif S3 MCU, with it's Dual-core Tensilica Xtensa LX7 processor (up to 240 MHz), you are able to take advantage of it's built-in vector instruction sets to accelerate machine-learning math operations.

LLM and AI Integration TinyML & Offline AI capability by running quantized, lightweight models locally (e.g., TensorFlow Lite Micro) for offline tasks.

**IPEM S3-AI** Also features a separate dedicated SPI port for the Ethernet.

### What is a Power Energy Monitor?

A power energy monitor is a device that safely samples the AC voltage and current flow, from one, or more, electrical phases, and from this, derives a range of accurate mains power measurements which can then be used for smart metering, or energy monitoring purposes.

These individual measurements can then be extrapolated into a range of useful real-time data such as total RMS power, active, re-active power, harmonic power, power factor, phase angles, frequency, etc.

The purpose of extracting the power energy data within Solar Inverter installations, as an example, will enable you to much better manage what you do with the available energy, ways of storage, EV Charging, divert under certain conditions, and control flow from, and to, the grid.

All this data is far more extended information than the basic electric meter functionality, allowing for smart IoT systems and greater efficient use of our own energy. It may sound complicated but it does not need to be and all depends on your setup, use-case and what you want to achieve.

### Where can IPEM S3-AI be used?

The  **IPEM S3-AI**  board can be used in a number of projects and installations such as:

-   Homes
-   Education
-   Offices
-   Commercial
-   Factories
-   Farms
-   EV Charging
-   Smart Metering
-   Greenhouses
-   Industry
-   Solar Farms
-   Wind Farms
-   Off Grid Systems

## Hardware specifications

Production board revision 1.2611.104.

 - **Espressif ESP32-S3-WROOM-1U-N16R8**
	 - Xtensa® dual-core 32-bit LX7 microprocessor (Clock frequency up to 240 MHz)
	 - ESP32-S3-WROOM-1U-N16R8
	 - Edge AI and AIoT Computing Applications
	 - Dedicated vector instructions designed to accelerate neural network (NN)
	 - 16 MB Quad SPI Flash and 8 MB PSRAM (Pseudo Static RAM)
	 - 512 KB SRAM and 384 KB ROM
	 - 2.4 GHz Wi-Fi (802.11 b/g/n up to 150 Mbps), Bluetooth®  and Bluetooth 5 Low Energy (LE), with long-range support
	 - AI Acceleration vector instructions that accelerate neural network computing and signal processing workloads
	 - Ultra-Low Power (ULP) Co-processor allows the module to remain in deep sleep while performing simple tasks, preserving battery life

 - **Microchip ATM90E36A**
	 - High-performance poly-phase energy metering
	 - Wide Dynamic Range 6000:1
	 - Supports 3-phase 4-wire, 3-phase 3-wire, 2-phase, split-phase systems and singles phases
	 - High Accuracy Measuring active energy to within ±0.1% and reactive energy to ±0.2%

 - **Ethernet (on Dedicated SPI Port)**
	 -   W5500 - Ethernet Controller with Full TCP/IP Stack
	 -   SI3402 - Isolated IEEE 802.3af Type 1 PoE

 - **RS-485 / DMX / MODBUS**
	 - CS48520AD - High-speed, half-duplex RS-485
	 - For local data gathering and interfacing
	 - For connection to other site equipment and sensors

 - **Real Time Clock**
	 - DS3231SN - Accurate RTC (with optional Battery Backup)

 - **MicroSD**
	 - On-board MicroSD Holder (Board Underside)

 - **OPTO Output**
	 - Galvanically Isolated Output

 - **OneWire**
   - Powered DS18B20 support on GPIO39 (OPTO_PWM) with jumper selection and an external pull-up.
   - See the [OneWire setup](https://ditronix.github.io/projects/ipem-s3-ai/Interfaces-and-Measurements.html#onewire-and-the-optopwm-connector) for wiring and jumper settings.

 - **I²C peripherals**
   - TMP102 board temperature sensor and 24C64 EEPROM, alongside the ADS1115 and DS3231SN.
   - OLED connection on GP8 (SDA) and GP9 (SCL) for a compatible optional display.

 - **ADS1115**
	 - DC Voltage Sensing
	 - Jumper-selectable 0–3.3 V analog input or 5–75 V DC sensing on ADC3

 - **Board Power**
	 - USB C 5V
	 - DC Input 5-20V
	 - AC Input 8–19 V RMS
	 - PoE 37–57 V DC operating range

 - **DIN Mountable**
	 - External Interface (12W)
	 - SPI Interface (6W)

## Interfaces and measurements

See the [Interfaces and measurements wiki](https://ditronix.github.io/projects/ipem-s3-ai/Interfaces-and-Measurements.html) for OneWire setup, RS-485, calibration, CT and Rogowski inputs, supported mains configurations and the ATM90E36A measurement list.

- **Board setup** · [Expansion ports and pinouts](https://ditronix.github.io/projects/ipem-s3-ai/Expansion-Ports-and-Pinouts.html), [GPIO pin matrix](https://ditronix.github.io/projects/ipem-s3-ai/GPIO-Pin-Matrix.html), [jumper configurations](https://ditronix.github.io/projects/ipem-s3-ai/Jumper-Configurations.html) and [schematic information](https://ditronix.github.io/projects/ipem-s3-ai/Schematic-Diagrams.html)
- **Metering** · [AC mains voltage sense input](https://ditronix.github.io/projects/ipem-s3-ai/AC-Mains-Voltage-Sense-Input.html), [AC current and power monitoring](https://ditronix.github.io/projects/ipem-s3-ai/AC-Current-and-Power-Monitoring.html) and [ATM90E36A registers](https://ditronix.github.io/projects/ipem-s3-ai/ATM90E36A-Registers.html)
- **Power and peripherals** · [AC or DC powering](https://ditronix.github.io/projects/ipem-s3-ai/AC-or-DC-Powering.html), [PoE](https://ditronix.github.io/projects/ipem-s3-ai/PoE-(Power-over-Ethernet).html) and [I²C](https://ditronix.github.io/projects/ipem-s3-ai/I2C.html)

## Programming and development


Development is primarily supported through Visual Studio Code (VSCode) and Arduino IDE. This also includes platforms like ESPHome.

A range of libraries are already available which support the devices on the  **IPEM S3-AI**  such as the:

-   ESP32-S3 N16R8
-   ATM90E36A
-   W5500
-   24C64
-   DS3231SN
-   TMP102
-   WS2812

Code support is available in my existing  [GitHub](https://github.com/DitroniX)  IPEM and FLiX repositories, with a specific core IPEM S3-AI [code](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code)  repository being provided as the board evolves, together with a new FLiX test and bring up firmware, which is in development.

Home Assistant is fully supported via ESPHome Firmware.

This is a worldwide community project and is able to be integrated in so many systems.

## Purchase

Buy IPEM S3-AI boards and complete kits directly from the DitroniX website. The kit includes a DIN enclosure, and accessories are also available separately. Check the eBay store for current listings.

<p align="center"><a href="https://ditronix.net/"><img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/DitroniX%20Shop.png" alt="DitroniX Shop" width="49%"></a> <a href="https://www.ebay.co.uk/usr/ditronixuk"><img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/eBay%20Shop.png" alt="DitroniX eBay Store" width="49%"></a></p>

## Updates

- **2026-12-10** · Released [IPEM S3-AI Bring-Up Test firmware v1.2612.01](Code/PlatformIO/IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/) for pre-shipment testing of rev 104 boards. It reports PASS, FAIL and SKIP and shows live three-phase voltage and current on an optional OLED.
- **2026-11-12** · First production released.  More boards on order to fulfil increased orders
- **2026-09-12** · Finalising board in preparation for full production this month.
- **2026-08-16** · Pre-Production Boards in test, in preparation for full production
- **2026-07-31** · Pre-Production Boards ordered
- **2026-06-28** · IPEM S3-AI Available for Pre-Ordering (Shipping August 2026)
- **2026-06-28** · IPEM S3-AI Proto board in Production
- **2026-06-27** · Schematics and Board Layout Complete
- **2026-07-20** · Feature set and Design Complete
- **2026-07-10** · BOM Component Selection
- **2026-06-17** · Preliminary Launch Information

------------

## DMA learning examples

[DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode) · [DMA Examples and Testing](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples) · [DMA firmware and PC tools](Code/DMA/) · [Home Assistant / ESPHome](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI)

## Further information

| Project resources | Community and support |
| --- | --- |
| [Code examples](Code/) for Arduino IDE and PlatformIO | [Discussions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/discussions) for questions and feedback |
| [Documents](Documents/) for schematics, diagrams, datasheets and technical guides | [Issues](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/issues) for bug reports and fixes |
| [Certification](Documents/Certification/) for project and component records | [Contact DitroniX](https://ditronix.net/contact/) |
| [Project wiki](https://ditronix.github.io/projects/ipem-s3-ai/) for setup and technical guidance | [Other DitroniX projects](https://github.com/DitroniX?tab=repositories) |

[Hackster](https://www.hackster.io/DitroniX) · [X / Twitter](https://twitter.com/DitroniX) · [LinkedIn](https://www.linkedin.com/in/g8puo/) · [Support the STEM projects](https://www.buymeacoffee.com/DitroniX)

**Dave Williams · Maidstone, UK**

Electronics engineer, software developer, R&D support, RF engineering, product certification and testing, and STEM ambassador.

## STEM

**Supporting [STEM Learning](https://www.stem.org.uk/)**

Life is one long exciting learning curve, help others by setting the seed to knowledge.

<p align="center"><a href="https://www.stem.org.uk/"><img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Learning.png" alt="DitroniX supporting STEM Learning" width="49%"></a> <img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Ambassadors%20Volunteer.png" alt="STEM Ambassadors Volunteer" width="49%"></p>
