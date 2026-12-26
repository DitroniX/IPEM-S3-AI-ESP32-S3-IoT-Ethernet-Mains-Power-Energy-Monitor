# IPEM S3-AI DMA development examples

**Firmware suite 0.1.0-wip.1.** [Firmware example revision history](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/_files/VERSION.md/). Send `version` to read the board identifier.

[Transformer analysis and plots](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) · [Dedicated transformer utility in Tools](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/Transformer-Analysis/) · [Saved test data and settings](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/AC-Mains-Transformer-Analysis/)


[Transformer comparison and automatic voltage calibration](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison) — live OWON or fixed reference, shared three-channel calibration, voltage-only snapshots and recorded PGA/register settings.

**New to the tools?** Follow [Computer Setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup) for Windows installation, Mac differences, the ZIP download and your first SPI check. It distinguishes computer terminal commands from board commands.

## Complete firmware tree

The tree includes the firmware examples, shared code, PC tools, documentation and published test evidence.

<!-- ditronix-project-tree -->
```text
WIP/
├── common/
│   ├── atm_core.h
│   └── version.h
├── docs/
│   ├── CODE_TOUR.md
│   ├── COMPUTER_SETUP.md
│   ├── ENCODING_AND_GRAPHICS_RULES.md
│   ├── GETTING_STARTED_DMA.md
│   ├── JP9_MODE_CONTROL.md
│   └── PROTOCOL.md
├── ESPHome/
│   ├── esphome_wip.h
│   ├── ha-dashboard.yaml
│   ├── ipem-dma-passive.yaml
│   ├── ipem-dma-switchable.yaml
│   ├── ipem-register.yaml
│   └── README.md
├── examples/
│   ├── MEASURED_adc_only_usb_analysis.json
│   ├── MEASURED_adc_only_usb_metadata.json
│   ├── MEASURED_adc_only_usb_summary.json
│   ├── MEASURED_adc_only_usb_waveform.png
│   ├── MEASURED_adc_only_usb_waveforms.csv
│   ├── MEASURED_analysis.json
│   ├── MEASURED_dma_rates.png
│   ├── MEASURED_loaded_ct1_analysis.json
│   ├── MEASURED_loaded_ct1_metadata.json
│   ├── MEASURED_loaded_ct1_summary.json
│   ├── MEASURED_loaded_ct1_waveform.png
│   ├── MEASURED_loaded_ct1_waveforms.csv
│   ├── MEASURED_rectifier_feed_comparison.png
│   ├── MEASURED_serial_waveform.png
│   ├── MEASURED_spi_rates.png
│   ├── MEASURED_voltage_harmonics.csv
│   ├── MEASURED_voltage_harmonics.png
│   ├── MEASURED_waveform_summary.json
│   ├── MEASURED_waveforms.csv
│   ├── SYNTHETIC_nilm_comparison.csv
│   └── theoretical_speed.png
├── PC/
│   ├── analyze_waveform.py
│   ├── graphs.py
│   ├── nilm.py
│   ├── README.md
│   ├── receive.py
│   ├── requirements.txt
│   ├── serial_capture.py
│   ├── serial_waveform.py
│   ├── test_protocol.py
│   └── waveform.py
├── PlatformIO/
│   ├── src/
│   │   └── main.cpp
│   └── platformio.ini
├── validation/
│   ├── BUILD_VALIDATION.md
│   ├── check_text_encoding.py
│   ├── LAB_VALIDATION_2026-12-25.md
│   └── test_text_encoding.py
└── README.md
```
<!-- /ditronix-project-tree -->


Learn the hardware setup in [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode), then follow [DMA Examples and Testing](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples). The **S3 repository is the home for all DMA firmware**; [Home Assistant / ESPHome](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI) links here rather than duplicating it.

**WIP, bench-tested with voltage sensing connected and the CT load off.** The Arduino-framework switchable example has measured SPI/DMA results. Fixed-jumper policies compile but were not flashed in this session. ESPHome hardware tests, Ethernet throughput, current-load calibration and independent continuity checks remain pending.

## Hardware first

> **Power off. Set jumpers. Reconnect last.**
>
> With **all supplies disconnected**, set **PM0 / JP14 and PM1 / JP17 High, bottom pairs 1-2 on both: Normal mode**, and **remove JP9 completely**, leaving its three pins open.
>
> **Only after both checks are complete, reconnect the isolated low-voltage sensing fixture and USB.** Keep the CT load off for the initial tests. Never drive GPIO42 against a fitted JP9 shunt.

PM0/PM1 pin 1 is at the bottom. The PCB line bars mark the default positions; JP9 has a different pin orientation and must be removed for GPIO-controlled switching.

