# DMA Examples and Testing

- [View the latest waveform plots](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Waveform-Comparisons): CT1 load on, then USB power with the AC-to-rectifier feed disconnected. Includes the comparison and downloadable data.

**New to the tools?** Follow [Computer Setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup) for Windows installation, Mac differences, the ZIP download and your first SPI check. It distinguishes computer terminal commands from board commands.

**Example suite 0.1.0-wip.1.** The firmware prints its version at startup; send `version` to check it. [Release notes](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/_files/VERSION.md/).

[DMA Basics and jumper setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode) · [DMA source code](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/) · [Home Assistant / ESPHome](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI)

These examples help you prove normal SPI communication, switch to ATM waveform output, inspect actual samples and return to register access. **Development examples, not a production or calibrated meter.** Begin with the CT load off.

## 1. Check the hardware

> **Power off. Set jumpers. Reconnect last.**
>
> With **every supply disconnected**, set **both PM0 and PM1 High / Normal mode (bottom pairs, pins 1-2 on both)**, and **remove JP9 completely**, leaving its three pins open.
>
> **Only after both checks are complete, reconnect the isolated low-voltage sensing fixture and USB.** See [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode) for the visual setup guide.

The first bench session used the IPEM S3-AI with an ESP32-S3, detected 16 MB flash, JP9 removed, voltage sensing connected and no CT current. The generic PlatformIO board definition uses an 8 MB flash layout, which uses part of that fitted flash. No PSRAM is required by this example.

The PCB line bars identify the default positions. PM0/PM1 have pin 1 at the bottom; JP9 has a different orientation. For GPIO-controlled switching, remove JP9 rather than fitting its fixed SPI default.

## 2. Build and upload

All DMA firmware lives in the S3 repository under **`Code/DMA/`**. Open `Code/DMA/WIP/PlatformIO` as the PlatformIO project. It uses the Arduino framework, PlatformIO espressif32 6.9.0, Arduino ESP32 2.0.17 and Ethernet 2.0.2.

```powershell
pio device list
pio run -e dma_switchable
pio run -e dma_switchable -t upload --upload-port COM11
pio device monitor --port COM11 -b 115200
```

Replace COM11 with your board's actual port. Close the monitor before uploading or opening another serial client. Upload one firmware at a time. `dma_switchable` requires JP9 removed; the fixed-jumper variants have different policies and should not be swapped without checking their setup.

## 3. Prove ordinary SPI first

Send one command at a time and wait for it to finish:

```text
rw
regs
speed
```

`ready=1` means the SPI driver initialised; it does not prove that the meter answered. Require the explicit `DMACtrl R/W/restore PASS` result from `rw`. The test changes DMACtrl, checks it and restores its previous value. `speed` compares 200 register/echo pairs at each requested SPI clock.

In the unloaded bench tests, all seven SPI settings from 50 kHz to 1 MHz returned zero failed pairs. The displayed transaction rate rose from about 2,137 to 16,458 transactions/s. Requested SPI clock and useful transaction throughput are different quantities; measure physical clock timing separately when required.

`regs` prints uncalibrated register values. This fixture reported roughly 317–319 V, 50.1 Hz and 0.001 A per unloaded current channel. These are observations of the current configuration, **not a reference voltage measurement or an accuracy claim**. Establish suitable gains with the actual transformer, CTs and a reference instrument before using engineering units. The optional `init <voltage gain> <current gain> <50|60>` command is a development configuration helper.

## 4. Capture a voltage/current pair

After physically confirming JP9 is absent:

```text
arm_removed
cap pair 4 3 0
rw
regs
```

Enter each line separately in the serial monitor and wait for its result:

