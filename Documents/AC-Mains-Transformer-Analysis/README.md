# AC Mains Transformer Analysis — test data and settings

**Dataset 0.1.3 — transformer test samples and settings.** I keep my test results here in Documents, separately from the firmware and utilities in Code/Tools.

- [Analysis page](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) explains the setup, observations, THD estimates and application limits.
- [Complete results ZIP](IPEM-S3AI-Transformer-Analysis-Results.zip) contains the samples, settings, reference records and offline plot helpers.
- [Comparison CSV](TRANSFORMER_COMPARISON_TABLE.csv) and [comparison JSON](TRANSFORMER_COMPARISON_TABLE.json) include calibrated runs, diagnostics and external-only reference entries.
- [Complete file list](FILES.md) lists every included file. [Manifest](MANIFEST.json) records file sizes and SHA-256 checksums.
- [Transformer Analysis utility](../../Code/Tools/Transformer-Analysis/README.md) contains the firmware and instructions for making new captures.

Captured metadata retains its original versions, names and local-draft status as a historical record; these files are not instructions to reuse an out-of-range configuration.

Each capture folder includes its own README, test conditions and plot previews, with a link to its full results section. Group comparisons can include several labelled captures; individual-capture views are distinguished.

## Plot presentation revision

Dataset **0.1.3** embeds a larger, readable **DitroniX.net** footer in the plot
images and keeps the individual previews aligned with the results page. The
included offline plotting helpers reproduce that footer. Recorded sample CSVs,
settings, reference records, register snapshots and serial logs are unchanged.
This is a graphics presentation revision, not a new bench test.

## Latest result - PMA TRA12UNI00

The [new 240/12 V, 3 VA PMA capture](captures/PMA_TRA12UNI00_PGA1_fixed_01/) gives **3.76%** estimated THD, the lowest recorded result so far. I use **243.32 V** as a fixed mains reference and measure **14.03 V** secondary, with **1x** voltage PGA. Its README includes both plots and the exact gain codes. The 110 V TRA12UNI11 reference is not tested and has no captured results.

## What the files contain

- `waveforms.csv`: captured voltage sample counts, sample number and nominal time; not calibrated secondary volts.
- `waveform_metadata.json`: channel order, frame count and nominal sample rate.
- `before_waveforms.csv` and its metadata, where present: preview before calibration.
- `settings.json` / `settings.csv`: decoded options, calibration windows and waveform checks.
- `registers.json` / `registers.csv`: actual register values and readbacks, including analogue PGA configuration and digital correction codes.
- `reference.json`, where present: live reference readings. Fixed-reference runs do not contain a live voltage trace.
- `run.json` or `diagnostic.json`: capture status, options and actual recorded versions.
- `serial.log`: the saved controller transcript. Original version identifiers and measurements are retained.
- `transformer_annotation.json`, where present: later identification or tap corrections, without rewriting the captured records.

I include 25 distinct saved capture folders, including the selected CAL baseline. Captured files are copied byte for byte; the manifest records their source hashes. I keep photographs and executable firmware builds outside this data download.

## Read the qualifications first

- **OCV (open-circuit voltage)** is the off-load RMS voltage I measure at the board input. The sensing dividers remain connected and the rectifier feed is disconnected.
- **THD** is a short-record V1 voltage-channel estimate for harmonics 2–15, through the whole sensing path. It is not a calibrated transformer specification or voltage-error percentage.
- Timing is nominally 8 kHz. Independent ADC continuity and a simultaneous mains waveform reference are not established.
- `6V` in original DAT01A folder names refers to the initial description. The corrected tap is **4 V**, with **6.3 V measured output**; annotations retain this correction.
- The original `ZETTLER` filenames refer to the transformer subsequently identified from its photograph as **EBERLE BV33287**. Its **22.4 V input is OUT OF RANGE**; the diagnostic is not normal-use approval.
- **ABTR 24 V / 29.2 V is reference only**. I do not connect it to the IPEM, so it has no waveform capture or gain settings.
- The **BLOCK** diagnostic retains high distortion and the off-load heating I observe; I do not recommend it for this tested sensing application. Approximately 40 C is my estimate, not an instrumented thermal result.
- The Wenzhou 2 VA / 1 VA runs use fixed mains readings of **241 V / 242 V**, respectively. A fixed reference does not establish mains stability.
- Recorded PC-tool and firmware versions can differ across runs. The replay helpers are copied from utility **0.1.5**; they do not change the recorded capture versions.

