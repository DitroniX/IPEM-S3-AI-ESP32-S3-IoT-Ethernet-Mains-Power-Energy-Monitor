# IPEM S3-AI firmware and examples

<!-- ditronix-code-introduction -->
Use this folder to explore the code and firmware for **IPEM S3-AI**. Choose Arduino, DMA, PlatformIO, TinyML, Tools or the linked Home Assistant / ESPHome examples. Read the chosen example's README and check its dependencies and configuration before building or uploading.
<!-- /ditronix-code-introduction -->

<!-- ditronix-guide-links -->
## Find a guide

[Getting started](https://docs.ditronix.net/projects/ipem-s3-ai/ABC-of-Set-Up-and-Configuration) · [Jumper settings](https://docs.ditronix.net/projects/ipem-s3-ai/Jumper-Configurations) · [FAQ](https://docs.ditronix.net/projects/ipem-s3-ai/FAQ) · [Board devices](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Devices-and-Functions) · [Registers](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Registers) · [Board updates](https://docs.ditronix.net/projects/ipem-s3-ai/Updates) · [Discussions](https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/discussions)
<!-- /ditronix-guide-links -->

## Choose your code

[Arduino](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/) · [DMA](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/) · [PlatformIO](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/) · [TinyML](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/) · [Tools](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/) · [Home Assistant / ESPHome](https://docs.ditronix.net/code/Home-Assistant-Dev/YAML%20Examples/IPEM%20S3-AI/)

Home Assistant / ESPHome examples live in the Home Assistant repository. They are linked here so there is one maintained source for each application. [Choose SPI or DMA](https://docs.ditronix.net/projects/home-assistant/IPEM-S3-AI) for an overview, or start with the [SPI Monitor setup guide](https://docs.ditronix.net/projects/home-assistant/IPEM-S3-AI-SPI-Monitor) for ordinary metering and the dashboard. SPI register monitoring and DMA waveform capture are separate applications.

## Board under test

The ESP32-S3 runs the application and interface checks while the ATM90E36A provides dedicated energy-metering measurements. The Bring-Up Test combines these functions into a repeatable report, helping check an assembled board and providing practical examples for your own firmware.

<p class="board-photos"><a href="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Under%20Test.png" target="_blank" rel="noopener noreferrer"><img src="https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Images/IPEM%20S3-AI%20SDK%20Under%20Test.png" alt="IPEM S3-AI on the test bench with an external OLED showing the bring-up result and live measurements" width="320"></a></p>

[Board under test guide](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Under-Test) · [Bring-Up Test firmware and instructions](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/)

## Communication examples

- [MQTT E36 Metering](Arduino/MQTT_E36_Metering/): ordinary-SPI voltage and four CT currents with single-, split- and three-phase profiles.
- [MQTT Basics](Arduino/MQTT_Basics/): send board diagnostics to a broker, Home Assistant or Domoticz over Wi-Fi or Ethernet. Start with the [MQTT overview](https://docs.ditronix.net/projects/ipem-s3-ai/MQTT).
- [BLE Basics - Ping-Pong](Arduino/BLE_Basics/): exchange short numbered requests and replies between two boards. Start with the [Bluetooth LE overview](https://docs.ditronix.net/projects/ipem-s3-ai/BLE).

- [BLE Data Transfer](Arduino/BLE_Data_Transfer/): larger binary streams with integrity and measured payload-rate checks.
- [BLE Scanner](Arduino/BLE_Scanner/): nearby advertisements, names and signal strength.

These are Arduino IDE sketches with optional pinned PlatformIO configurations in the same folder.

## TinyML code and tools

![TinyML Code and Tools workshop](TinyML/assets/TinyML-Code-and-Tools.png)

[![TensorFlow](TinyML/assets/TensorFlow-Official-Logo.svg)](https://www.tensorflow.org/lite/microcontrollers)

Explore [TinyML Code & Tools](TinyML/), beginning with [the standalone model](TinyML/Getting-Started/) and progressing to [real E36 measurements](TinyML/Power-Analysis/).


## Reference documents

- [Board devices and functions](https://docs.ditronix.net/projects/ipem-s3-ai/Board-Devices-and-Functions)
- [CT clamps](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E36A firmware example values](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-firmware-example-values)
- [ATM90E36A register reference](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Registers)

<!-- ditronix-code-index -->
## Example index

Read the chosen example’s README, configuration and source header before building or flashing. Match its board or hardware revision, dependencies, upload port and serial settings to your setup.

### Getting started

| Example or folder | What it provides |
| --- | --- |
| [Arduino](Arduino/) | Standalone Arduino sketches. Open a sketch from its own folder and follow its board and library settings. |
| [DMA](DMA/) | A self-contained development and testing area for raw waveform capture, including Arduino-framework and ESPHome examples, shared drivers, PC tools and test notes. Start with [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode). |
| [PlatformIO](PlatformIO/) | PlatformIO projects with a platformio.ini for target board, libraries, upload and serial settings. |
| [TinyML](TinyML/) | Beginner machine-learning examples with installation steps, pre-trained models, commented firmware and explained outputs. Start with [TinyML Getting Started](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics). |
| [Tools](Tools/) | Task-focused utilities, starting with transformer comparison and calibration. Each tool includes its firmware, PC helpers and instructions. |
| [Home Assistant / ESPHome](https://docs.ditronix.net/code/Home-Assistant-Dev/YAML%20Examples/IPEM%20S3-AI/) | Configurable ESPHome examples with Wi-Fi and Ethernet, optional peripherals and Home Assistant dashboards. Start with SPI Monitor to read the ATM90E36A's calculated registers. |
<!-- /ditronix-code-index -->

## microSD examples

Follow the [microSD connections and card guide](https://docs.ditronix.net/projects/ipem-s3-ai/MicroSD), prepare a card with [MicroSD Formatting](Arduino/MicroSD_Formatting/), or use the [SPI, DMA and microSD logging utility](Tools/SPI-DMA-microSD/) for verified metering/waveform files.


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
Code/
├── Arduino/
│   ├── ADS1115_ADC_Test/
│   │   └── ADS1115_ADC_Test.ino
│   ├── BLE_Basics/
│   │   ├── .gitignore
│   │   ├── BLE_Basics.ino
│   │   ├── ble_config.h
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── BLE_Data_Transfer/
│   │   ├── .gitignore
│   │   ├── BLE_Data_Transfer.ino
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   ├── transfer_config.h
│   │   └── VERSION.md
│   ├── BLE_Scanner/
│   │   ├── .gitignore
│   │   ├── BLE_Scanner.ino
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── scanner_config.h
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── DMX_Bus_Monitor/
│   │   ├── .gitignore
│   │   ├── dmx_app.h
│   │   ├── DMX_Bus_Monitor.ino
│   │   ├── dmx_config.h
│   │   ├── integrity.h
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── DMX_Controller_Receiver/
│   │   ├── .gitignore
│   │   ├── dmx_app.h
│   │   ├── dmx_config.h
│   │   ├── DMX_Controller_Receiver.ino
│   │   ├── integrity.h
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── DMX_Throughput/
│   │   ├── .gitignore
│   │   ├── dmx_app.h
│   │   ├── dmx_config.h
│   │   ├── DMX_Throughput.ino
│   │   ├── integrity.h
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── DS3231SN_Test/
│   │   └── DS3231SN_Test.ino
│   ├── EEPROM_ReadOnly_Test/
│   │   └── EEPROM_ReadOnly_Test.ino
│   ├── EEPROM_WriteRead_Test/
│   │   └── EEPROM_WriteRead_Test.ino
│   ├── Ethernet_Basic_LAN_DHCP_Ping/
│   │   └── Ethernet_Basic_LAN_DHCP_Ping.ino
│   ├── Ethernet_Basic_LAN_Test/
│   │   └── Ethernet_Basic_LAN_Test.ino
│   ├── Ethernet_Basic_Test/
│   │   └── Ethernet_Basic_Test.ino
│   ├── GetMAC_Serial_Test/
│   │   └── GetMAC_Serial_Test.ino
│   ├── I2C_Port_Scanner_Test/
│   │   └── I2C_Port_Scanner_Test.ino
│   ├── MicroSD_External_Test/
│   │   └── MicroSD_External_Test.ino
│   ├── MicroSD_Formatting/
│   │   ├── .gitignore
│   │   ├── BUILD_VALIDATION.json
│   │   ├── LICENSE
│   │   ├── MicroSD_Formatting.ino
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── MicroSD_OnBoard_Test/
│   │   └── MicroSD_OnBoard_Test.ino
│   ├── MQTT_Basics/
│   │   ├── .gitignore
│   │   ├── LICENSE
│   │   ├── MQTT_Basics.ino
│   │   ├── mqtt_config.h
│   │   ├── mqtt_messages.h
│   │   ├── mqtt_secrets.example.h
│   │   ├── mqtt_transport.h
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── MQTT_E36_Metering/
│   │   ├── .gitignore
│   │   ├── LICENSE
│   │   ├── meter_config.h
│   │   ├── meter_math.h
│   │   ├── meter_reader.h
│   │   ├── MQTT_BASICS_LICENSE
│   │   ├── mqtt_config.h
│   │   ├── MQTT_E36_Metering.ino
│   │   ├── mqtt_messages.h
│   │   ├── mqtt_secrets.example.h
│   │   ├── mqtt_transport.h
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   ├── spi_bus.h
│   │   └── VERSION.md
│   ├── OLED_Test/
│   │   └── OLED_Test.ino
│   ├── OneWire_Temperature_Test/
│   │   └── OneWire_Temperature_Test.ino
│   ├── OPTO_PWM_Test/
│   │   └── OPTO_PWM_Test.ino
│   ├── Panel_Test/
│   │   └── Panel_Test.ino
│   ├── RGB_LED_Test/
│   │   └── RGB_LED_Test.ino
│   ├── RS-485_EN_Toggle_Test/
│   │   └── RS-485_EN_Toggle_Test.ino
│   ├── RS485_Bus_Scanner/
│   │   ├── .gitignore
│   │   ├── integrity.h
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── rs485_app.h
│   │   ├── RS485_Bus_Scanner.ino
│   │   ├── rs485_config.h
│   │   ├── SOURCE_MANIFEST.json
│   │   ├── VERSION.md
│   │   └── wire_format.h
│   ├── RS485_Ping_Pong/
│   │   ├── .gitignore
│   │   ├── integrity.h
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── rs485_app.h
│   │   ├── rs485_config.h
│   │   ├── RS485_Ping_Pong.ino
│   │   ├── SOURCE_MANIFEST.json
│   │   ├── VERSION.md
│   │   └── wire_format.h
│   ├── RS485_Throughput/
│   │   ├── .gitignore
│   │   ├── integrity.h
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── rs485_app.h
│   │   ├── rs485_config.h
│   │   ├── RS485_Throughput.ino
│   │   ├── SOURCE_MANIFEST.json
│   │   ├── VERSION.md
│   │   └── wire_format.h
│   ├── RS_485_Comms_Bi-Directional/
│   │   └── RS_485_Comms_Bi-Directional.ino
│   ├── RS_485_Comms_RX_Test/
│   │   └── RS_485_Comms_RX_Test.ino
│   ├── RS_485_Comms_TX_Test/
│   │   └── RS_485_Comms_TX_Test.ino
│   ├── SPI_Port/
│   │   └── SPI_Port.ino
│   ├── TMP102_Test/
│   │   └── TMP102_Test.ino
│   ├── IPEM-S3AI-BLE-Basics.zip
│   ├── IPEM-S3AI-BLE-Data-Transfer.zip
│   ├── IPEM-S3AI-BLE-Scanner.zip
│   ├── IPEM-S3AI-DMX-Bus-Monitor.zip
│   ├── IPEM-S3AI-DMX-Controller-Receiver.zip
│   ├── IPEM-S3AI-DMX-Throughput.zip
│   ├── IPEM-S3AI-MicroSD-Formatting.zip
│   ├── IPEM-S3AI-MQTT-Basics.zip
│   ├── IPEM-S3AI-MQTT-E36-Metering.zip
│   ├── IPEM-S3AI-RS485-Bus-Scanner.zip
│   ├── IPEM-S3AI-RS485-Ping-Pong.zip
│   ├── IPEM-S3AI-RS485-Throughput.zip
│   └── README.md
├── DMA/
│   ├── WIP/
│   │   ├── common/
│   │   │   ├── atm_core.h
│   │   │   └── version.h
│   │   ├── docs/
│   │   │   ├── CODE_TOUR.md
│   │   │   ├── COMPUTER_SETUP.md
│   │   │   ├── ENCODING_AND_GRAPHICS_RULES.md
│   │   │   ├── GETTING_STARTED_DMA.md
│   │   │   ├── JP9_MODE_CONTROL.md
│   │   │   └── PROTOCOL.md
│   │   ├── ESPHome/
│   │   │   ├── .gitignore
│   │   │   ├── esphome_wip.h
│   │   │   ├── ha-dashboard.yaml
│   │   │   ├── ipem-dma-passive.yaml
│   │   │   ├── ipem-dma-switchable.yaml
│   │   │   ├── ipem-register.yaml
│   │   │   └── README.md
│   │   ├── examples/
│   │   │   ├── MEASURED_adc_only_usb_analysis.json
│   │   │   ├── MEASURED_adc_only_usb_metadata.json
│   │   │   ├── MEASURED_adc_only_usb_summary.json
│   │   │   ├── MEASURED_adc_only_usb_waveform.png
│   │   │   ├── MEASURED_adc_only_usb_waveforms.csv
│   │   │   ├── MEASURED_analysis.json
│   │   │   ├── MEASURED_dma_rates.png
│   │   │   ├── MEASURED_loaded_ct1_analysis.json
│   │   │   ├── MEASURED_loaded_ct1_metadata.json
│   │   │   ├── MEASURED_loaded_ct1_summary.json
│   │   │   ├── MEASURED_loaded_ct1_waveform.png
│   │   │   ├── MEASURED_loaded_ct1_waveforms.csv
│   │   │   ├── MEASURED_rectifier_feed_comparison.png
│   │   │   ├── MEASURED_serial_waveform.png
│   │   │   ├── MEASURED_spi_rates.png
│   │   │   ├── MEASURED_voltage_harmonics.csv
│   │   │   ├── MEASURED_voltage_harmonics.png
│   │   │   ├── MEASURED_waveform_summary.json
│   │   │   ├── MEASURED_waveforms.csv
│   │   │   ├── SYNTHETIC_nilm_comparison.csv
│   │   │   └── theoretical_speed.png
│   │   ├── PC/
│   │   │   ├── analyze_waveform.py
│   │   │   ├── graphs.py
│   │   │   ├── nilm.py
│   │   │   ├── README.md
│   │   │   ├── receive.py
│   │   │   ├── requirements.txt
│   │   │   ├── serial_capture.py
│   │   │   ├── serial_waveform.py
│   │   │   ├── test_protocol.py
│   │   │   └── waveform.py
│   │   ├── PlatformIO/
│   │   │   ├── src/
│   │   │   │   └── main.cpp
│   │   │   └── platformio.ini
│   │   ├── .gitignore
│   │   └── README.md
│   ├── LICENSE
│   ├── README.md
│   └── VERSION.md
├── PlatformIO/
│   ├── BLE_Basics/
│   │   └── README.md
│   ├── BLE_Data_Transfer/
│   │   └── README.md
│   ├── BLE_Scanner/
│   │   └── README.md
│   ├── DMX_Bus_Monitor/
│   │   └── README.md
│   ├── DMX_Controller_Receiver/
│   │   └── README.md
│   ├── DMX_Throughput/
│   │   └── README.md
│   ├── IPEM S3-AI ESP32-S3 Basic/
│   │   ├── src/
│   │   │   └── main.cpp
│   │   ├── .gitignore
│   │   ├── platformio.ini
│   │   └── README.md
│   ├── IPEM S3-AI ESP32-S3 Bring Up Test/
│   │   ├── include/
│   │   │   ├── ATM90E36A.h
│   │   │   ├── BoardConfig.h
│   │   │   ├── EthernetTest.h
│   │   │   ├── FixtureTests.h
│   │   │   ├── Hardware.h
│   │   │   ├── SensorTests.h
│   │   │   └── TestOutput.h
│   │   ├── src/
│   │   │   ├── ATM90E36A.cpp
│   │   │   ├── EthernetTest.cpp
│   │   │   ├── FixtureTests.cpp
│   │   │   ├── main.cpp
│   │   │   └── SensorTests.cpp
│   │   ├── tools/
│   │   │   └── flash_existing.ps1
│   │   ├── .gitignore
│   │   ├── Output.md
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   └── REVISIONS.md
│   ├── IPEM S3-AI ESP32-S3 Test/
│   │   └── README.md
│   ├── MicroSD_Formatting/
│   │   ├── .gitignore
│   │   ├── BUILD_VALIDATION.json
│   │   ├── LICENSE
│   │   ├── MicroSD_Formatting.ino
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   └── VERSION.md
│   ├── MQTT_Basics/
│   │   └── README.md
│   ├── MQTT_E36_Metering/
│   │   └── README.md
│   ├── RS485_Bus_Scanner/
│   │   └── README.md
│   ├── RS485_Ping_Pong/
│   │   └── README.md
│   ├── RS485_Throughput/
│   │   └── README.md
│   └── README.md
├── TinyML/
│   ├── assets/
│   │   ├── BRAND_SOURCES.json
│   │   ├── ILLUSTRATIONS.json
│   │   ├── README.md
│   │   ├── TensorFlow-Official-Logo.svg
│   │   ├── TinyML-Code-and-Tools-Prompt.md
│   │   └── TinyML-Code-and-Tools.png
│   ├── Getting-Started/
│   │   ├── docs/
│   │   │   ├── CODE_GUIDE.md
│   │   │   ├── MODEL_AND_LICENCES.md
│   │   │   ├── OUTPUT.md
│   │   │   └── VALIDATION.md
│   │   ├── examples/
│   │   │   ├── board-output.txt
│   │   │   ├── board-sine-comparison.png
│   │   │   ├── board-sweep.csv
│   │   │   ├── BOARD_VALIDATION.json
│   │   │   ├── host-output.txt
│   │   │   ├── host-sweep.csv
│   │   │   ├── HOST_VALIDATION.json
│   │   │   ├── ILLUSTRATION_PROVENANCE.json
│   │   │   ├── IPEM-S3AI-TinyML-OLED-Demonstration.jpg
│   │   │   ├── README.md
│   │   │   ├── sine-model-comparison.png
│   │   │   ├── TinyML-Illustration-Prompt.md
│   │   │   └── TinyML-Training-and-Inference.png
│   │   ├── LICENSES/
│   │   │   ├── Apache-2.0.txt
│   │   │   └── GyverOLED-MIT.txt
│   │   ├── scripts/
│   │   │   ├── build_host.py
│   │   │   ├── create_archive.py
│   │   │   ├── plot_output.py
│   │   │   ├── requirements-plot.txt
│   │   │   └── verify_output.py
│   │   ├── tests/
│   │   │   ├── host/
│   │   │   │   ├── Arduino.h
│   │   │   │   ├── main.cpp
│   │   │   │   └── Wire.h
│   │   │   └── README.md
│   │   ├── TinyML_Sine/
│   │   │   ├── model.h
│   │   │   ├── README.md
│   │   │   └── TinyML_Sine.ino
│   │   ├── .gitignore
│   │   ├── BUILD_VALIDATION.json
│   │   ├── LICENSE
│   │   ├── MODEL_PROVENANCE.json
│   │   ├── PACKAGE_MANIFEST.json
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   └── VERSION.md
│   ├── Power-Analysis/
│   │   ├── docs/
│   │   │   ├── MODEL.md
│   │   │   ├── OUTPUT.md
│   │   │   ├── SCALING.md
│   │   │   └── VALIDATION.md
│   │   ├── examples/
│   │   │   ├── bench-model/
│   │   │   │   ├── model.tflite
│   │   │   │   ├── model_data.h
│   │   │   │   ├── model_report.json
│   │   │   │   └── README.md
│   │   │   ├── ILLUSTRATIONS.json
│   │   │   ├── README.md
│   │   │   ├── TinyML-E36-Integration-Prompt.md
│   │   │   ├── TinyML-E36-Integration.png
│   │   │   ├── TinyML-Power-Analysis-Flow.png
│   │   │   ├── TinyML-Power-Analysis-Illustration-Prompt.md
│   │   │   ├── TinyML-Test-Summary-Prompt.md
│   │   │   └── TinyML-Test-Summary.png
│   │   ├── include/
│   │   │   ├── board_config.h
│   │   │   ├── dashboard_html.h
│   │   │   ├── meter_spi.h
│   │   │   ├── model.tflite
│   │   │   ├── model_data.h
│   │   │   ├── model_report.json
│   │   │   ├── model_runner.h
│   │   │   └── power_math.h
│   │   ├── scripts/
│   │   │   ├── capture.py
│   │   │   ├── create_archive.py
│   │   │   ├── embed_dashboard.py
│   │   │   ├── requirements-model.txt
│   │   │   └── train_model.py
│   │   ├── src/
│   │   │   └── main.cpp
│   │   ├── tests/
│   │   │   ├── README.md
│   │   │   ├── replay_model.cpp
│   │   │   ├── test_dashboard.mjs
│   │   │   ├── test_math.cpp
│   │   │   └── test_model.cpp
│   │   ├── web/
│   │   │   └── dashboard.html
│   │   ├── .gitignore
│   │   ├── BUILD_VALIDATION.json
│   │   ├── LICENSE
│   │   ├── PACKAGE_MANIFEST.json
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   └── VERSION.md
│   ├── IPEM-S3AI-TinyML-Getting-Started.zip
│   ├── IPEM-S3AI-TinyML-Power-Analysis.zip
│   └── README.md
├── Tools/
│   ├── SPI-DMA-microSD/
│   │   ├── include/
│   │   │   ├── atm_core.h
│   │   │   ├── logger_version.h
│   │   │   └── version.h
│   │   ├── PC/
│   │   │   ├── capture_logger.py
│   │   │   └── requirements.txt
│   │   ├── src/
│   │   │   └── main.cpp
│   │   ├── .gitignore
│   │   ├── DRIVER_PROVENANCE.md
│   │   ├── LICENSE
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_MANIFEST.json
│   │   ├── VALIDATION.md
│   │   └── VERSION.md
│   ├── Transformer-Analysis/
│   │   ├── docs/
│   │   │   ├── BOARD_COMPATIBILITY.md
│   │   │   ├── CALIBRATION.md
│   │   │   ├── CODE_GUIDE.md
│   │   │   ├── SERIAL_COMMANDS.md
│   │   │   └── VALIDATION.md
│   │   ├── include/
│   │   │   ├── atm_core.h
│   │   │   ├── transformer_analysis.h
│   │   │   ├── transformer_oled.h
│   │   │   └── version.h
│   │   ├── lib/
│   │   │   └── GyverOLED/
│   │   │       ├── src/
│   │   │       │   ├── charMap.h
│   │   │       │   ├── GyverOLED.h
│   │   │       │   ├── icons_7x7.h
│   │   │       │   └── icons_8x8.h
│   │   │       ├── library.properties
│   │   │       └── LICENSE
│   │   ├── PC/
│   │   │   ├── _version.py
│   │   │   ├── analyze_waveform.py
│   │   │   ├── capture_diagnostic.py
│   │   │   ├── plot_residual.py
│   │   │   ├── plot_transformers.py
│   │   │   ├── plot_voltage_channels.py
│   │   │   ├── requirements.txt
│   │   │   ├── restore_settings.py
│   │   │   ├── serial_waveform.py
│   │   │   ├── transformer_compare.py
│   │   │   ├── transformer_record.py
│   │   │   └── transformer_reference.py
│   │   ├── scripts/
│   │   │   ├── create_source_archive.py
│   │   │   └── update_firmware_tree.py
│   │   ├── src/
│   │   │   └── transformer_compare.cpp
│   │   ├── tests/
│   │   │   ├── stubs/
│   │   │   │   ├── Arduino.h
│   │   │   │   └── atm_core.h
│   │   │   ├── test_restore_settings.py
│   │   │   ├── test_transformer.cpp
│   │   │   └── test_transformer_reference.py
│   │   ├── .gitignore
│   │   ├── LICENSE
│   │   ├── PACKAGE_MANIFEST.json
│   │   ├── platformio.ini
│   │   ├── README.md
│   │   ├── SOURCE_PROVENANCE.json
│   │   └── VERSION.md
│   ├── IPEM-S3AI-SPI-DMA-microSD.zip
│   ├── IPEM-S3AI-Transformer-Analysis.zip
│   └── README.md
├── README.md
└── REVISIONS.md
```
<!-- /ditronix-project-tree -->

The Home Assistant / ESPHome branch links to the maintained examples in the Home Assistant repository; it is not a duplicate folder in this repository.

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

*TensorFlow, the TensorFlow logo and any related marks are trademarks of Google Inc.*

DitroniX.net
