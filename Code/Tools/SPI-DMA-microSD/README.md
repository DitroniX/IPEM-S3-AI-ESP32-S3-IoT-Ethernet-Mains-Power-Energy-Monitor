# IPEM S3-AI - SPI, DMA and microSD burst logger

**Application 0.1.0-dev.3. Bench-tested burst-logging development example.**

[DMA overview](https://docs.ditronix.net/projects/ipem-s3-ai/DMA-Overview) | [DMA basics and jumpers](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode) | [Computer setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup) | [SPI guide](https://docs.ditronix.net/projects/ipem-s3-ai/SPI) | [microSD card guide](https://docs.ditronix.net/projects/ipem-s3-ai/MicroSD)

This self-contained Arduino/PlatformIO example reads ordinary metering registers, captures a short raw waveform block and saves both to the onboard microSD card. Its code-docs home is **Code/Tools/SPI-DMA-microSD**: logging is the task, and PlatformIO is the build method. The SPI and DMA guides will link to this shared utility. Follow the [logging guide and measured waveform](https://docs.ditronix.net/projects/ipem-s3-ai/SPI-DMA-microSD-Logger). [Download the complete source ZIP](../IPEM-S3AI-SPI-DMA-microSD.zip).

## Why capture and writing alternate

The schematic connects microSD to the **ATM bus**, not the Ethernet bus. CLK 7, MOSI 6 and MISO 5 are shared. ATM CS is GPIO 4, microSD CS is GPIO 21 and the expansion CS is GPIO 3. The example routes these signals through SPI3; Ethernet has its separate SPI2 connection.

- Ordinary SPI: ESP32 is master and reads the ATM's calculated registers.
- DMA capture: ATM is master, driving its clock and stream; ESP32 receives into bounded RAM. SD stays deselected.
- Storage: DMA stops and normal SPI is verified. The meter driver releases SPI3, the ESP32 mounts/writes/reads the SD card as master, then unmounts it and verifies metering SPI again.

**This is burst logging with gaps.** It does not claim simultaneous or continuous DMA-to-card recording. RAM buffering cannot make the ESP32 and ATM drive the same shared clock at the same time. Request timestamps, nominal sample indices and the gap before each capture are saved explicitly.

## Startup and card preflight

1. Use a prepared, compatible FAT/FAT32 microSD card. **The application never formats a card.** Existing files are not overwritten or deleted.
2. Set PM0/PM1 High/Normal and remove JP9 completely. Disconnect every supply before changing wiring or jumpers.
3. The firmware initializes the SD card into SPI mode **before any ATM communication**. Other chip selects stay high. A cold power cycle is part of startup validation; an ESP-only reset does not power-cycle the card.
4. Mounting and capacity/free-space checks must pass before the meter becomes ready. Space includes room for the burst files, cluster overhead and a 1 MB reserve.
5. Before writing each set of log files, a 64-byte `CHECK.BIN` is created in that run's new directory and read back exactly. Failed checks stop logging.

Espressif documents the SD-first requirement for [sharing an SPI bus](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/sdspi_share.html). The initial dev.1 trial timed out during card initialization, before file access. The revised SD-first startup passes cold-start validation. Dev.3 passes one SPI-only and five SPI/DMA logging cycles, including card probes, raw binary/CSV read-back and return to register SPI. These are bounded tests on the production 104 board, not full-card endurance or continuous-logging qualification.

## Install and use

- Follow the linked computer-setup guide to install PlatformIO and a suitable USB serial driver. Java is not required for this workflow.
- Open this folder as a PlatformIO project. Build with `pio run -e spi_dma_sd`.
- Identify the actual port with `pio device list`. Upload with the correct port, for example:

```powershell
pio run -e spi_dma_sd -t upload --upload-port COM11
pio device monitor --port COM11 --baud 115200
```

- The development test board is production PCB 1.2612.104. COM11 is its current Windows port, not a universal setting. Use the corresponding device path on macOS/Linux.
- Close any serial monitor before running the PC helper. Only one program can open the same serial port at a time.
- Commands are one line each:

```text
version
status
check sd
arm_removed
log spi
log both
export
```

`log spi` saves register snapshots without a waveform. `log both` requires the explicit removed-JP9 acknowledgement, captures 200 ms of I1/V1/I2/I3, then writes the files. It does not run automatically at boot. `export` downloads the last valid, saved/read-back-verified waveform from RAM after capture; UART 115200 output is not a full-rate live DMA stream.

## Files on the card

Each operation creates a new 8-character run directory below `IPEMLOG`. Filenames use FAT 8.3-compatible names.

| File | Meaning |
| --- | --- |
| `CHECK.BIN` | Small write/read-back preflight pattern; retained as part of that run. |
| `METER.CSV` | Before/after register readings, read-valid flags and ESP uptime. Values require calibration for the actual sensing hardware. |
| `RAW.BIN` | Valid raw frames, 16 bytes each, in I1,V1,I2,I3 order. Each input is three signed 24-bit big-endian bytes plus one zero pad byte. |
| `WAVE.CSV` | The valid raw data decoded into signed ADC counts. The 125 us offsets are nominal, not independently verified ADC timestamps. |
| `REJECT.BIN` | Rejected raw evidence if format checks fail. Never presented as a valid waveform CSV. |
| `INFO.TXT` | Application/receiver versions, gains and mode registers, clock, frame/format counters, timestamps, space and read-back results. |

Binary read-back is byte-for-byte against RAM. CSV read-back checks the saved indices and all four decoded sample values. After unmounting, `POST_SD_SPI,PASS` is a separate check of the saved mode/gain registers and R/W restoration; it is printed on serial because the card is already unmounted.

## PC capture helper

Install `pyserial` with `python -m pip install -r PC/requirements.txt` using the setup guide, then run from this project folder with a **new** output directory:

```powershell
python PC/capture_logger.py --port COM11 --mode both --cycles 3 --ack-jp9-removed --output captures/test-01
```

The helper records the serial log, cycle results and final buffered `wave.csv`. It never flashes firmware, formats cards or deletes files. The acknowledgement flag is valid only after physically confirming the jumper is removed.

## Recorded bench output

AC sensing is on during the verified capture, and the current load remains off. Card-reported identifier: APPSD; capacity 33,554,432,000 bytes. Reported capacity is not a destructive full-card test.

```text
SD_PREFLIGHT,read_write=PASS
CAPTURE,frames=1611,stored=1611,shorts=0,padding=0,format_ok=1,restored=1,gap_before_us=5605539
SD_FILES,/sdcard/IPEMLOG/CCA217C3,write_ok=1,readback=1,csv_readback=1,raw_bytes=25776
POST_SD_SPI,PASS
LOG_DONE,mode=SPI_DMA_SD,ok=1,sd_stage_us=6008054,raw_valid=1
```

This shows a valid raw block, successful binary/CSV readbacks and verified return to metering SPI. `gap_before_us` is the interval after the previous capture; it is not hidden missing waveform continuity. The first capture has no previous reference and reports 0. SPI-only cycles have no raw waveform, so their raw read-back/valid fields are not applicable.

Across five DMA cycles, 8,056 frames are stored with zero reported length/padding failures. Their storage stages take 5.453–6.052 seconds at the conservative 400 kHz setting. This interval includes mounting, capacity checks, file writes/readbacks, unmounting and SPI restoration. It is not a raw SD write-speed benchmark. The final buffered export contains 1,611 frames and is available with the [sample data and settings](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/MicroSD-Logging/).

The mini-application has no OLED driver; a blank panel is expected while it runs. Normal display behaviour returns with display-capable firmware.

## Settings and limits

- Capture duration: 200 ms. Storage: 2048 frames x 16 bytes (32 KiB); overflow rejects the waveform.
- Nominal ADC group rate: 8 kHz. Divider 4 requests 1,638,400 Hz serial clock. These do not establish sample continuity.
- SD clock: 400 kHz for initial shared-bus validation. Increase only after repeatable checks.
- Editable bring-up gain codes: voltage 20200, current 33500 for each channel, 50 Hz. These are examples, not calibration against a reference. Readback codes are included in every run's metadata.
- No network credentials are needed. Ethernet/Wi-Fi streaming, OLED and temperature probes are not used by this mini-application. Their concurrent interaction with SD logging is not yet tested.
- Keep the repository licence, headers and provenance when adapting the code. See [firmware revisions](VERSION.md) and [validation](VALIDATION.md).

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
SPI-DMA-microSD/
├── include/
│   ├── atm_core.h
│   ├── logger_version.h
│   └── version.h
├── PC/
│   ├── capture_logger.py
│   └── requirements.txt
├── src/
│   └── main.cpp
├── DRIVER_PROVENANCE.md
├── LICENSE
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
├── VALIDATION.md
└── VERSION.md
```
<!-- /ditronix-project-tree -->

DitroniX.net