Read [Understanding and adapting the DMA examples](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/docs/_files/CODE_TOUR.md/) for the code map, comments and main customisation points.

## Files

| Folder | Purpose |
|---|---|
| `PlatformIO` | Arduino-framework example; upload `dma_switchable` first |
| `common` | Shared ATM SPI/DMA driver |
| `ESPHome` | Development YAML variants and dashboard; physical validation pending |
| `PC` | Serial capture, CSV/plots, waveform analysis and UDP receiver |
| `docs` | Setup, protocol, test procedure and further research notes |
| `examples` | Clearly named measured data/plots and separately labelled synthetic/theoretical examples |
| `validation` | Local build and physical validation summary |

## Build and first commands

From `PlatformIO` (replace COM11 with your board's port):

```powershell
pio device list
pio run -e dma_switchable
pio run -e dma_switchable -t upload --upload-port COM11
pio device monitor --port COM11 -b 115200
```

Pinned toolchain: espressif32 6.9.0, Arduino ESP32 2.0.17, Ethernet 2.0.2. The generic board uses an 8 MB layout; the tested board's fitted flash was detected as 16 MB. No PSRAM is needed. Close the monitor before opening another client or uploading.

```text
rw
regs
speed
arm_removed
cap pair 4 3 0
rw
regs
cap single 4 10 0
cap24 three 4 3 0
cap all 4 3 0
sweep pair 1 0
```

Wait for each command. Require an explicit R/W/restore PASS. `ready=1` alone does not prove ATM communication. Raw sample values and register gains need calibration. The optional `init <voltage gain> <current gain> <50|60>` applies development measurement settings; it is not a production configuration.

## Capture and plot over serial

From `PC`, after the hardware checks:

```powershell
python -m pip install pyserial numpy matplotlib
python serial_capture.py --port COM11 --out serial.log --command rw --command arm_removed --command "wave pair 4 1" --command rw
python serial_waveform.py serial.log --out capture_serial --plot
python analyze_waveform.py capture_serial/waveforms.csv --out analysis --plot
```

`wave` stores the first 1,600 raw frames in a bounded buffer and prints them after capture stops. `serial_capture.py` preserves command responses and stops on an error; the listed `arm_removed` command explicitly arms GPIO42, so JP9 must be absent. `serial_waveform.py` rejects incomplete or missing rows. The analysis example estimates AC RMS, voltage frequency and windowed voltage harmonics. Optional calibrated P/S/PF/energy estimates require both user-supplied scale factors and appropriate phase/polarity calibration. The supplied unloaded record establishes no calibrated current or power result.

## What physical testing changed

- **Receive input:** valid `PIN_DIR_SEL=0` data was observed on ATM SDO/GPIO5. It feeds the ESP SPI-slave MOSI input; ESP MISO output is disabled. Receiving on GPIO6 produced constant samples and padding errors.
- **Receiver timing:** pair dividers 4-13 passed. Divider 14 and six-channel 32-bit capture at divider 4 produced many short frames. This example reserves at least 15 microseconds for receiver rearming; unsupported combinations are rejected or skipped. This software budget is not an ATM datasheet limit. Use `cap24 three 4 3 0` for the tested six-channel format.
- **Sweep handling:** skip unsupported combinations and stop if an attempted capture fails.
- **Evidence:** raw-frame previews, a complete serial waveform export, measured plots and [lab validation](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/validation/_files/LAB_VALIDATION_2026-12-25.md/).

32-bit aligned frames use ESP receive GDMA. Three-phase 18-byte and seven-channel 21-byte frames use the SPI FIFO while receiving the ATM DMA stream. Near-8 kHz rate and zero framing errors do not independently prove lossless capture. Probe CS/SCLK and verify continuity for that claim.

## Ethernet and ESPHome follow-on examples

Start `python receive.py --out capture_lab --seconds 120` on the PC, use `net <PC IPv4>` on the board and select a capture ending in `1`. The destination is UDP 5000. `eth 10` sends synthetic network-test data. See [protocol notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/docs/_files/PROTOCOL.md/). Network throughput has not yet been physically tested in this session.

The three ESPHome YAML policies share the driver. Earlier handover builds compiled; the corrected shared core has **not** yet been recompiled and physically tested under ESPHome. Configure credentials and API/OTA authentication for your installation. Flash one firmware at a time. The dashboard is for diagnostics, not recording 8 kHz raw samples.

Only change fixed-jumper policies with all power disconnected. A stall leaves GPIO42 Low in switchable mode and blocks unsafe driver reuse; stop, preserve the log and reboot before retrying a stalled capture. Ask for a controlled CT load only after the unloaded tests pass.