## Reproduce the plots without a board

No Java, Arduino IDE, PlatformIO, DMM or serial connection is needed for offline plotting. Install Python 3.10 or later, then open a terminal in this results folder.

**Windows — PowerShell:**

```powershell
py -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r reproduction/requirements.txt
.\.venv\Scripts\python.exe reproduction/reproduce.py --out replay-output
```

**macOS — Terminal:**

```sh
python3 -m venv .venv
.venv/bin/python -m pip install -r reproduction/requirements.txt
.venv/bin/python reproduction/reproduce.py --out replay-output
```

- The destination must be new; the script does not overwrite earlier plots.
- Add `--run BL_12v1000_12V_PGA1_live_01` to replay just that capture.
- Replay produces per-capture waveforms, harmonic estimates and channel plots. Noise-floor records use raw-count spectra rather than THD.
- The page groups several captures into comparisons. To overlay captures, pass their folders to `reproduction/plot_transformers.py`; for residual/no-input comparisons use `reproduction/plot_residual.py`.
- Use the same interpreter shown above in place of `python` in the following example:

```sh
python reproduction/plot_transformers.py captures/DAT01A_CAL_shared_restored_live_01 captures/BL_12v1000_12V_PGA1_live_01 --out cal-vs-bl
```

The numerical analysis uses the saved samples and settings. Plot layout, fonts and raster pixels may differ with Python, NumPy or Matplotlib versions. These files support offline analysis; replay never applies saved register settings to hardware.

## Capture index and individual downloads

