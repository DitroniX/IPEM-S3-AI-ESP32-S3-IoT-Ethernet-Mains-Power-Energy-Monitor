# TinyML Power Analysis versions

## 0.1.0-dev.4

- Optional voltage-controlled current display squelch, enabled by default, with persistent `mute current on/off` setting.
- Web raw-current view switch and OLED `m` indicator; raw current/model features remain unchanged.
- Snapshots include displayed current, configuration and selected-channel mute status.

## 0.1.0-dev.3

- User-adjustable 10 V display cutoff, applied after gain/scaling, with persistent `threshold voltage` command and `voltage_above_threshold` software flag.
- Raw voltage and model inputs retained; current remains independent. API snapshots include raw and displayed voltages.
- Web/OLED presentation uses the same setting; trend history resets after a threshold, phase or board restart change.
- Full ATM90E36A name in the dashboard subtitle and linked practical/integration/results guides.

## 0.1.0-dev.2

- Check every register read against LastSPIData (0x0F); retain mismatch/retry counters and raw RMS register words in serial/API snapshots.
- Preserve raw measurement data and no-voltage inference qualification. The trained model and calibration settings are unchanged.
- Clarify dashboard wording: Real ATM90E36A measurements.

## 0.1.0-dev.1

- First development build: three-channel E36 RMS polling, selected-channel windows, optional OLED and local W5500 Ethernet dashboard.
- Real TFLM FullyConnected/Softmax classifier with an untrained default; PC recording/training tools and settings binding.
- Retains existing E36 calibration. No DMA, automatic analogue gain selection, E36 reset or energy-register reads.
- Separate host/physical records: inputs-off, voltage-only, idle and running deployed-state checks passed.
- Eighteen training and eighteen held-out windows; model and threshold both recognise all held-out windows in this one-load bench test.
- Three additional guides, unique illustrations, recorded settings/data and metadata-cleared documentary photographs.

DitroniX.net
