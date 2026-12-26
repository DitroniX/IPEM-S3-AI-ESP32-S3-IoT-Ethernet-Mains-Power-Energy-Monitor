# DAT01A CAL baseline

I use this supplementary capture to compare repeated measurements or input/gain configurations.

[Full analysis and results](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis#results-cal) · [All samples](../../README.md)

## Test conditions

- Original capture ID: `DAT01A_CAL_shared_restored_live_01`.
- Analogue voltage PGA: **1x**.
- Reference method: **Live OWON mains reference**.
- Measured off-load RMS at the input: **18.6 V**.
- Nominal tap marking: **12 V**; separate from measured off-load voltage.
- Saved digital correction codes, Ugain A / B / C: **39638 / 39909 / 39898**. These are not analogue PGA multipliers.
- Observed firmware version(s): `0.1.4-wip.1`.
- Recorded PC-tool version: `0.1.4-wip.1`.
- Board uses USB power with the AC-to-rectifier feed disconnected. Sharing links remain fitted except where the capture name explicitly identifies the AC1-only test.

## This capture

![Waveform and harmonic estimate or residual spectrum for this capture](capture-waveform.png)

![Recorded voltage channels](capture-channels.png)

## Comparison shown in the analysis

![Related comparison from the results page](results-comparison.png)

This is the related group comparison from the analysis. It may overlay other captures; use the legend and the capture ID above to distinguish the conditions. Supplementary repeats are retained as evidence even where they are not individual traces in that group plot.

## Files and interpretation

- [Raw samples](waveforms.csv) and [capture format/timing](waveform_metadata.json).
- [Register snapshot](registers.json) and [register table](registers.csv).
- [Decoded settings and calibration windows](settings.json).
- [Saved reference data](reference.json). Fixed values are not evidence of mains stability.
- [Original serial transcript](serial.log). Captured samples/settings/logs remain unchanged.
- Plot counts and nominal timing are not independently calibrated volts. THD(2–15), where applicable, describes the recorded sensing path; it is not a voltage-error percentage.
- Use the [offline replay instructions](../../README.md#reproduce-the-plots-without-a-board) to regenerate views without connecting hardware.

DitroniX.net
