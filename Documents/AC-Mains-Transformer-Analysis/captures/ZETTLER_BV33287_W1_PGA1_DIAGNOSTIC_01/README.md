# EBERLE BV33287 — OUT OF RANGE

I retain this diagnostic as a comparison, with its limitations kept alongside the samples.

[Full analysis and results](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis#results-eberle) · [All samples](../../README.md)

## Test conditions

- Original capture ID: `ZETTLER_BV33287_W1_PGA1_DIAGNOSTIC_01`.
- Analogue voltage PGA: **1x**.
- Reference method: **Diagnostic: no automatic mains calibration**.
- Measured off-load RMS at the input: **22.4 V**.
- Nominal tap marking: **14 V section**; separate from measured off-load voltage.
- Saved digital correction codes, Ugain A / B / C: **39638 / 39909 / 39898**. These are not analogue PGA multipliers.
- Board uses USB power with the AC-to-rectifier feed disconnected. Sharing links remain fitted except where the capture name explicitly identifies the AC1-only test.

**OUT OF RANGE:** 22.4 V is not an approved normal operating point. There is no automatic calibration. Original filenames/annotations retain the earlier Zettler identification; the photographed label identifies EBERLE.

## This capture

![Waveform and harmonic estimate or residual spectrum for this capture](capture-waveform.png)

![Recorded voltage channels](capture-channels.png)

For EBERLE, the waveform illustration above is the corrected results-page comparison, including other labelled captures; the channel view is this capture.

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