| Capture | Waveform samples | Settings and registers | Reference / run information |
|---|---|---|---|
| [BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01](captures/BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01/) | [CSV](captures/BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01/waveforms.csv) · [Metadata](captures/BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01/waveform_metadata.json) | [Registers CSV](captures/BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01/registers.csv) · [Registers JSON](captures/BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01/registers.json) | [Diagnostic](captures/BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01/diagnostic.json) · [Correction](captures/BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01/transformer_annotation.json) |
| [BLOCK_VB035112_PGA1_DIAGNOSTIC_01](captures/BLOCK_VB035112_PGA1_DIAGNOSTIC_01/) | [CSV](captures/BLOCK_VB035112_PGA1_DIAGNOSTIC_01/waveforms.csv) · [Metadata](captures/BLOCK_VB035112_PGA1_DIAGNOSTIC_01/waveform_metadata.json) | [Registers CSV](captures/BLOCK_VB035112_PGA1_DIAGNOSTIC_01/registers.csv) · [Registers JSON](captures/BLOCK_VB035112_PGA1_DIAGNOSTIC_01/registers.json) | [Diagnostic](captures/BLOCK_VB035112_PGA1_DIAGNOSTIC_01/diagnostic.json) · [Correction](captures/BLOCK_VB035112_PGA1_DIAGNOSTIC_01/transformer_annotation.json) |
| [BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01](captures/BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01/) | [CSV](captures/BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01/waveforms.csv) · [Metadata](captures/BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01/waveform_metadata.json) | [Registers CSV](captures/BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01/registers.csv) · [Registers JSON](captures/BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01/registers.json) | [Diagnostic](captures/BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01/diagnostic.json) · [Correction](captures/BLOCK_VB035112_SECONDARY_DMM_RECONNECTED_PGA1_DIAGNOSTIC_01/transformer_annotation.json) |
| [BL_12v1000_12V_PGA1_live_01](captures/BL_12v1000_12V_PGA1_live_01/) | [CSV](captures/BL_12v1000_12V_PGA1_live_01/waveforms.csv) · [Metadata](captures/BL_12v1000_12V_PGA1_live_01/waveform_metadata.json) | [Settings](captures/BL_12v1000_12V_PGA1_live_01/settings.json) · [Registers CSV](captures/BL_12v1000_12V_PGA1_live_01/registers.csv) · [Registers JSON](captures/BL_12v1000_12V_PGA1_live_01/registers.json) | [Run](captures/BL_12v1000_12V_PGA1_live_01/run.json) · [Reference](captures/BL_12v1000_12V_PGA1_live_01/reference.json) |
| [CX_4120_12V_PGA1_live_02](captures/CX_4120_12V_PGA1_live_02/) | [CSV](captures/CX_4120_12V_PGA1_live_02/waveforms.csv) · [Metadata](captures/CX_4120_12V_PGA1_live_02/waveform_metadata.json) | [Settings](captures/CX_4120_12V_PGA1_live_02/settings.json) · [Registers CSV](captures/CX_4120_12V_PGA1_live_02/registers.csv) · [Registers JSON](captures/CX_4120_12V_PGA1_live_02/registers.json) | [Run](captures/CX_4120_12V_PGA1_live_02/run.json) · [Reference](captures/CX_4120_12V_PGA1_live_02/reference.json) |
| [DAT01A_CAL_AC1_only_live_01](captures/DAT01A_CAL_AC1_only_live_01/) | [CSV](captures/DAT01A_CAL_AC1_only_live_01/waveforms.csv) · [Metadata](captures/DAT01A_CAL_AC1_only_live_01/waveform_metadata.json) | [Settings](captures/DAT01A_CAL_AC1_only_live_01/settings.json) · [Registers CSV](captures/DAT01A_CAL_AC1_only_live_01/registers.csv) · [Registers JSON](captures/DAT01A_CAL_AC1_only_live_01/registers.json) | [Run](captures/DAT01A_CAL_AC1_only_live_01/run.json) · [Reference](captures/DAT01A_CAL_AC1_only_live_01/reference.json) |
| [DAT01A_CAL_PGA2_live_03](captures/DAT01A_CAL_PGA2_live_03/) | [CSV](captures/DAT01A_CAL_PGA2_live_03/waveforms.csv) · [Metadata](captures/DAT01A_CAL_PGA2_live_03/waveform_metadata.json) | [Settings](captures/DAT01A_CAL_PGA2_live_03/settings.json) · [Registers CSV](captures/DAT01A_CAL_PGA2_live_03/registers.csv) · [Registers JSON](captures/DAT01A_CAL_PGA2_live_03/registers.json) | [Run](captures/DAT01A_CAL_PGA2_live_03/run.json) · [Reference](captures/DAT01A_CAL_PGA2_live_03/reference.json) |
| [DAT01A_CAL_live_01](captures/DAT01A_CAL_live_01/) | [CSV](captures/DAT01A_CAL_live_01/waveforms.csv) · [Metadata](captures/DAT01A_CAL_live_01/waveform_metadata.json) | [Registers CSV](captures/DAT01A_CAL_live_01/registers.csv) · [Registers JSON](captures/DAT01A_CAL_live_01/registers.json) | [Run](captures/DAT01A_CAL_live_01/run.json) · [Reference](captures/DAT01A_CAL_live_01/reference.json) |
| [DAT01A_CAL_live_02](captures/DAT01A_CAL_live_02/) | [CSV](captures/DAT01A_CAL_live_02/waveforms.csv) · [Metadata](captures/DAT01A_CAL_live_02/waveform_metadata.json) | [Settings](captures/DAT01A_CAL_live_02/settings.json) · [Registers CSV](captures/DAT01A_CAL_live_02/registers.csv) · [Registers JSON](captures/DAT01A_CAL_live_02/registers.json) | [Run](captures/DAT01A_CAL_live_02/run.json) · [Reference](captures/DAT01A_CAL_live_02/reference.json) |
| [DAT01A_CAL_live_03](captures/DAT01A_CAL_live_03/) | [CSV](captures/DAT01A_CAL_live_03/waveforms.csv) · [Metadata](captures/DAT01A_CAL_live_03/waveform_metadata.json) | [Settings](captures/DAT01A_CAL_live_03/settings.json) · [Registers CSV](captures/DAT01A_CAL_live_03/registers.csv) · [Registers JSON](captures/DAT01A_CAL_live_03/registers.json) | [Run](captures/DAT01A_CAL_live_03/run.json) · [Reference](captures/DAT01A_CAL_live_03/reference.json) |
| [DAT01A_CAL_shared_restored_live_01](captures/DAT01A_CAL_shared_restored_live_01/) | [CSV](captures/DAT01A_CAL_shared_restored_live_01/waveforms.csv) · [Metadata](captures/DAT01A_CAL_shared_restored_live_01/waveform_metadata.json) | [Settings](captures/DAT01A_CAL_shared_restored_live_01/settings.json) · [Registers CSV](captures/DAT01A_CAL_shared_restored_live_01/registers.csv) · [Registers JSON](captures/DAT01A_CAL_shared_restored_live_01/registers.json) | [Run](captures/DAT01A_CAL_shared_restored_live_01/run.json) · [Reference](captures/DAT01A_CAL_shared_restored_live_01/reference.json) |
| [DAT01A_SWITCHED_6V_PGA2_live_01](captures/DAT01A_SWITCHED_6V_PGA2_live_01/) | [CSV](captures/DAT01A_SWITCHED_6V_PGA2_live_01/waveforms.csv) · [Metadata](captures/DAT01A_SWITCHED_6V_PGA2_live_01/waveform_metadata.json) | [Settings](captures/DAT01A_SWITCHED_6V_PGA2_live_01/settings.json) · [Registers CSV](captures/DAT01A_SWITCHED_6V_PGA2_live_01/registers.csv) · [Registers JSON](captures/DAT01A_SWITCHED_6V_PGA2_live_01/registers.json) | [Run](captures/DAT01A_SWITCHED_6V_PGA2_live_01/run.json) · [Reference](captures/DAT01A_SWITCHED_6V_PGA2_live_01/reference.json) · [Correction](captures/DAT01A_SWITCHED_6V_PGA2_live_01/transformer_annotation.json) |
| [DAT01A_SWITCHED_6V_PGA4_live_01](captures/DAT01A_SWITCHED_6V_PGA4_live_01/) | [CSV](captures/DAT01A_SWITCHED_6V_PGA4_live_01/waveforms.csv) · [Metadata](captures/DAT01A_SWITCHED_6V_PGA4_live_01/waveform_metadata.json) | [Settings](captures/DAT01A_SWITCHED_6V_PGA4_live_01/settings.json) · [Registers CSV](captures/DAT01A_SWITCHED_6V_PGA4_live_01/registers.csv) · [Registers JSON](captures/DAT01A_SWITCHED_6V_PGA4_live_01/registers.json) | [Run](captures/DAT01A_SWITCHED_6V_PGA4_live_01/run.json) · [Reference](captures/DAT01A_SWITCHED_6V_PGA4_live_01/reference.json) · [Correction](captures/DAT01A_SWITCHED_6V_PGA4_live_01/transformer_annotation.json) |
| [DAT01A_SWITCHED_live_02](captures/DAT01A_SWITCHED_live_02/) | [CSV](captures/DAT01A_SWITCHED_live_02/waveforms.csv) · [Metadata](captures/DAT01A_SWITCHED_live_02/waveform_metadata.json) | [Settings](captures/DAT01A_SWITCHED_live_02/settings.json) · [Registers CSV](captures/DAT01A_SWITCHED_live_02/registers.csv) · [Registers JSON](captures/DAT01A_SWITCHED_live_02/registers.json) | [Run](captures/DAT01A_SWITCHED_live_02/run.json) · [Reference](captures/DAT01A_SWITCHED_live_02/reference.json) |
| [DAT01A_SWITCH_OFF_PGA1_RAW_01](captures/DAT01A_SWITCH_OFF_PGA1_RAW_01/) | [CSV](captures/DAT01A_SWITCH_OFF_PGA1_RAW_01/waveforms.csv) · [Metadata](captures/DAT01A_SWITCH_OFF_PGA1_RAW_01/waveform_metadata.json) | [Registers CSV](captures/DAT01A_SWITCH_OFF_PGA1_RAW_01/registers.csv) · [Registers JSON](captures/DAT01A_SWITCH_OFF_PGA1_RAW_01/registers.json) | [Diagnostic](captures/DAT01A_SWITCH_OFF_PGA1_RAW_01/diagnostic.json) |
| [DAT01A_SWITCH_OFF_PGA4_RAW_01](captures/DAT01A_SWITCH_OFF_PGA4_RAW_01/) | [CSV](captures/DAT01A_SWITCH_OFF_PGA4_RAW_01/waveforms.csv) · [Metadata](captures/DAT01A_SWITCH_OFF_PGA4_RAW_01/waveform_metadata.json) | [Registers CSV](captures/DAT01A_SWITCH_OFF_PGA4_RAW_01/registers.csv) · [Registers JSON](captures/DAT01A_SWITCH_OFF_PGA4_RAW_01/registers.json) | [Diagnostic](captures/DAT01A_SWITCH_OFF_PGA4_RAW_01/diagnostic.json) |
| [FUSEBOX_ABTR_12V_PGA1_live_02](captures/FUSEBOX_ABTR_12V_PGA1_live_02/) | [CSV](captures/FUSEBOX_ABTR_12V_PGA1_live_02/waveforms.csv) · [Metadata](captures/FUSEBOX_ABTR_12V_PGA1_live_02/waveform_metadata.json) | [Settings](captures/FUSEBOX_ABTR_12V_PGA1_live_02/settings.json) · [Registers CSV](captures/FUSEBOX_ABTR_12V_PGA1_live_02/registers.csv) · [Registers JSON](captures/FUSEBOX_ABTR_12V_PGA1_live_02/registers.json) | [Run](captures/FUSEBOX_ABTR_12V_PGA1_live_02/run.json) · [Reference](captures/FUSEBOX_ABTR_12V_PGA1_live_02/reference.json) |
| [FUSEBOX_ABTR_8V_PGA1_live_02](captures/FUSEBOX_ABTR_8V_PGA1_live_02/) | [CSV](captures/FUSEBOX_ABTR_8V_PGA1_live_02/waveforms.csv) · [Metadata](captures/FUSEBOX_ABTR_8V_PGA1_live_02/waveform_metadata.json) | [Settings](captures/FUSEBOX_ABTR_8V_PGA1_live_02/settings.json) · [Registers CSV](captures/FUSEBOX_ABTR_8V_PGA1_live_02/registers.csv) · [Registers JSON](captures/FUSEBOX_ABTR_8V_PGA1_live_02/registers.json) | [Run](captures/FUSEBOX_ABTR_8V_PGA1_live_02/run.json) · [Reference](captures/FUSEBOX_ABTR_8V_PGA1_live_02/reference.json) |
| [NO_AC_INPUT_PGA1_RAW_01](captures/NO_AC_INPUT_PGA1_RAW_01/) | [CSV](captures/NO_AC_INPUT_PGA1_RAW_01/waveforms.csv) · [Metadata](captures/NO_AC_INPUT_PGA1_RAW_01/waveform_metadata.json) | [Registers CSV](captures/NO_AC_INPUT_PGA1_RAW_01/registers.csv) · [Registers JSON](captures/NO_AC_INPUT_PGA1_RAW_01/registers.json) | [Diagnostic](captures/NO_AC_INPUT_PGA1_RAW_01/diagnostic.json) |
| [NO_AC_INPUT_PGA4_RAW_01](captures/NO_AC_INPUT_PGA4_RAW_01/) | [CSV](captures/NO_AC_INPUT_PGA4_RAW_01/waveforms.csv) · [Metadata](captures/NO_AC_INPUT_PGA4_RAW_01/waveform_metadata.json) | [Registers CSV](captures/NO_AC_INPUT_PGA4_RAW_01/registers.csv) · [Registers JSON](captures/NO_AC_INPUT_PGA4_RAW_01/registers.json) | [Diagnostic](captures/NO_AC_INPUT_PGA4_RAW_01/diagnostic.json) |
| [UNBRANDED_12V_60mA_PGA1_live_02](captures/UNBRANDED_12V_60mA_PGA1_live_02/) | [CSV](captures/UNBRANDED_12V_60mA_PGA1_live_02/waveforms.csv) · [Metadata](captures/UNBRANDED_12V_60mA_PGA1_live_02/waveform_metadata.json) | [Settings](captures/UNBRANDED_12V_60mA_PGA1_live_02/settings.json) · [Registers CSV](captures/UNBRANDED_12V_60mA_PGA1_live_02/registers.csv) · [Registers JSON](captures/UNBRANDED_12V_60mA_PGA1_live_02/registers.json) | [Run](captures/UNBRANDED_12V_60mA_PGA1_live_02/run.json) · [Reference](captures/UNBRANDED_12V_60mA_PGA1_live_02/reference.json) |
| [WENZHOU_12V_1VA_PGA1_fixed_01](captures/WENZHOU_12V_1VA_PGA1_fixed_01/) | [CSV](captures/WENZHOU_12V_1VA_PGA1_fixed_01/waveforms.csv) · [Metadata](captures/WENZHOU_12V_1VA_PGA1_fixed_01/waveform_metadata.json) | [Settings](captures/WENZHOU_12V_1VA_PGA1_fixed_01/settings.json) · [Registers CSV](captures/WENZHOU_12V_1VA_PGA1_fixed_01/registers.csv) · [Registers JSON](captures/WENZHOU_12V_1VA_PGA1_fixed_01/registers.json) | [Run](captures/WENZHOU_12V_1VA_PGA1_fixed_01/run.json) · [Reference](captures/WENZHOU_12V_1VA_PGA1_fixed_01/reference.json) |
| [WENZHOU_12V_2VA_PGA1_fixed_01](captures/WENZHOU_12V_2VA_PGA1_fixed_01/) | [CSV](captures/WENZHOU_12V_2VA_PGA1_fixed_01/waveforms.csv) · [Metadata](captures/WENZHOU_12V_2VA_PGA1_fixed_01/waveform_metadata.json) | [Settings](captures/WENZHOU_12V_2VA_PGA1_fixed_01/settings.json) · [Registers CSV](captures/WENZHOU_12V_2VA_PGA1_fixed_01/registers.csv) · [Registers JSON](captures/WENZHOU_12V_2VA_PGA1_fixed_01/registers.json) | [Run](captures/WENZHOU_12V_2VA_PGA1_fixed_01/run.json) · [Reference](captures/WENZHOU_12V_2VA_PGA1_fixed_01/reference.json) |
| [ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01](captures/ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01/) | [CSV](captures/ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01/waveforms.csv) · [Metadata](captures/ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01/waveform_metadata.json) | [Registers CSV](captures/ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01/registers.csv) · [Registers JSON](captures/ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01/registers.json) | [Diagnostic](captures/ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01/diagnostic.json) · [Correction](captures/ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01/transformer_annotation.json) |

## Contribute your own results

If you would like to share your transformer results for possible inclusion, contact [DitroniX](https://ditronix.net). Include the make/model, tap, measured off-load voltage, board revision, sharing arrangement, PGA, correction settings, reference method, software versions and waveform files. I review contributions before including them in the analysis.

DitroniX.net