| Command | What it means and what to expect |
|---|---|
| `arm_removed` | Acknowledge that you have physically removed JP9. This arms the switchable firmware to control GPIO42, so it can change between normal SPI and ATM DMA output. Look for `ARMED: JP9 must be physically absent!`. Arming alone does not start a capture. |
| `cap pair 4 3 0` | `cap` means capture raw waveform samples. `pair` selects current I1 and voltage V1. `4` selects the DMA clock divider (1.6384 MHz requested serial clock); `3` requests three seconds; the final `0` disables UDP streaming and runs local diagnostics. The board receives the samples, prints capture statistics and attempts to return to normal SPI. It does not save a waveform file; use the `wave` example below to export sample values. |
| `rw` | Check that normal SPI register access works again after the capture. The firmware reads, changes, verifies and restores the DMA control register. Look for `DMACtrl R/W/restore PASS`. |
| `regs` | Read and display the diagnostic register values, so you can inspect the meter state after returning to SPI. These values still need suitable calibration before they represent reliable volts, amps or power. |

**`arm_removed` is an operator confirmation, not an automatic jumper detector.** The firmware cannot prove that JP9 is absent. Remove it with all power disconnected, as described in the setup step, before sending this command. After a restart, the example must be armed again before a switched capture. If arming or capture/restoration checks fail, stop and retain the log before retrying.

During capture, GPIO42 High selects ATM waveform output (ATM master, ESP32 receiver). At the end, the firmware attempts to set GPIO42 Low and restore ordinary SPI (ESP32 master, ATM slave). The `rw` command checks that return to register access.

An actual passing three-second result was:

```text
DMA_RX_PIN,5
DMA,pair,4,1638400,32,48,24014,24012,0,0,8000.730,512.047,192112,0,0,0,1,1
DMACtrl R/W/restore PASS
```

| Field | Meaning in this result |
|---|---|
| `pair,4,1638400,32,48` | Profile; divider; requested SCLK in Hz; bits per slot; channel mask |
| `24014,24012` | Accepted frames; nominal expected count for the measured capture window |
| `0,0` | Short frames; nonzero padding errors |
| `8000.730,512.047` | Received frames/s; payload kbit/s |
| `192112` | Accepted payload bytes |
| `0,0,0` | UDP bytes sent; queue drops; send errors — UDP was disabled |
| `1,1` | Format check passed; DMACtrl/SPI restoration passed |

Small frame-count differences arise from start/stop boundaries and measured-window timing. A near-8 kHz rate and zero detected framing errors do not independently establish that every ADC sample was captured. Use external CS counting and clock observation for a lossless-capture claim.

The initial handover received on GPIO6 and produced constant samples with padding errors. Physical testing found valid data on **ATM SDO / GPIO5** with `PIN_DIR_SEL=0`. The corrected driver maps GPIO5 to the ESP32 SPI-slave **MOSI receive input**, with its MISO output disabled. Peripheral signal names describe its receiving role here; this is not an instruction to change board wiring.

## 5. View a real waveform over USB first

`wave` stores the first 1,600 accepted frames in a bounded buffer. It emits them over serial **after DMA has stopped and SPI has been restored**, avoiding serial printing in the receive loop. At the nominal sample rate, the preview covers 0.2 seconds.

From the repository root, open the PC tools folder and run:

```powershell
cd Code/DMA/WIP/PC
python -m pip install pyserial numpy matplotlib
python serial_capture.py --port COM11 --out serial.log --command rw --command arm_removed --command "wave pair 4 1" --command rw
python serial_waveform.py serial.log --out capture_serial --plot
```

This creates `waveforms.csv`, a summary and `measured_serial_waveform.png`. The capture helper sends the explicitly requested `arm_removed` command: perform the hardware checks first. The parser rejects an incomplete waveform block or missing rows.

