# TinyML Power Analysis — recorded bench data

We test **one known resistive load** on the IPEM S3-AI: two BR200W360 360-ohm resistors in parallel, nominally 180 ohms. This folder keeps the data and settings behind the practical guide and the trained bench model.

[Practical guide](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current) · [Test summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary) · [Firmware and tools](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Power-Analysis/)

## The four recordings

| Recording | Clean windows | Mean voltage (V RMS) | Mean current (A RMS) |
| --- | --- | --- | --- |
| [Training: idle](records/train-idle-02/) | 9 | 242.570 | 0.008080 |
| [Training: running](records/train-running-01/) | 9 | 242.088 | 1.369917 |
| [Evaluation: idle](records/eval-idle-01/) | 9 | 241.879 | 0.008079 |
| [Evaluation: running](records/eval-running-01/) | 9 | 240.964 | 1.364078 |

![Recorded feature windows](plots/window-features.png)

Each point represents a complete eight-poll window. The measurements are RMS values read over SPI, not raw DMA samples. The extra gaps separate recording sessions; the horizontal layout does not imply uninterrupted acquisition between them.

## What the results establish

- The model fits 18 training windows, then recognises all 18 held-out windows in this limited bench evaluation: nine idle and nine running.
- A simple current threshold also recognises all 18. This test demonstrates the workflow; it does not establish an advantage over a threshold for this load.
- The deployed model on the actual board also reports the expected Idle and Running states.
- The model file is 796 bytes. TFLM uses 624 bytes of an 8192-byte reserved arena in this build.
- Observed model-operation timing is 127-138 microseconds in the recorded deployment checks. It excludes the four-second observation window and I/O.
- These results do not prove general appliance recognition, precision calibration or electrical protection.

## Reproduce the plots and model

The [model report](model_report.json) retains recording hashes, transforms, class centres, held-out counts and the threshold comparison. The [deployment validation](VALIDATION.json) identifies the actual model and firmware hashes.

To reproduce the plot, install Python and the optional plotting dependency, then run:

```powershell
py -m pip install -r requirements-plot.txt
py plot_results.py
```

Use `python3` on macOS where appropriate. Follow the [PC training instructions](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Power-Analysis/#record-and-train-a-model) with the four feature CSV files to reproduce the model. Keep each capture manifest beside its CSV.

[Download the data/settings/plotting ZIP](IPEM-S3AI-TinyML-Power-Analysis-Data.zip). It contains the records, settings, model report and plot reproduction files. Photographs are separate page assets and are not needed to reproduce the model or plots.

## Measurement settings

The configuration is bound by settings identifier **6179cc44**. Voltage multiplier is 1.0. Current multiplier is 4.4666667, transferring the same-hardware bring-up scaling while keeping analogue PGA and current digital PGA at 1x. [The transfer record](CURRENT_SCALING_TRANSFER.json) retains all factors and actual register values.

The manual DMM reference is 242.7 V during the voltage-only check. Mains varies over the session; this is not a continuous USB DMM reference. Current scaling is a documented transfer, not independent precision calibration. Derived RMS voltage × current is apparent power in VA.

## User display setting

The example uses an adjustable 10 V voltage cutoff after gain/scaling. The [configuration check](DISPLAY_THRESHOLD_VALIDATION.json) records raw and displayed values, the optional current display squelch and persistence after restart. The original recordings and learned features retain their raw values.

## User display setting

The example uses an adjustable 10 V voltage cutoff after gain/scaling. The [configuration check](DISPLAY_THRESHOLD_VALIDATION.json) records raw and displayed values, independent current and persistence after restart. The original recordings and learned features retain their raw values.

## Photographic record

- [Setup before model training](images/IPEM-S3AI-TinyML-Setup-Before-Training.jpg).
- [Voltage-only acquisition, untrained model](images/IPEM-S3AI-TinyML-Voltage-Only-OLED.jpg).
- [Inputs-off baseline](images/IPEM-S3AI-TinyML-No-Input-OLED.jpg).
- [Live trained-model web capture](images/IPEM-S3AI-TinyML-Power-Analysis-Web-Dashboard.png).

The photographs retain the actual readings and states, including Not trained and No mains reference where photographed. Documentation copies have privacy metadata removed without altering decoded pixels. The generatively retouched board image is excluded because it changes fine physical lettering.

DitroniX.net
