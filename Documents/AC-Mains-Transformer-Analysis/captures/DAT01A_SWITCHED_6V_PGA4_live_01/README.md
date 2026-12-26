# DAT01A SWITCHED — corrected 4 V tap

I compare this transformer/tap with the other recorded sensing arrangements.

[Full analysis and results](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis#results-dat4) · [All samples](../../README.md)

## Test conditions

- Original capture ID: `DAT01A_SWITCHED_6V_PGA4_live_01`.
- Analogue voltage PGA: **4x**.
- Reference method: **Live OWON mains reference**.
- Measured off-load RMS at the input: **6.3 V**.
- Nominal tap marking: **4 V**; separate from measured off-load voltage.
- Saved digital correction codes, Ugain A / B / C: **29999 / 30237 / 30224**. These are not analogue PGA multipliers.
- Observed firmware version(s): `0.1.4-wip.1`.
- Recorded PC-tool version: `0.1.4-wip.1`.
- Board uses USB power with the AC-to-rectifier feed disconnected. Sharing links remain fitted except where the capture name explicitly identifies the AC1-only test.

The original `6V` filename records the initial description. The corrected tap is **4 V**, with **6.3 V measured output**; captured records are not rewritten.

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
