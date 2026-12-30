# IPEM S3-AI Transformer Analysis utility

**Package 0.1.7-dev.1 — source package.** Firmware and PC tools carry the same utility version. This folder is self-contained and has no dependency on `Code/DMA/WIP`.

| Package | Current version | Contents and download |
| --- | --- | --- |
| Firmware and PC tools | **0.1.7-dev.1** | Optional OLED, reference entry, calibration and capture tools. [Source ZIP](../IPEM-S3AI-Transformer-Analysis.zip) · [Revision notes](VERSION.md). |
| Recorded results and raw data | **0.1.3** | 25 capture folders, including PMA, with settings, sample READMEs and reproduction plots. [Results and file list](../../../Documents/AC-Mains-Transformer-Analysis/) · [Results ZIP](../../../Documents/AC-Mains-Transformer-Analysis/IPEM-S3AI-Transformer-Analysis-Results.zip). |

The two packages are versioned separately. Earlier captures retain the firmware version actually used; publishing a new utility does not change their original measurements or logs.

This utility helps compare the **transformers**, their output levels, calibration settings and recorded waveforms. It uses the board's SPI and DMA facilities to perform that investigation. It is not primarily a DMA example or a general-purpose power-monitoring application.

- Intended results page: [AC Mains Transformer Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis). Includes the measured example outputs and their limitations.
- [Transformer catalogue](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Voltage-Transformers) and [voltage sense input](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Voltage-Sense-Input).
- [DMA setup graphic](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode) and [computer setup guide](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup).
- [Version, provenance and test status](VERSION.md) · [Code guide](docs/CODE_GUIDE.md) · [Serial commands](docs/SERIAL_COMMANDS.md) · [Tools index](../README.md).
- [Self-contained source ZIP](../IPEM-S3AI-Transformer-Analysis.zip), provided with this package. It contains no credentials, captured bench data or build directories.

## Optional OLED and reference entry

The optional SSD1306 **128x32** display panel uses the expansion-port I2C bus,
**SDA GPIO8 / SCL GPIO9**, at address 0x3C or 0x3D. The address probe detects an
acknowledgement, not the display model. Leave the panel disconnected or compile
with `-DENABLE_TRANSFORMER_OLED=0` if another device occupies those addresses.
The bundled GyverOLED dependency retains its MIT licence.

Pages rotate approximately every four seconds:

- **Status, reference and V1:** reference and register RMS voltage are in
  mains-equivalent volts after calibration, not the secondary's 14.03 V.
- **PGA, UgainA and Diff:** Diff is the percentage difference between the shown
  V1 reading and reference. It is not a firmware error indicator. Before test
  preparation, PGA is labelled as the requested value.
- **THD and calibration status:** V1 THD is the waveform estimate for harmonics
  2-15. Missing or unqualified values show `--`. Applied gains remain volatile.

The command loop services the display. One synchronous status update occurs
before DMA capture; no display task or display callback runs during reception.
The PMA bench run verifies capture/calibration with the panel connected, and
the setup photograph records the displayed 3.76% result.

**Two places to enter commands:**

| Interface | Enter here | Example |
| --- | --- | --- |
| Board serial command | Serial terminal at 115200 baud | `reference 243.32` |
| PC tool option | Python command in PowerShell or Terminal | `--reference 243.32` or `--owon-port COM5` |

The reference is the measured **primary/mains** voltage. Entering a reference
does not start calibration. The user settings in `src/transformer_compare.cpp`
include `DEFAULT_REFERENCE_V`: zero requires explicit entry. A manually entered
value does not track subsequent mains changes. The live PC tool reads the OWON
and forwards fresh values to the board; close competing serial monitors first.
Use a new run folder when changing source. The full worked commands below
include the separate physical-input declarations and preparation checks.

Send `oled` through the board serial terminal to report the optional panel's
acknowledgement and show the current status. This does not start a measurement.

## Example outputs and test data

