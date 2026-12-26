# BLOCK VB 0,35/1/12 - secondary DMM off

I retain this diagnostic as a comparison, with its limitations kept alongside the samples.

[Full analysis and results](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis#results-block) · [All samples](../../README.md)

## Test conditions

- Original capture ID: `BLOCK_VB035112_NO_SECONDARY_DMM_PGA1_DIAGNOSTIC_01`.
- Analogue voltage PGA: **1x**.
- Reference method: **Diagnostic: no automatic mains calibration**.
- No separate secondary-voltage measurement is available for this capture; see its diagnostic condition.
- Nominal tap marking: **12 V**; separate from measured off-load voltage.
- Saved digital correction codes, Ugain A / B / C: **39638 / 39909 / 39898**. These are not analogue PGA multipliers.
- Board uses USB power with the AC-to-rectifier feed disconnected. Sharing links remain fitted except where the capture name explicitly identifies the AC1-only test.

**Not recommended for this tested off-load sensing application.** High distortion and off-load heating remain observations. Approximately 40 C is my estimate, not an instrumented thermal result. The unmatched DMM-connected/disconnected captures do not establish meter causation.

## This capture

![Waveform and harmonic estimate or residual spectrum for this capture](capture-waveform.png)

![Recorded voltage channels](capture-channels.png)

## Comparison shown in the analysis

![Related comparison from the results page](results-comparison.png)

This is the related group comparison from the analysis. It may overlay other captures; use the legend and the capture ID above to distinguish the conditions. Supplementary repeats are retained as evidence even where they are not individual traces in that group plot.

## Files and interpretation

- [Raw samples](waveforms.csv) and [capture format/timing](waveform_metadata.json).
- [Register snapshot](registers.json) and [register table](registers.csv).
- [Original serial transcript](serial.log). Captured samples/settings/logs remain unchanged.
- Plot counts and nominal timing are not independently calibrated volts. THD(2–15), where applicable, describes the recorded sensing path; it is not a voltage-error percentage.
- Use the [offline replay instructions](../../README.md#reproduce-the-plots-without-a-board) to regenerate views without connecting hardware.

DitroniX.net
