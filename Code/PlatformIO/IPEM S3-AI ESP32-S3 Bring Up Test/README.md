# IPEM S3-AI Bring-Up Test

Firmware v1.2612.04 is used to bring up and test assembled IPEM S3-AI rev 104 boards before packaging and shipping. It runs one test cycle per reset, reports PASS, FAIL or SKIP for each automated check, then runs the GPIO2 and dim-blue RGB LED heartbeat.

## Project files

<!-- ditronix-project-tree -->
```text
IPEM S3-AI ESP32-S3 Bring Up Test/
├── include/
│   ├── ATM90E36A.h
│   ├── BoardConfig.h
│   ├── EthernetTest.h
│   ├── FixtureTests.h
│   ├── Hardware.h
│   ├── SensorTests.h
│   └── TestOutput.h
├── src/
│   ├── ATM90E36A.cpp
│   ├── EthernetTest.cpp
│   ├── FixtureTests.cpp
│   ├── main.cpp
│   └── SensorTests.cpp
├── tools/
│   └── flash_existing.ps1
├── Output.md
├── platformio.ini
├── README.md
└── REVISIONS.md
```
<!-- /ditronix-project-tree -->
Use these links when browsing the project online:

- [Revision history](REVISIONS.md) — latest firmware changes first.
- [Captured serial output](Output.md) — example bring-up report.
- [PlatformIO configuration](platformio.ini) — board, libraries, upload and monitor settings.
- [`BoardConfig.h`](include/BoardConfig.h) — user test/calibration settings and fixed board definitions.
- [`src/`](src/) — firmware source code.
- [`tools/`](tools/) — optional helper for reflashing an existing build.

## Run the test

1. Open this folder in PlatformIO and select `esp32s3`.
2. Review `include/BoardConfig.h` for board and fixture settings. PlatformIO detects the serial port automatically. If it finds multiple ports, select the board port for upload and monitoring.
3. Upload, open the serial monitor at **115200 baud**, and reset the board to capture the full report.

When a compatible 0.9-inch I²C OLED is connected and enabled, it shows the startup message, then the overall PASS/FAIL and real-time RMS voltage and current for phases L1, L2 and L3. The readings refresh once per second while the board-test result stays visible.

## Reflash an existing build

The optional [`tools/flash_existing.ps1`](tools/flash_existing.ps1) helper uploads the last compiled factory image without rebuilding. Build the `esp32s3` environment once, then use **Flash Existing Build** from VS Code's **Run Task** menu. With the **Simple Task Buttons** extension installed, the supplied button configuration also adds it to the status bar. The PowerShell editing extension is optional.

The helper uses Windows PowerShell, PlatformIO Core and esptool. It expects `.pio/build/esp32s3/firmware.factory.bin`, flashes the merged image at address `0x0`, and opens a 115200-baud serial monitor after a successful upload. Compiled images remain excluded from the repository; each user builds their own image first. Source changes are not checked, so rebuild whenever you want those changes included.

It reads the first `upload_port` or `monitor_port` assignment in `platformio.ini`. Otherwise, it uses description-based filtering to avoid Bluetooth ports and prefer USB serial devices, prompting when multiple candidates remain. This filtering is a convenience rather than device identification. The parser is intended for this single-environment project and does not resolve PlatformIO inheritance or multiple environments.

Before flashing, it stops **all running PlatformIO serial monitors**, including those for other projects. It assumes ESP32-S3, the `esp32s3` environment and 921600 upload baud, and it monitors the same port after reset. Review the settings and port-selection logic before adapting it to another board or a native USB setup that changes COM ports after reset.

## User board configuration

Edit the **user-adjustable** section at the top of `include/BoardConfig.h` before building:

- `TestOneWire` — enable or skip the DS18B20/OneWire fixture test.
- `TestMicroSd` — enable or skip the onboard microSD test.
- `TestEthernet` — enable the W5500 physical-link, DHCP and gateway-ping test, or set `false` for a light run without Ethernet cabling or PoE.
- `RequirePanelMicroSd` — require the optional display-panel microSD fixture; leave `false` when it is not fitted.
- `EnableSerialColours` — optional ANSI colouring for PASS/FAIL labels. Leave `false` in the PlatformIO serial monitor because it displays ANSI escape codes literally; enable only in a colour-capable terminal.
### ATM90E36A line-frequency register

`LineFreq` is shared by the voltage and current channels. Typical values are **389 for 50 Hz** and **4485 for 60 Hz**.

### ATM90E36A voltage registers

- `PGAGain` — voltage-channel programmable-gain setting.
- `VoltageGain1`, `VoltageGain2`, `VoltageGain3` — separate voltage calibration registers for V1, V2 and V3.

### ATM90E36A current registers

- `CurrentGainCT1`, `CurrentGainCT2`, `CurrentGainCT3`, `CurrentGainCTN` — separate calibration registers for CT1, CT2, CT3 and CTN.
- `CurrentScaleCT1` — CT1 primary-current scaling applied after the ATM reading.
- `CurrentNoiseFloorAmps` — current noise floor; readings below this magnitude are reported as zero.

For calibration examples and sensor-specific guidance, see the [ATM90E36A firmware example values](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values), [AC current and power CT clamp notes](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---CT-Clamps), and [Rogowski coil notes](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---Rogowski-Coils).