- [AC Mains Transformer Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) shows the bench setup, waveform plots, harmonics and comparison tables produced from these tests.
- [Results README and individual capture index](../../../Documents/AC-Mains-Transformer-Analysis/README.md) provide the saved samples, register settings, reference records and offline plotting instructions.
- [Complete results ZIP](../../../Documents/AC-Mains-Transformer-Analysis/IPEM-S3AI-Transformer-Analysis-Results.zip) is optional. It is separate from the utility source ZIP because these are test results, not firmware.
- Use these saved results to explore the outputs without connecting hardware.

## On this page

[Purpose](#what-it-does) · [Safety](#electrical-safety) · [Hardware](#hardware-before-software) · [PC setup](#set-up-the-pc-tools) · [Build/upload](#build-and-upload-the-firmware) · [Ports](#identify-your-ports) · [Fixed reference](#run-with-a-fixed-reference) · [Live reference](#run-with-an-owon-live-reference) · [Restore](#restore-the-original-settings) · [Plots](#view-the-results) · [Recovery](#if-a-test-fails) · [Tree](#complete-firmware-tree).

## What it does

1. Uses **SPI** to check the ATM90E36A, snapshot its original configuration and select voltage channels/PGA.
2. Temporarily switches the ATM90E36A to its **DMA streaming role**. The meter is master; the ESP32-S3 receives raw voltage samples through its SPI slave/DMA peripheral.
3. Returns to normal **SPI register access**. Bounded calibration averages RMS readings and adjusts the selected voltage gain registers against a fixed or live measured reference.
4. Saves before/after waveform previews, actual register settings, reference information and versioned test logs. Separate PC plotters compare waveform shape and harmonics.
5. After saving a successful result, you explicitly restore the original settings using the restoration helper below.

- No calibration runs automatically at boot. Gains are volatile, not saved to flash.
- The helper's success does **not** automatically restore gains. Keep the board powered and avoid resetting it until you have saved and verified restoration.
- AC1-only and shared V1/V2/V3 modes are supported. These tests do not capture or calibrate current.
- A 0.1% convergence threshold is a stopping criterion, not a certified accuracy specification.
- Waveform THD estimates cover harmonics 2–15. They are not voltage-error percentages, isolated transformer specifications or substitutes for input-limit checks.

## Electrical safety

**Mains electricity can cause fatal electric shock or fire.** Mains-side work requires suitable electrical training and competence; if unsure, use a qualified electrician or another suitably competent professional.

- Isolate all supplies and verify the circuit is de-energised before changing connections, taps or jumpers. Include USB, PoE and other possible feeds.
- Use an appropriately rated isolated AC source, protected mains connections and suitable test equipment. Never apply mains directly to the board's low-voltage inputs.
- Firmware checks and USB power do not remove electrical hazards. Bench photographs are examples, not construction instructions for an unprotected mains fixture.

[HSE electrical safety guidance](https://www.hse.gov.uk/electricity/withequip.htm).

## Hardware before software

- This firmware targets **IPEM S3-AI with ATM90E36A**, using the pin mapping documented in `include/atm_core.h`. Do not upload it unchanged to other monitors.
- Disconnect every supply before changing leads, taps or jumpers. Use an appropriately protected isolated low-voltage AC fixture; mains-side work requires suitable competence and equipment.
- Set **PM0/PM1 High / Normal**, both bottom pin pairs, and remove **JP9 completely** for GPIO-controlled SPI/DMA switching.
- For the shared single-phase test, use the documented **JP32/JP33** sharing links. For AC1-only, change the links with all supplies disconnected and select `--channels V1`.
- Keep the power/loading arrangement consistent. The bench series used USB board power with the AC-to-rectifier feed disconnected.
- Start each different transformer at **PGA 1x**. Measure its real off-load secondary voltage; a nominal 12 V label is not the actual off-load output.
- Check the fitted board's divider and physical RMS, peak and individual ADC pin limits before applying power. The tested schematic's 8–19 V annotation is not a universal limit for every board revision.
- `--adc-max-mv` is a declared worst-case **differential ADC RMS in millivolts**, not secondary volts. Neither that declaration, calibration nor digital code margin protects an overloaded input.
- Use measured mains voltage as the reference. Do not substitute a nominal 230/240 V supply rating.

## Set up the PC tools

You need Python 3 and PlatformIO for building/uploading. The PC scripts use `pyserial`, `numpy` and `matplotlib`. Java, the Arduino IDE and Home Assistant are not required. The firmware uses the Arduino framework through PlatformIO.

Keep this complete folder together. Open a terminal in **`Code/Tools/Transformer-Analysis`**, not in its `PC` subfolder.

### Windows PowerShell

```powershell
py -3 -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r PC/requirements.txt
.\.venv\Scripts\python.exe PC/transformer_compare.py --version
```

Use the virtual environment's Python directly; no PowerShell activation-policy change is needed. If your Python command is `python` rather than `py`, use that installed interpreter to create the environment.

### macOS or Linux terminal

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r PC/requirements.txt
.venv/bin/python PC/transformer_compare.py --version
```

The examples below use Windows paths/ports. On macOS/Linux use `.venv/bin/python` and your actual `/dev/cu.*` or `/dev/tty*` device. Port access may need local OS configuration; do not assume `COM11` exists elsewhere.

## Build and upload the firmware

Open this folder as the PlatformIO project. The pinned target is `espressif32@6.9.0` with `esp32-s3-devkitc-1` and the Arduino framework. No external Arduino library is required by this utility.

In the **PlatformIO terminal**, from the project root:

```powershell
pio run -e transformer_compare
```

After checking your actual board and upload port:

```powershell
pio run -e transformer_compare -t upload --upload-port COM11
```

- Replace `COM11` with your board's port. Upload only one application at a time.
- Close serial monitors before using the PC helper. It needs exclusive access to the board port.
- The generic build keeps the original 8 MB target layout; the tested board has 16 MB flash. No PSRAM is required. Do not change board or flash settings blindly.
- An upload replaces the existing application; this is not an ESPHome add-on or an OTA package.

## Identify your ports

```powershell
.\.venv\Scripts\python.exe -m serial.tools.list_ports -v
```

Identify the board and reference meter separately. `COM11` and `COM62` were bench examples, not fixed assignments. A USB device can receive a different number after reconnection.

## Run with a fixed reference

Read the **current mains voltage** from your reference meter. Keep it representative during calibration; the software cannot track an unconnected meter.

The following values reproduce the **1 VA bench test**: 242 V entered reference, 13.7 V measured secondary, 155 mVrms declared ADC envelope and 245 V mains comparison envelope. They are **not defaults for your transformer or board**. Replace them after your own physical checks.

```powershell
.\.venv\Scripts\python.exe PC/transformer_compare.py --port COM11 --reference 242 --name "My transformer" --channels shared3 --secondary-v 13.7 --adc-max-mv 155 --max-mains 245 --voltage-pga 1 --hardware-checked --calibrate --out captures/transformer_01
```

- `--name` identifies the actual unit/tap. Use a new output folder for every run; previous evidence is not overwritten.
- `--channels shared3` selects V1/V2/V3 from a correctly shared single-phase input. `--channels V1` captures/calibrates AC1 only and preserves the other gains.
- `--voltage-pga` accepts 1, 2 or 4. Higher gain reduces analogue range; do not inherit a higher PGA when changing to a higher-voltage transformer.
- `--hardware-checked` is your acknowledgement, not an automatic jumper or electrical-limit detector.
- `--calibrate` enables gain updates. Omit it for waveform/register checking without automatic calibration. Preparation still applies the requested test configuration, so restore afterward.
- `--secondary-v` records your measured input. It does not replace the separate physical input checks.
- Constant reference statistics describe the entered number, **not measured mains stability**.

## Run with an OWON live reference

The optional read-only adapter supports the tested **OWON XDM1041** interface. Set its front panel to normal **AC voltage**, RUN, with REL/math/dB/statistics functions off. It must measure the mains reference, not the transformer secondary.

- USB serial settings: **115200 baud, 8N1, no flow control**, inactive DTR/RTS.
- The tool queries only identity, function and voltage. It does not change range/function or trigger a meter calibration.
- Close other meter software. Confirm the actual reference port with the port-list command.

First probe the meter without opening the board:

```powershell
.\.venv\Scripts\python.exe PC/transformer_compare.py --owon-port COM62 --probe-owon --out captures/owon_probe_01
```

After replacing all unit-specific example values and confirming both devices:

```powershell
.\.venv\Scripts\python.exe PC/transformer_compare.py --port COM11 --owon-port COM62 --name "My transformer live" --channels shared3 --secondary-v 13.7 --adc-max-mv 155 --max-mains 245 --voltage-pga 1 --hardware-checked --dmm-normal-reading-confirmed --calibrate --out captures/transformer_live_01
```

- The adapter validates voltage mode and freshness. Invalid/stale readings stop calibration; it does not silently substitute a fixed value.
- An OWON response timestamp is a host-query time, not proof of an independently timed new conversion.
- Intermittent Windows COM-open errors and USB detection failures occurred on the bench. Retain the failure log. If switching to a fixed reference, read and explicitly supply the **current** displayed voltage and record the new run as fixed.

## Restore the original settings

After a successful capture, keep the same board powered and **do not reset it** before restoring. Its firmware holds the original full-register-block snapshot in RAM.

```powershell
.\.venv\Scripts\python.exe PC/restore_settings.py --port COM11 --run captures/transformer_01 --out captures/transformer_01_restore
```

- Use the actual run folder from your test, including the live run name if applicable.
- The helper sends `restore`, reads the registers, checks SPI read/write, and compares the readback with the run's complete initial snapshot. It saves `restoration.json` and closes the port.
- It requests restoration from the firmware; it does not guess defaults or blindly write gains from a different board's file.
- A reset or power loss can discard the firmware's snapshot. An ESP-only reset may leave ATM registers applied. If restoration is not verified, keep the logs and re-establish a known configuration before another test.

## View the results

```powershell
.\.venv\Scripts\python.exe PC/plot_transformers.py captures/transformer_01 --out plots/transformer_01
.\.venv\Scripts\python.exe PC/plot_voltage_channels.py captures/transformer_01 --out plots/transformer_01_channels
```

Compare two saved runs without connecting hardware:

```powershell
.\.venv\Scripts\python.exe PC/plot_transformers.py captures/transformer_01 captures/transformer_02 --out plots/comparison_01
```

- `waveforms.csv` contains raw counts and nominal time, not independently calibrated volts.
- Shape comparisons normalise each waveform and align a crossing. They do not establish absolute phase differences between transformers.
- Channel plots share one raw-count/time scale; they do not independently normalise V1/V2/V3.
- THD/harmonic estimates cover a short preview and the whole sensing path. Lower THD does not alone prove a more faithful mains waveform.
- See the [analysis page](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) for plot examples, ordinary-monitoring context, input qualifications and measured comparisons.

## Example calibration output

The fixed-reference option is a **manual-input voltage calibration helper**: enter the mains RMS voltage measured by your DMM, and retain the resulting register codes.

The following **illustrative V1-only example** starts at UgainA = 40000, reads 200 V against a 240 V reference, and finishes at 48000. It shows the output format, not settings to copy unchanged into a board.

```text
TC_CAL_RESULT,UgainA=48000,UgainB=52800,UgainC=52800,reference_V=240.000000,selection=V1,volatile_only=1
TC_CAL_REGISTER,name=MMode1,address=0x0034,value_dec=0,value_hex=0x0000,voltage_PGA=1
TC_CAL_REGISTER,name=UgainA,address=0x0061,value_dec=48000,value_hex=0xBB80,PGA_multiplier=1,digital_vs_default=0.909090909,digital_from_start=1.200000000,check_reference_over_measured=1.000000000
```

| Output value | Meaning | Where it goes |
|---|---|---|
| `MMode1`, address `0x0034`, value `0x0000` here | Complete mode word; this example selects 1x voltage PGA with other fields zero. | The target firmware's ATM90E36A mode/PGA initialization. Use the **actual complete word** printed for your run. |
| `UgainA`, address `0x0061`, `48000` / `0xBB80` here | Final V1 digital correction code. Decimal and hex represent the same number. | The target firmware's V1 voltage-gain setting, using its register/API conventions. |
| `UgainB` / `UgainC`, addresses `0x0065` / `0x0069` | V2/V3 corrections. In this V1-only example they remain at 52800 and are **not calibrated**. | For shared3 runs, use each channel's own printed result; additional register-report lines are emitted. |
| `PGA_multiplier=1` | Analogue gain of 1x; available choices are 1x, 2x and 4x. | It is encoded in MMode1, not applied as an extra voltage multiplication. |
| `digital_vs_default=0.909090909` | 48000 / 52800, relative to the default digital coefficient. | Explanation only; not another register or extra multiplier. |
| `digital_from_start=1.2` | 48000 / 40000: total digital correction during this attempt. | Explanation only; already included in the final code. |
| `check_reference_over_measured=1` | Final reference/reading check ratio after convergence. | Verification only, not another calibration setting. |
| `volatile_only=1` | The utility does not save these settings to flash. | Retain the result and deliberately integrate it into your own firmware. |

**Why the correction must not be applied twice:** the new Ugain code changes a 200 V reading to 240 V in this example. Multiplying that corrected reading by 1.2 again would display **288 V**, 20% too high. Software power/energy calculations can also be wrong if they use that wrongly scaled voltage. Once the final Ugain code is applied, do not repeat the same correction in a display, filter or application multiplier.

### Arduino and PlatformIO

Both use the same register values when running the same Arduino-framework application. PlatformIO is the build environment; it does not change the calibration maths. For the illustrative V1-only result above, a configuration header might retain:

```cpp
#include <stdint.h>
constexpr uint16_t voltage_mode_word = 0x0000;
constexpr uint16_t voltage_gain_v1 = 0xBB80; // 48000 decimal
```

These constants **do not write the meter by themselves**. Map them to the existing meter-initialization settings/API in the target application. Preserve unrelated mode fields and use the required protected-block/checksum handling. Repeat the meter check after installation.

### YAML / ESPHome

YAML calibration fields belong to the component being used. There is no universal `UgainA` or `MMode1` YAML key. A field may accept a raw register code, a library-specific coefficient or a software output multiplier; those meanings are different.

- For a component exposing raw meter gain/mode settings, use its documented mapping and units for the printed register values.
- A software `multiply` filter changes a reported reading; it does not configure the analogue PGA or necessarily write Ugain.
- Do not apply the same voltage correction both in the meter and again in a software filter.
- The supplied [ESPHome DMA examples](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/ESPHome/) remain development examples. This calibration utility is separate Arduino-framework firmware; its values require deliberate integration, not flashing both firmwares at once.

Read [the calculation and register guide](docs/CALIBRATION.md) for the exact formula, PGA bit fields, rounding, limits and verification steps. The `TC_CAL_RESULT` and `TC_CAL_REGISTER` lines precede restoration; a later restored snapshot contains the original values, not the calibration you intend to retain.

## Files saved by a run

| File | Meaning |
|---|---|
| `run.json` / `serial.log` | Host/firmware versions, options, command outcomes and errors. |
| `reference.json` | Actual live reference history or the explicitly entered fixed value. |
| `before_waveforms.csv` / `waveforms.csv` | Before/after voltage-only previews. |
| `waveform_metadata.json` | Channel order, accepted preview frames and nominal timing. |
| `registers.csv` / `registers.json` | Defaults and actual initial/prepared/final snapshots. |
| `settings.json` / `settings.csv` | PGA, digital gain codes, convergence/stability observations and capture diagnostics. |
| Restoration output folder | Separate restore log, readbacks and success/failure evidence. |

The full receive lasts approximately one second; its preview retains up to 1,600 accepted frames, nominally 200 ms at 8 kHz. Framing and return-to-SPI checks are required. Independent ADC sample continuity has not been verified.

## If a test fails

- Stop changing settings and retain the run folder. The capture helper attempts abort/rollback/restoration on errors; inspect its recorded outcome.
- If restoration cannot be confirmed, do not infer that a printed gain or code margin proves the input is safe. Re-establish a known board configuration before retrying.
- A missing USB port is different from a port already in use. Check Windows/device detection and cable/port state before changing drivers.
- The software refuses invalid reference values and unrepresentable gains. Do not bypass checks to make a run pass.
- Do not leave a transformer connected for a new wiring/tap change: disconnect all supplies first.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
Transformer-Analysis/
├── docs/
│   ├── BOARD_COMPATIBILITY.md
│   ├── CALIBRATION.md
│   ├── CODE_GUIDE.md
│   ├── SERIAL_COMMANDS.md
│   └── VALIDATION.md
├── include/
│   ├── atm_core.h
│   ├── transformer_analysis.h
│   ├── transformer_oled.h
│   └── version.h
├── lib/
│   └── GyverOLED/
│       ├── src/
│       │   ├── charMap.h
│       │   ├── GyverOLED.h
│       │   ├── icons_7x7.h
│       │   └── icons_8x8.h
│       ├── library.properties
│       └── LICENSE
├── PC/
│   ├── _version.py
│   ├── analyze_waveform.py
│   ├── capture_diagnostic.py
│   ├── plot_residual.py
│   ├── plot_transformers.py
│   ├── plot_voltage_channels.py
│   ├── requirements.txt
│   ├── restore_settings.py
│   ├── serial_waveform.py
│   ├── transformer_compare.py
│   ├── transformer_record.py
│   └── transformer_reference.py
├── scripts/
│   ├── create_source_archive.py
│   └── update_firmware_tree.py
├── src/
│   └── transformer_compare.cpp
├── tests/
│   ├── stubs/
│   │   ├── Arduino.h
│   │   └── atm_core.h
│   ├── test_restore_settings.py
│   ├── test_transformer.cpp
│   └── test_transformer_reference.py
├── .gitignore
├── LICENSE
├── PACKAGE_MANIFEST.json
├── platformio.ini
├── README.md
├── SOURCE_PROVENANCE.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->

## Maintaining or adapting the utility

- Read [the code guide](docs/CODE_GUIDE.md) before changing pins, channel masks, buffers, timing or register handling.
- `include/version.h` and `PC/_version.py` identify the dedicated utility. Preserve old evidence/version identifiers when adding results.
- Run the [software checks](docs/VALIDATION.md) after changes. Native tests use a fake meter and do not replace hardware validation.
- This utility is specific to ATM90E36A/S3-AI. Shared transformer observations may be useful on other boards, but chip capability, GPIO wiring, dividers and firmware must be checked separately.
- [Board compatibility and DMA-control routes](docs/BOARD_COMPATIBILITY.md) records the checked distinctions, including E32 versus E36 devices and the original IPEM/PiHat control options.
- More task-focused utilities can be added beside this one in **Tools**, each with its own README and dependencies.

## Licence and status

The repository's [GPL licence](LICENSE) is included unchanged. Package **0.1.7-dev.1** retains the earlier controller's calibration and capture logic and adds optional OLED status pages. I have flashed and bench-tested it on IPEM S3-AI revision 1.2612.104, including the PMA capture and restoration of the original E36 settings. See [VERSION.md](VERSION.md) for the checks and remaining limits.

DitroniX.net
