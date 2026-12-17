# IPEM S3-AI firmware and examples

## Reference documents

- [CT clamps](https://ditronix.github.io/projects/ipem-s3-ai/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://ditronix.github.io/projects/ipem-s3-ai/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E36A register reference](https://ditronix.github.io/projects/ipem-s3-ai/ATM90E36A-Registers)

For calibration defaults, gain settings and bench-test examples, see [ATM90E36A firmware example values](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values).

<!-- ditronix-code-index -->
## Example index

Read the chosen example’s README, configuration and source header before building or flashing. Match its board or hardware revision, dependencies, upload port and serial settings to your setup.

### Getting started

| Example or folder | What it provides |
| --- | --- |
| [Arduino](Arduino/) | Standalone Arduino sketches. Open a sketch from its own folder and follow its board and library settings. |
| [PlatformIO](PlatformIO/) | PlatformIO projects with a platformio.ini for target board, libraries, upload and serial settings. |
<!-- /ditronix-code-index -->

## Firmware tree

```text
Code/
├── Arduino/
│   └── OneWire_Temperature_Test/       DS18B20 OneWire example
└── PlatformIO/
    ├── IPEM S3-AI ESP32-S3 Basic/      Development starting point
    ├── IPEM S3-AI ESP32-S3 Test/       GPIO and energy-meter tests
    └── IPEM S3-AI ESP32-S3 Bring Up Test/
        ├── include/                    Board and test configuration
        ├── src/                        Bring-up test firmware
        ├── Output.md                   Captured serial test output
        └── platformio.ini              Build, upload and monitor settings
```

The current production bring-up firmware is **v1.2612.02**. It checks the ATM90E36A, I²C devices, OneWire, microSD, Ethernet, supply voltage and board fixture connections.

- [Arduino](Arduino/) contains standalone Arduino IDE sketches for checking individual interfaces and devices, including Ethernet, I²C, the OLED, microSD, RS-485, and GPIO. Open the sketch folder for the device you want to test and select **ESP32S3 Dev Module** or the equivalent for your setup.
- [PlatformIO](PlatformIO/) contains three complete projects for the IPEM S3-AI. Basic is the development starting point, Test exercises the main GPIOs and energy meter, and Bring-Up Test runs the production checks before packaging and shipping. Open each project at its own `platformio.ini`.

USB can power the ESP32-S3 during flashing. Use the firmware's fixture instructions when verifying board functions that need external signals or peripherals.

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
