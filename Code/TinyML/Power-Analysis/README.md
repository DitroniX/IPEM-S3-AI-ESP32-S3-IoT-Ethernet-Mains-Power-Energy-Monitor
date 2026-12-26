# TinyML Power Analysis - IPEM S3-AI


**Version 0.1.0-dev.4. Bench-tested development example for one known resistive load.**

[Firmware example revision history](VERSION.md). The board prints its version at startup; send `version` to check it.

Read actual ATM90E36A voltage/current measurements, show them on an optional OLED and a local Ethernet page, then train a small model to recognise two recorded states of one test load.

[TinyML Basics](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Install the introductory example](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Getting-Started/) · [SPI and DMA hardware guide](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode)

[Power Analysis: The Restaurant at the End of the TinyML Universe](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current) · [E36 Integration: Life, the Universe and Everything TinyML](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-E36-Integration) · [Test Summary: So Long, and Thanks for All the TinyML Fish](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary)

![From meter readings to a local TinyML result](examples/TinyML-Power-Analysis-Flow.png)

[Download this example, firmware sources and tools](../IPEM-S3AI-TinyML-Power-Analysis.zip).

## Choose your next step

- [What the example does](#what-the-example-does)
- [Prepare the board](#prepare-the-board)
- [Install and upload](#install-and-upload)
- [Check readings and multipliers](#check-readings-and-multipliers)
- [Open the Ethernet page](#open-the-ethernet-page)
- [Record and train a model](#record-and-train-a-model)
- [Understand the output](docs/OUTPUT.md)
- [How the model works](docs/MODEL.md)
- [Trace the current scaling](docs/SCALING.md)
- [Validation and limitations](docs/VALIDATION.md)

## What the example does

- Polls all three E36 voltage RMS and current RMS channels twice per second using ordinary SPI register reads.
- Reads frequency from the E36. Displays selected-channel apparent power derived as voltage RMS multiplied by current RMS, in VA.
- Retains the E36's existing calibration registers and shows their actual values. It does not reset the E36 or write its gain registers.
- Shows the selected channel and model state on USB serial, the optional 128x32 OLED and a read-only Ethernet dashboard.
- Forms a non-overlapping feature window from eight consecutive register polls, approximately every four seconds.
- Uses a real TensorFlow Lite Micro model trained from labelled recordings of the selected load. The supplied template is **untrained** and cannot classify measurements.

**The E36 measures the electricity; the S3 model interprets a pattern of measurements.** TinyML is not required for ordinary RMS readings. This example does not identify arbitrary appliances, measure raw sine waves, perform DMA, calculate THD from waveforms or provide electrical protection.

For one steady resistor, a current threshold may perform as well as the model. We use this clear case to demonstrate the complete acquisition, training and inference path before attempting a harder task.

## Prepare the board

Disconnect all supplies before changing wiring or jumpers. Use the documented isolated voltage-sensing arrangement and suitable CT input; mains work needs appropriate competence, equipment and precautions.

1. Begin with **USB power only**, voltage sensing and CT load off.
2. Set **PM0 and PM1 High / Normal**, following the PCB's default bars and [setup graphic](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode).
3. Keep **JP9 removed or fixed Low for SPI**. Fixed High/DMA is incompatible with this example. GPIO42 stays an input; the firmware does not switch the bus into DMA.
4. Connect Ethernet to a DHCP-enabled local network.
5. If using the optional user display panel, connect it to the expansion port while power is disconnected.
6. Keep a copy of the firmware and calibration you intend to return to. Uploading replaces the S3 application. The example's own software multipliers persist in S3 NVS.

Board rev 1.2611.104 uses separate SPI controllers:

| Function | Pins |
| --- | --- |
| E36, SPI3 | CS4, SDO/MISO5, SDI/MOSI6, clock7 |
| W5500, SPI2 | CS10, MOSI11, clock12, MISO13, reset15 |
| Optional OLED | SDA8, SCL9; probe 0x3C then 0x3D |
| Indicators | GPIO2 active-low heartbeat; GPIO48 RGB, maximum channel 8/255 |

The display configuration is SSD1306 128x32. An I2C acknowledgement alone cannot identify controller type or display dimensions.

## Install and upload

Start with the [beginner installation instructions](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Getting-Started/). For this example:

1. Install VS Code and PlatformIO IDE on Windows or macOS.
2. Open this **Power-Analysis** folder, containing `platformio.ini`.
3. Build with **PlatformIO: Build**. The pinned E36 application, TFLM, OLED and Ethernet dependencies compile together.
4. Find your board's serial port in **PlatformIO Home > Devices**.
5. Upload using that port, then open its serial monitor at **115200 baud**.

Optional Windows PowerShell commands, from this project folder:

```powershell
pio run
pio device list
pio run -t upload --upload-port COM11
pio device monitor --port COM11 --baud 115200
```

COM11 is the development bench port, not a universal default. On a Mac, use its detected `/dev/cu...` port. Close the monitor with **Ctrl+C** before a PC recording tool opens the same port.

No Java, full TensorFlow training installation, cloud account or API key is needed. A compatible USB serial driver and data cable are required. Android can view the Ethernet page or use an appropriate USB serial terminal; this example's documented build/training route uses a computer.

## Check readings and multipliers

Send these commands in the **board serial monitor**, not PowerShell:

```text
version
info
regs
status
```

- `regs` lists actual E36 register addresses and values, selected phase and S3 multipliers.
- Voltage uses registers 0xD9-0xDB with lower words 0xE9-0xEB: 0.01 V per high-word count.
- Current uses 0xDD-0xDF with 0xED-0xEF: 0.001 A per high-word count.
- The firmware checks upper/lower/upper coherence. It applies the displayed software multiplier once, after decoding.
- Analogue PGA is encoded in `MMode1`, 0x34. Voltage digital gains are at 0x61/0x65/0x69; current gains at 0x62/0x66/0x6A. These quantities are separate from the S3 multipliers.

**This first development version requires an already configured E36.** A board power cycle may restore E36 defaults. Do not assume a previous calibration survives power loss. If measurements are absent or incorrectly scaled, stop and establish the board configuration with the existing [measurement/calibration utility](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/Transformer-Analysis/); then recheck the actual settings. No automatic gain or meter initialization is hidden in this firmware.

The [current-scaling worked example](docs/SCALING.md) shows how analogue PGA, digital current PGA, RMS gain and software scaling combine on the development bench.

Once voltage sensing is safely connected and ordinary readings verified, an actual DVM reference can set a **software voltage multiplier**:

```text
reference voltage 242.0
```

Replace 242.0 with your contemporaneous reference. It is an example, not an assumed nominal supply. The formula is `new multiplier = old multiplier × reference / displayed voltage`. This single-point adjustment does not validate current, power, phase or energy calibration and cannot repair ADC clipping.

Other configuration commands:

```text
scale voltage 1.0
scale current 1.0
phase 1
```

The multipliers above restore unity; they are not recommended calibration values for every transformer or CT. Use the actual CT ratio and independently checked board calibration. Multipliers are shared across the three displayed channels in this first version; per-channel calibration remains in the E36. Do not multiply again elsewhere after applying them here.

Changing a gain, phase or multiplier changes the settings identifier and invalidates the old model. Finish setup before recording training data.

### User voltage threshold

The OLED and web display use a user-adjustable **10 V** cutoff. It is applied to the final inferred mains RMS voltage, after the E36 gain and S3 multiplier. It is not an ADC-pin voltage or a raw register count.

In the board serial monitor:

```text
threshold voltage 10
status
```

- Values below the cutoff display as zero; `threshold voltage 0` disables it.
- The setting persists in S3 NVS. Edit `DEFAULT_DISPLAY_VOLTAGE_CUTOFF_V` in `include/board_config.h` to change the source default.
- `voltage_above_threshold` reports whether the selected raw voltage exceeds the user level, as a software monitoring flag.
- Raw current remains independent. RMS current is a non-negative magnitude; import/export direction requires signed active-power measurements and is not provided by this example.
- The downloaded/API snapshot retains raw `voltage` alongside `display_voltage`. The cutoff does not change model inputs, calibration or the model's settings identifier.
- Do not apply the gain to the cutoff again. Recheck calibration after changing a transformer, CT or gain configuration.

### Current display squelch

The current display squelch is enabled by default. It mutes each channel's displayed current when that channel's displayed voltage is zero.

```text
mute current on
mute current off
```

- The setting persists after restart. Change `DEFAULT_MUTE_CURRENT_AT_ZERO_VOLTAGE` for a different source default.
- The OLED marks a muted current with `m`. The web page labels it squelched and provides **Show raw current (this browser)** to bypass the display squelch locally.
- API/download snapshots retain raw `current`, plus `display_current` and the mute flags. The switch does not alter calibration, model inputs or the settings identifier.
- A muted display is a presentation choice, not proof that no current is flowing. Switch it off for independent current viewing without a voltage reference.

## Open the Ethernet page

- Startup prints `TP_IP http://` followed by the board's DHCP address.
- The OLED's bottom line shows the same address.
- Open that address in a browser on the same local network. Internet access is unnecessary for the measurements, model and dashboard.
- If DHCP fails, check the cable/network, then send `net start` in the serial monitor.
- `/api/data` returns the current measurement/model snapshot; `/api/settings` returns the configuration snapshot. HTTP routes cannot change configuration.
- The page stores a short RMS trend in that browser session and can download a snapshot plus settings. These trends are not sampled sine waves.

Keep this development web server on a trusted local network; it has no authentication/TLS. Its socket/request bounds and transmit budget limit browser interference with acquisition. DHCP operations can still delay polling; a gap clears the model window instead of pretending the samples were consecutive.

## Record and train a model

Do this only after verifying measurements and agreeing the load state. Keep the transformer, CT, channel selection, register gains and multipliers fixed throughout all recordings.

The PC tools need Python 3.11 or newer and the pinned packages. Install it from [Python downloads](https://www.python.org/downloads/) if needed. The initial firmware build uses PlatformIO's managed Python; the commands below use your computer's Python installation. Open a **PowerShell terminal** in this project folder:

```powershell
py -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r scripts\requirements-model.txt
```

On macOS, use `python3 -m venv .venv`, then `.venv/bin/python` and the detected serial port. No activation or PowerShell execution-policy change is required.

Collect four separate sessions, changing the physical load only between sessions. Voltage remains present for both **idle** and **running**. No-voltage input is a separate validity state, not the trained idle class.

```powershell
.\.venv\Scripts\python.exe scripts\capture.py --port COM11 --label idle --output captures\train-idle
.\.venv\Scripts\python.exe scripts\capture.py --port COM11 --label running --output captures\train-running
.\.venv\Scripts\python.exe scripts\capture.py --port COM11 --label idle --output captures\eval-idle
.\.venv\Scripts\python.exe scripts\capture.py --port COM11 --label running --output captures\eval-running
```

Each capture lasts 45 seconds by default, excludes the initial ten-second settling interval, saves non-overlapping windows and closes the port. It rejects lost voltage, stale data and changed settings. Add `--notes` to record the actual load and test conditions.

```powershell
.\.venv\Scripts\python.exe scripts\train_model.py --train captures\train-idle\features.csv captures\train-running\features.csv --evaluate captures\eval-idle\features.csv captures\eval-running\features.csv
```

This writes `include/model_data.h`, `model.tflite` and `model_report.json`. Training uses only the training sessions. Evaluation uses the separate repeated sessions; it must meet the documented minimum recognition check before export. Those limited bench results do not establish accuracy across other loads or installations.

With sensing inputs safely turned off for the upload stage, rebuild and upload the model-containing firmware. Recheck the settings identifier, apply the agreed voltage and load states again, then compare real board predictions against the known states. Record this final deployment test separately from PC evaluation.

### Reproduce the documented bench model

The normal `tinyml_power` environment uses `include/model_data.h`: initially untrained, or replaced by the model you train yourself. The separate `tinyml_power_bench` environment uses `examples/bench-model/model_data.h` from the documented resistor test. Its configuration identifier must still match before it can classify measurements.

```powershell
pio run -e tinyml_power_bench
pio run -e tinyml_power_bench -t upload --upload-port COM11
```

That model recognises the recorded bench task, not arbitrary loads. The settings guard is not an identity check for a transformer, CT or appliance: those physical items and their calibration must also match. Use your own labelled sessions for a different setup.

## Modify the example

- `include/board_config.h`: fixed pins, poll interval and window size.
- `include/meter_spi.h`: ordinary E36 SPI access and RMS decoding.
- `include/model_runner.h`: real TFLM inference and model memory.
- `src/main.cpp`: scheduling, configuration, serial, display and bounded HTTP service.
- `web/dashboard.html`: dashboard source. After editing, run `python scripts/embed_dashboard.py`, then rebuild.
- `scripts/capture.py`: labelled PC recordings.
- `scripts/train_model.py`: model training, held-out evaluation and reproducible model-file creation.
- `tests`: host checks. Synthetic software fixtures are separate from physical measurements.

[Recorded bench data, settings and plots](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/) show examples of the outputs and how they are reproduced.

Our source uses the repository licence. Runtime/library attribution is listed in [model notes](docs/MODEL.md). No physical test results or calibration claims should be inferred from the untrained template.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
Power-Analysis/
├── docs/
│   ├── MODEL.md
│   ├── OUTPUT.md
│   ├── SCALING.md
│   └── VALIDATION.md
├── examples/
│   ├── bench-model/
│   │   ├── model_data.h
│   │   ├── model_report.json
│   │   ├── model.tflite
│   │   └── README.md
│   ├── ILLUSTRATIONS.json
│   ├── README.md
│   ├── TinyML-E36-Integration-Prompt.md
│   ├── TinyML-E36-Integration.png
│   ├── TinyML-Power-Analysis-Flow.png
│   ├── TinyML-Power-Analysis-Illustration-Prompt.md
│   ├── TinyML-Test-Summary-Prompt.md
│   └── TinyML-Test-Summary.png
├── include/
│   ├── board_config.h
│   ├── dashboard_html.h
│   ├── meter_spi.h
│   ├── model_data.h
│   ├── model_report.json
│   ├── model_runner.h
│   ├── model.tflite
│   └── power_math.h
├── scripts/
│   ├── capture.py
│   ├── create_archive.py
│   ├── embed_dashboard.py
│   ├── requirements-model.txt
│   └── train_model.py
├── src/
│   └── main.cpp
├── tests/
│   ├── README.md
│   ├── replay_model.cpp
│   ├── test_dashboard.mjs
│   ├── test_math.cpp
│   └── test_model.cpp
├── web/
│   └── dashboard.html
├── BUILD_VALIDATION.json
├── LICENSE
├── PACKAGE_MANIFEST.json
├── platformio.ini
├── README.md
└── VERSION.md
```
<!-- /ditronix-project-tree -->

DitroniX.net