The remaining `BoardConfig.h` section contains fixed rev 1.2611.104 PCB pins, buses and timing values. Do not change those definitions unless the hardware revision changes.

### Calibration reference notes

The supplied board is ready to use with the factory baseline: the voltage channel was calibrated using a 12 V AC isolated input (approximately 18 V RMS at the 240 V measurement-input setting), and the current channel is set for an SCT-013-000 100 A / 50 mA CT clamp. Most users should not need to change the calibration values unless the transformer, input arrangement or CT sensor is changed.

These are starting-point examples only; verify final values against a known reference meter if the hardware or sensors are changed:

- `LineFreq`: `389` for 50 Hz or `4485` for 60 Hz.
- ATM90E36A voltage gain: approximately `20200` for a 240 V setup or `9700` for a 120 V setup. Roughly 100 gain counts changes the measured voltage by about 1 V.
- SCT-013-000 100 A / 50 mA CT current gain: approximately `33500` as a starting value. Roughly 500 gain counts changes the measured current by about 0.01 A.
- ATM90E36A voltage registers use a `/100` scale and current registers use a `/1000` scale. Power is measured independently for each CT channel; it must not be inferred by adding currents together.
- The reference firmware averages 25 samples with a 20 ms interval to reduce jitter. The bring-up test may use different sampling because it is designed to complete quickly.

`include/BoardConfig.h` is split into two sections: user-adjustable test and calibration settings at the top, followed by fixed board-hardware definitions. Normal setup changes should be made only in the user section; the board section documents the PCB wiring and should remain unchanged unless the hardware revision changes.

## What the firmware checks

- **ATM90E36A.** SPI configuration reads back correctly and the reported checksum flags are clear. The report shows the configured wiring mode, S0/S1 and E0/E1, RMS voltage V1–V3 and its average, RMS current CT1–CT3 and CTN, CT1–CT3 total, frequency, and die temperature.
- **ADS1115.** Reads 50 samples per channel and reports raw and scaled VIN and ADC1–ADC3.
- **TMP102.** Returns a valid PCB temperature in °C and °F.
- **24LC64 EEPROM.** Reads eight bytes without modifying stored data.
- **DS3231SN.** The seconds advance. The report flags an oscillator stop so the stored time can be checked.
- **W5500 Ethernet.** Gets a DHCP lease and receives both replies from the gateway.
- **OneWire DS18B20.** Validates the probe ROM and scratchpad CRCs and reports a temperature.
- **Onboard microSD.** Writes, reopens, verifies and removes a unique 512-byte test file.
- **VG-GR35 rev 103 microSD.** Runs the same read/write check through the display-panel slot when enabled.

`SKIP` results are excluded from the overall verdict. Meter readings can be zero on a USB-only bench. Use known AC and CT inputs to verify measurement accuracy. The bring-up calibration mode leaves automatic checksum enforcement disabled.

## Fixture setup

- **OneWire:** Set **OPTO GND OFF** (JP35 open), **JP3 1+2** (3V3 to OUT2 for VDD), and **JP2 1+2** (GP39/OPTO_PWM to OUT1 for DQ). Fit a **1 kΩ to 2.2 kΩ pull-up between 3V3 and GP39 data**. Connect the probe ground separately to board GND. On rev 104, check the R37 pull-down and verify GP39 idles high. Disconnect the probe and set TestOneWire to false before exercising opto/PWM.
- **microSD:** Use FAT-formatted cards. The onboard slot uses GPIO21. Connect IPEM J5 to panel J3 for the optional VG-GR35 slot on GPIO3. Set `TestMicroSd = false` to skip the onboard slot. The panel has no wired card-detect signal, so its slot is skipped by default without a mount attempt. Set `RequirePanelMicroSd = true` with the panel and a fixture card fitted. A mount failure then reports FAIL.
- **Manual checks:** Confirm the OLED verdict and live voltage/current readings, LED heartbeat, USER and RESET buttons, and RS-485 reception. Use fixtures for PoE and other power inputs, RTC battery retention, USB, Wi-Fi/BLE, and expansion connectors. These checks are outside the automated verdict.

See the [IPEM S3-AI project](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor) and [board jumper configurations](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Jumper-Configurations).

Dave Williams, DitroniX, 2019–2026. The meter implementation draws on Tisham Dhar’s ATM90E36 energy monitor work. This firmware is provided as is, without warranty.


## Hardware and device references

The [Board devices and functions reference](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Board-Devices-and-Functions) explains the onboard devices and maps the Bring-Up Test to its libraries and framework drivers. See [schematic diagrams](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Schematic-Diagrams), the [I2C bus](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/I2C), and the [GPIO pin matrix](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/GPIO-Pin-Matrix) for detailed connections. The setup and project file tree above remain available in this README when the project ZIP is used offline.

## Reference documents

- [Board devices and functions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/Board-Devices-and-Functions)
- [CT clamps](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E36A firmware example values](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values)
- [ATM90E36A register reference](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/wiki/ATM90E36A-Registers)

## Board testing guide

See [Board under test](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Under-Test) for the bench setup photograph and an overview of automated and manual functional checks.
