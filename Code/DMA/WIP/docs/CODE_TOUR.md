# How the DMA code works

**New to the tools?** Follow [Computer Setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup) for Windows installation, Mac differences, the ZIP download and your first SPI check. It distinguishes computer terminal commands from board commands.

Start with [DMA Basics and the hardware graphics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode), then follow [Examples and Testing](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples). The examples are development code, with comments explaining the configuration, data path and limits.

This guide is a walkthrough of the example code: how capture works, which files to read and where to make changes. `CODE_TOUR.md` is its source filename, not a program to run.

## Start with SPI, capture DMA, then check SPI again

For the switchable example, enter these lines separately in the serial monitor:

```text
rw
arm_removed
wave pair 4 1
rw
regs
```

`rw` proves register communication before capture. `arm_removed` is your acknowledgement that JP9 has been physically removed. `wave pair 4 1` captures I1/V1 at divider 4 for one second, saving the first 1,600 accepted frames for a serial preview. The final `rw` checks that ordinary SPI access works after DMA.

The shared driver configures the ATM through SPI, releases the ESP master, queues receive buffers, selects ATM DMA output, receives and drains frames, then returns to SPI and restores the previous DMA control register. Only one master may drive that interface at a time.

## Find the code you want to change

| Area | What it does | Useful starting points |
|---|---|---|
| [PlatformIO settings](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/PlatformIO/_files/platformio.ini/) | Selects the framework, libraries and hardware policy. | Choose the environment that matches JP9. Keep the shared `common/` folder beside the project. |
| [Arduino application](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/PlatformIO/src/_files/main.cpp/) | Serial commands, bounded waveform preview and optional UDP batching. | Read `capture()`, `saveWave()`, `onFrame()` and the command dispatcher. |
| [Shared meter driver](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/common/_files/atm_core.h/) | Pins, profiles, register access, receive queues and bus handover. | Read the configuration comments, `Stats` and `Meter::capture()` before adapting the receive path. |
| [ESPHome examples](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/ESPHome/) | YAML actions and diagnostic entities use the same driver. | Set node/network/authentication options; match the YAML to the JP9 table. ESPHome compile/hardware validation remains pending. |
| [PC tools](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/PC/) | Capture, decode, plot and analyse saved data. | Start with `serial_capture.py`, `serial_waveform.py` and `analyze_waveform.py`. UDP reception and optional NILM research have separate scripts. |

## Make one change at a time

- Begin with command options: profile, capture duration, output folder and plot title. Profiles select inputs; they do not change wiring or energise a load.
- Keep channel-mask order consistent between firmware and PC decoding. Width means **bytes per input**; the requested DMA serial clock is separate from the nominal 8,000 frames/s cadence.
- Keep the capture callback short. Copy or queue samples, then perform printing, networking and analysis outside the receive path.
- A larger preview or queue consumes more RAM. Preserve internal aligned buffers and descriptor lifetime when changing the receive implementation.
- Preserve format, timeout and SPI-restoration checks. Re-test timing when changing frame width, channel count, clock or queue settings.
- Keep raw ADC counts distinct from calibrated V/A/W. A waveform or a register-to-count ratio does not establish gain, polarity or phase calibration.

## Check your changes

Build the matching PlatformIO policy, run the PC protocol/parser checks, then follow the bench procedure with known hardware settings. Host tests validate software formats; they do not validate a physical network or prove lossless ADC sampling. The [validation notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/validation/_files/BUILD_VALIDATION.md/) separate completed checks from pending work.


## Example results

- [DMA waveform comparisons](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Waveform-Comparisons) show the I1/V1 example outputs and downloadable captures.
- [AC Mains Transformer Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) shows the separate voltage-only investigation, with its utility and downloadable results.

DitroniX.net