![Measured V1 waveform and unloaded I1 noise, uncalibrated ADC counts](https://raw.githubusercontent.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/main/Code/DMA/WIP/examples/MEASURED_serial_waveform.png)

This is a physical capture with the CT load off. Each channel has its own vertical scale. The time axis assumes the nominal 8 kHz cadence; waveform continuity has not been independently verified. Voltage distortion is visible. Its cause is unconfirmed; transformer and sensing-path comparisons will continue during phase-two testing. Raw RMS counts are not volts or amps.

The [loaded CT1 and rectifier-feed comparison](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Waveform-Comparisons) adds two further physical captures, their setup conditions and downloadable raw data. Read the [commented code guide](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/docs/_files/CODE_TOUR.md/) before adapting the examples.

## 6. Compare profiles and clock settings

```text
cap single 4 10 0
cap split 4 3 0
cap neutral 4 3 0
cap24 three 4 3 0
cap all 4 3 0
sweep pair 1 0
rw
regs
```

The command parts are separated by spaces: `cap single` means the `cap` command with the `single` profile.

```text
cap   <profile> <clock-divider> <duration-seconds> <UDP-enable>
cap24 <profile> <clock-divider> <duration-seconds> <UDP-enable>
sweep <profile> <seconds-per-divider> <UDP-enable>
```

- `cap` captures the selected raw waveform channels, normally using 32-bit slots. Each slot carries a signed 24-bit ADC sample plus padding. The `all` profile automatically uses packed 24-bit slots.
- `cap24` explicitly selects packed 24-bit slots. It retains the same ADC sample precision while sending fewer bits per frame; this gives the three-pair profile more receiver timing margin.
- The clock divider controls the ATM-generated DMA serial clock, not the mains frequency or the nominal 8,000 frames/s sample cadence. `4` requests 1.6384 MHz: `16,384,000 / (2 * (4 + 1))`. A larger divider makes this clock slower and leaves less time between frames.
- The duration is in seconds: `10` means ten seconds; `3` means three seconds. Captures in this example accept 1-120 seconds.
- The final `0` disables UDP streaming and runs local diagnostics. `1` enables UDP after Ethernet and the PC destination have been configured with `net <PC IPv4>`; it does not mean a channel or pin number.

`I1`, `I2` and `I3` are current ADC channels; `I4` is the neutral/additional current channel. `V1`, `V2` and `V3` are voltage ADC channels. A profile selects inputs to capture; it does not rewire the board or energise a CT load.

| Command | What this example does |
|---|---|
| `cap single 4 10 0` | Capture I4, I1, V1, I2 and I3 for ten seconds, using divider 4 and 32-bit slots, with UDP off. This profile shares one voltage waveform across the selected current inputs. |
| `cap split 4 3 0` | Capture I1/V1 and I2/V2 for three seconds, using divider 4 and 32-bit slots, with UDP off. `split` is the profile name; choose physical input connections separately. |
| `cap neutral 4 3 0` | Capture neutral/additional current I4 and voltage V1 for three seconds, using divider 4 and 32-bit slots, with UDP off. |
| `cap24 three 4 3 0` | Capture I1/V1, I2/V2 and I3/V3 for three seconds, using divider 4 and packed 24-bit slots, with UDP off. |
| `cap all 4 3 0` | Capture all seven inputs (I4, I1, V1, I2, V2, I3 and V3) for three seconds, using divider 4. This profile automatically uses packed 24-bit slots; UDP is off. |
| `sweep pair 1 0` | Test I1/V1 for one second at each eligible divider from 4 through 15, with UDP off. The firmware skips settings that fail its frame/timing budget and stops on a capture failure. Here `1` is the duration per divider, not the divider itself. |
| `rw` | Check normal SPI access by reading, changing, verifying and restoring the DMA control register. Look for `DMACtrl R/W/restore PASS`. |
| `regs` | Read and display the diagnostic register values after the capture tests. |

Run these commands one at a time and wait for each result before sending the next. Keep the CT load off for this bench procedure.

| Profile tested | Format | Measured frames/s, approximately | Measured payload, approximately |
|---|---|---:|---:|
| Pair: I1, V1 | 2 × 32 bits | 8,001 | 512 kbit/s |
| Single: I4, I1, V1, I2, I3 | 5 × 32 bits, 10 seconds | 8,001 | 1,280 kbit/s |
| Split: I1/V1, I2/V2 | 4 × 32 bits | 8,001 | 1,024 kbit/s |
| Neutral: I4, V1 | 2 × 32 bits | 8,001 | 512 kbit/s |
| Three: I1/V1, I2/V2, I3/V3 | 6 × 24 bits | 8,000 | 1,152 kbit/s |
| All seven inputs | 7 × 24 bits | 8,001 | 1,344 kbit/s |

Passing runs had zero detected short/padding errors and successful SPI restoration. These are selected unloaded bench runs, not a guarantee for every board, fixture, duration or network workload. Profiles select channels, not physical wiring. Three voltage inputs in this fixture do not prove a three-phase installation or phase relationships.

**Practical receiver limit:** six channels in 32-bit slots at divider 4 produced many short frames. Pair capture at divider 14 did too. Both occupy about 117.2 µs of a 125 µs frame window, leaving only about 7.8 µs for receiver rearming. The example now reserves at least 15 µs as a receiver timing budget; that is a measured-software guard, not a new ATM datasheet requirement. It rejects those combinations and recommends 24-bit slots or a faster valid clock. The exact failure mechanism still needs external timing analysis.

The pair sweep passed dividers 4–13, approximately 1.6384 MHz down to 585.1 kHz requested SCLK. Payload stayed near 512 kbit/s because the ADC group cadence stayed near 8 kHz. The guarded sweep skips dividers 14 and 15 and stops if a tested capture fails.

32-bit aligned captures use ESP32 receive GDMA. The 18-byte three-phase and 21-byte all-channel formats use the SPI FIFO while still receiving the ATM's DMA stream.

## 7. Calculate RMS, frequency and voltage harmonics

The supplied Python analysis example works on the saved raw CSV:

```powershell
python analyze_waveform.py capture_serial/waveforms.csv --out analysis --plot
```

It removes the record's mean, calculates AC RMS in ADC counts, estimates voltage frequency from positive zero crossings and calculates windowed voltage harmonic amplitudes. Results go to `analysis.json`, `voltage_harmonics.csv` and a plot. The original 1,600-frame CT-off record gave a frequency estimate of **50.09 Hz** using nominal 8 kHz timing; its illustrative voltage THD estimate over harmonics 2–15 was about **6.92%**.

This short-record estimate is not a calibrated, standards-compliant THD measurement and is not the same as reading the ATM's THD register. It describes the voltage-sensing fixture in this capture. More record length, verified sampling continuity and appropriate instrumentation are needed for stronger conclusions. Current harmonics and power cannot be validated from the unloaded CT noise.

The script also contains optional real-power, apparent-power, power-factor and captured-energy calculations. They remain disabled unless both `--voltage-scale` (V/count) and `--current-scale` (A/count, including polarity) are supplied. Establish gain, offset and phase calibration first; the example supplies no physical calibration factors. Reactive-power and wider meter-register examples remain further work.

## 8. Ethernet capture and ESPHome

The included UDP receiver and W5500 code provide a further example. Set `net <PC IPv4>` and use captures ending in `1` to stream to UDP port 5000; see the [code README](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/). `eth` sends synthetic network-test bytes, not ATM samples. Ethernet throughput has not yet been physically validated in this session.

The [Home Assistant/ESPHome DMA page](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI) explains its integration role and links to the same S3 firmware source. ESPHome variants are provided for development; the corrected shared core has not yet been physically tested under ESPHome. Home Assistant diagnostic entities are not an 8 kHz waveform recorder.

If a capture stalls, framing fails or SPI restoration fails, stop and preserve the log. The firmware attempts to leave GPIO42 Low and blocks unsafe reuse after a stalled transaction. Reboot before retrying a stalled capture. Current-load tests, calibrated scaling, independent continuity checks and Ethernet/ESPHome bench validation remain follow-on examples.
