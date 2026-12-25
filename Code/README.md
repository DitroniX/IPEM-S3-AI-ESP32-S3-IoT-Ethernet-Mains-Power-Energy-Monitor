# IPEM S3-AI firmware and examples

<!-- ditronix-code-introduction -->
Use this folder to explore the code and firmware for **IPEM S3-AI**. The available folders include `Arduino`, `DMA` and `PlatformIO`. Choose an example for your hardware, read its README, and check its dependencies and configuration before building or uploading.
<!-- /ditronix-code-introduction -->

<!-- ditronix-guide-links -->
## Find a guide

[Getting started](https://docs.ditronix.net/projects/ipem-s3-ai/ABC-of-Set-Up-and-Configuration) · [Jumper settings](https://docs.ditronix.net/projects/ipem-s3-ai/Jumper-Configurations) · [FAQ](https://docs.ditronix.net/projects/ipem-s3-ai/FAQ) · [Board devices](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Devices-and-Functions) · [Board updates](https://docs.ditronix.net/projects/ipem-s3-ai/Updates) · [Discussions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/discussions)
<!-- /ditronix-guide-links -->

## Board under test

The ESP32-S3 runs the application and interface checks while the ATM90E36A provides dedicated energy-metering measurements. The Bring-Up Test combines these functions into a repeatable report, helping check an assembled board and providing practical examples for your own firmware.

<p class="board-photos"><a href="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Under%20Test.png" target="_blank" rel="noopener noreferrer"><img src="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Under%20Test.png" alt="IPEM S3-AI on the test bench with an external OLED showing the bring-up result and live measurements" width="320"></a></p>

[Board under test guide](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Under-Test) · [Bring-Up Test firmware and instructions](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/)

## Reference documents

- [Board devices and functions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Board-Devices-and-Functions)
- [CT clamps](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E36A firmware example values](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values)
- [ATM90E36A register reference](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-Registers)

<!-- ditronix-code-index -->
## Example index

Read the chosen example’s README, configuration and source header before building or flashing. Match its board or hardware revision, dependencies, upload port and serial settings to your setup.

### Getting started

| Example or folder | What it provides |
| --- | --- |
| [Arduino](Arduino/) | Standalone Arduino sketches. Open a sketch from its own folder and follow its board and library settings. |
| [DMA](DMA/) | A self-contained development and testing area for raw waveform capture, including Arduino-framework and ESPHome examples, shared drivers, PC tools and test notes. Start with [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode). |
| [PlatformIO](PlatformIO/) | PlatformIO projects with a platformio.ini for target board, libraries, upload and serial settings. |
<!-- /ditronix-code-index -->

## Firmware tree

```text
Code/
├── Arduino/
│   ├── ADS1115_ADC_Test/               ADS1115 ADC
│   ├── DS3231SN_Test/                  RTC
│   ├── EEPROM_ReadOnly_Test/           EEPROM read
│   ├── EEPROM_WriteRead_Test/          EEPROM read/write
│   ├── Ethernet_Basic_LAN_DHCP_Ping/   Ethernet DHCP and ping
│   ├── Ethernet_Basic_LAN_Test/        Ethernet LAN
│   ├── Ethernet_Basic_Test/            Ethernet basic
│   ├── GetMAC_Serial_Test/             MAC address
│   ├── I2C_Port_Scanner_Test/          I²C scanner
│   ├── MicroSD_External_Test/          External microSD
│   ├── MicroSD_OnBoard_Test/           On-board microSD
│   ├── OLED_Test/                      OLED
│   ├── OneWire_Temperature_Test/       DS18B20 OneWire
│   ├── OPTO_PWM_Test/                  Opto PWM
│   ├── Panel_Test/                     Panel interface
│   ├── RGB_LED_Test/                   RGB LED
│   ├── RS_485_Comms_Bi-Directional/    RS-485 bidirectional
│   ├── RS_485_Comms_RX_Test/           RS-485 receive
│   ├── RS_485_Comms_TX_Test/           RS-485 transmit
│   ├── RS-485_EN_Toggle_Test/          RS-485 enable
│   ├── SPI_Port/                       SPI port
│   └── TMP102_Test/                    TMP102 temperature
├── DMA/                             DMA development and testing
│   └── WIP/
│       ├── PlatformIO/              Arduino-framework DMA examples
│       ├── ESPHome/                 ESPHome development variants
│       ├── common/                  Shared ATM receive driver
│       ├── PC/                      Capture and analysis tools
│       ├── docs/                    Setup and testing instructions
│       ├── examples/                Measured captures and plots
│       └── validation/              Build and hardware test notes
└── PlatformIO/
    ├── IPEM S3-AI ESP32-S3 Basic/      Development starting point
    ├── IPEM S3-AI ESP32-S3 Test/       GPIO and energy-meter tests
    └── IPEM S3-AI ESP32-S3 Bring Up Test/
        ├── include/                    Board and test configuration
        ├── src/                        Bring-up test firmware
        ├── Output.md                   Captured serial test output
        └── platformio.ini              Build, upload and monitor settings
```

The current production bring-up firmware is **v1.2612.04**. It checks the ATM90E36A, I²C devices, OneWire, microSD, Ethernet, supply voltage and board fixture connections.

- [Arduino](Arduino/) contains standalone Arduino IDE sketches for checking individual interfaces and devices, including Ethernet, I²C, the OLED, microSD, RS-485, and GPIO. Open the sketch folder for the device you want to test and select **ESP32S3 Dev Module** or the equivalent for your setup.
- [DMA](DMA/) keeps the DMA development examples and their tools together while they are tested and expanded. Follow [DMA Examples and Testing](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples) for capture commands and measured results; [Home Assistant / ESPHome](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI) links to the same maintained firmware.
- [PlatformIO](PlatformIO/) contains three complete projects for the IPEM S3-AI. Basic is the development starting point, Test exercises the main GPIOs and energy meter, and Bring-Up Test runs the production checks before packaging and shipping. Open each project at its own `platformio.ini`.

USB can power the ESP32-S3 during flashing. Use the firmware's fixture instructions when verifying board functions that need external signals or peripherals.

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

<!-- codex-code-tree -->
## Code tree

```text
Code/
├── Arduino/
├── DMA/
└── PlatformIO/
```

This tree lists the firmware and example areas in this repository.
<!-- /codex-code-tree -->
