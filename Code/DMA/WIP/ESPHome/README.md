# DMA ESPHome development examples

**New to the tools?** Follow [Computer Setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup) for Windows installation, Mac differences, the ZIP download and your first SPI check. It distinguishes computer terminal commands from board commands.

These are development examples for exploring IPEM S3-AI DMA with ESPHome. Begin with [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode), then review the [measured Arduino-framework tests](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples).

The [Home Assistant overview](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI) explains how these examples fit into an integration.

## New experimental monitor example

The separate [ESPHome DMA Monitor source/ZIP](https://docs.ditronix.net/code/Home-Assistant-Dev/YAML%20Examples/IPEM%20S3-AI/DMA-Monitor/) and [working-area guide](https://docs.ditronix.net/projects/home-assistant/IPEM-S3-AI-DMA-Monitor) are now published as WIP. Its minimal serial-only comparison passes 20 captures; full-application valid-capture repeatability remains under investigation. These newer results do not retrospectively validate every legacy YAML below.

## 1. Prepare the board

1. **Disconnect all power before moving jumpers.** Follow the [hardware setup guide and board graphic](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode#getting-going-power-mode-first-then-jp9).
2. Set **PM0 and PM1 High / Normal**: fit the bottom pairs, pins 1-2 on both. PM pin 1 is at the bottom; the PCB line bars mark the defaults. See the [PM0/PM1 setup graphic](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode#getting-going-power-mode-first-then-jp9).
3. Set **JP9 for the chosen YAML**, using the table below and the [JP9 visual selection guide](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode#jp9-interface-mode-selection--visual-guide).

| Example | JP9 setup | Purpose |
|---|---|---|
| [Switchable DMA YAML](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/ESPHome/_files/ipem-dma-switchable.yaml/) | Remove the shunt completely; leave all three pins open. | Firmware-controlled switching between register access and waveform capture. |
| [Register-only YAML](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/ESPHome/_files/ipem-register.yaml/) | Fixed Low: pins 2-3. | Ordinary SPI register access. |
| [Passive DMA YAML](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/ESPHome/_files/ipem-dma-passive.yaml/) | Fixed High: pins 1-2. | Receive the ATM waveform stream in fixed DMA mode. |

Only reconnect the isolated sensing fixture and power after checking the selected setup. Keep the CT load off for the first bench tests. Never drive GPIO42 against a fitted JP9 shunt.

## 2. Prepare and check the firmware

- Keep the `ESPHome/` and `common/` folders together: the YAML files include the shared driver using `../common/`. The [complete DMA firmware tree](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/#complete-firmware-tree) shows the layout.
- Review the pin assignments and the [SPI/DMA mode-control notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/docs/_files/JP9_MODE_CONTROL.md/) for your board.
- Configure the network settings, required credentials, Home Assistant API authentication and OTA authentication for your installation.
- Validate the chosen YAML and compile it before uploading. Install one firmware at a time, matching its JP9 policy to the hardware setup.

## 3. Understand the current test status

**These legacy YAMLs retain their own pending validation status.** Newer ESPHome testing is recorded separately in the [DMA Monitor validation](https://docs.ditronix.net/code/Home-Assistant-Dev/YAML%20Examples/IPEM%20S3-AI/DMA-Monitor/_files/VALIDATION.md/). Do not apply one example's pass result to another configuration.

The Arduino-framework switchable example has unloaded hardware test results. Use the [tested capture procedure and expected output](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples) as the starting point, and read the [validation notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/validation/_files/BUILD_VALIDATION.md/) for the limits of those results.

DitroniX.net
