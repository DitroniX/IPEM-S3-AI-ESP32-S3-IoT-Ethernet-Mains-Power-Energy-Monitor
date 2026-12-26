# Understanding TinyML Power Analysis output

USB serial runs at 115200 baud. `TP_DATA` is followed by a JSON measurement/model snapshot. The Ethernet page reads the same snapshot; the OLED shows a compact version.

| Field | Meaning |
| --- | --- |
| `voltage`, `current` | Three measured RMS channels after E36 register decoding and the displayed software multiplier. |
| `valid` | Register acquisition succeeded and the reading is fresh. It is not a calibration-accuracy verdict. |
| `voltage_present` | Selected voltage lies between 50 and 300 configured volts and measured frequency is 45-65 Hz. A plausibility check for this mains demonstration. |
| `frequency` | E36 frequency; unavailable when the voltage-reference check fails. |
| `apparent_va` | Derived selected-channel V RMS multiplied by A RMS. Not active power in watts. |
| `settings_id` | Change-detection identifier for gains, multipliers and channel selection. Not a security hash. |
| `feature_id` | Identifier of the last complete non-overlapping window. Repeated snapshots can contain the same feature. |
| `mean_voltage`, `mean_current`, `current_cv` | Three model features from that window. |
| `score_idle`, `score_running` | Relative Softmax outputs. Not calibrated confidence probabilities. `null` until inference is available. |
| `inference_us` | Time of the actual TFLM invocation and feature transformation. Excludes network/display work; not total application latency. |
| `calibration_verified` | Remains false in this development version. A software voltage reference alone does not validate the complete meter. |

## States

- **No valid data:** failed or stale acquisition. Do not use the old values as current readings.
- **No mains reference:** absent/out-of-range selected voltage or implausible frequency; no inference.
- **Not trained:** the template is installed. Record labelled examples before expecting a prediction.
- **Settings changed:** the installed model does not match the current measurement configuration.
- **Collecting window:** waiting for enough consecutive valid observations.
- **Idle / Running:** the learned comparison favours that recorded state and passes this example's distance checks.
- **Unknown:** a valid window does not pass those checks. This is useful information, not automatically a firmware error.
- **Model / Inference error:** runtime execution or model allocation failed; inspect serial output.

The heartbeat shows the main loop is alive. RGB is a brief sampling/result cue; it does not prove calibration or an electrical safety condition. The display's IP address is the local Ethernet dashboard address.

At a load change, one window may contain both states. It can show Unknown or retain the previous window's result until a complete new window is available. Allow about four seconds for a settled-state decision; the microsecond inference figure is not the decision-update interval.

## Recorded board result

Selected fields from an actual deployed-model Running snapshot:

```json
{"voltage":[240.1123,240.1914,240.4454],"current":[1.3616,0.0081,0.0081],"apparent_va":326.94,"model_state":"Running","score_idle":0.0,"score_running":1.0,"inference_us":138}
```

The currents include the documented 4.4666667 multiplier. I2/I3 show the retained unloaded baseline; no noise-floor subtraction makes those values zero. The class scores do not mean 100% calibrated confidence.

[Actual recordings and settings](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/) retain the complete snapshots, model report and feature files. Synthetic model fixtures are separately labelled and are not recorded electricity measurements.

## Voltage threshold and current direction

`threshold voltage 10` sets the user display cutoff in final inferred mains RMS volts. `threshold voltage 0` disables it. Values below the setting display as zero on the OLED/web page; raw current is independent.

`mute current on` enables the current display squelch: displayed current is muted where displayed voltage is zero. `mute current off` restores independent current display. The setting persists; the OLED uses `m` for muted current. The web **Show raw current** checkbox bypasses the squelch in that browser only.

Raw `current` remains available alongside `display_current`, `mute_current_at_zero_voltage` and `current_display_muted`. Muting does not change calibration or model features and is not proof of zero physical current.

The API preserves `voltage` and adds `display_voltage`, `display_voltage_cutoff_v` and `voltage_above_threshold`. The flag is true only when fresh selected-channel voltage is strictly above the setting. It is separate from TinyML's mains-reference qualification.

RMS current is a non-negative magnitude in either power-flow direction. Import/export needs signed active power; this example's apparent power in VA does not establish direction.

## Related TinyML pages

[Firmware and training instructions](../README.md) · [E36 Integration](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-E36-Integration) · [Test Summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary) · [Recorded results](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/)

DitroniX.net
