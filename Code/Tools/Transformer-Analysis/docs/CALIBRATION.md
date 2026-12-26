# Voltage calibration — calculation and copyable registers

The fixed-reference mode is a manual-input **voltage calibration helper**. Enter the mains RMS voltage measured by a suitable DMM. The firmware adjusts the selected digital voltage gain registers to match that reference at the test point. It does not reduce the physical input voltage or automatically select the analogue PGA.

## How the new code is calculated

The firmware averages eight meter readings, spaced 400 ms apart. In live-reference mode it also averages the corresponding reference readings.

```text
adjustment factor = reference RMS voltage / measured RMS voltage
candidate Ugain   = current Ugain × adjustment factor
new Ugain         = floor(candidate Ugain + 0.5)
```

For example, if the current code is **40000**, the meter reads **200 V** and the reference is **240 V**, the adjustment factor is **1.2**. The proposed code is **48000**, or **0xBB80**. This is an arithmetic example, not a setting for a particular board.

- The calculation runs independently for each selected voltage channel.
- The code rejects invalid/non-positive readings and candidate codes outside **1–65535**. It does not silently clamp an out-of-range result.
- The firmware writes the complete protected adjustment block and its checksum, checks the result, waits one second, and starts a fresh averaging window.
- It stops when every selected channel is within **0.1%** of the chosen reference, or aborts at its retry/update/time limits: at most three gain updates, three live-window quality retries and 30 seconds.
- Fixed-reference windows require stable meter readings. Live windows check measurement/reference tracking. The range/mean threshold is **0.5%**; it is not an uncertainty estimate.
- Once complete, gains remain fixed. This is not a servo that continuously forces a varying mains supply to nominal voltage.

## Which values go into which registers?

| Setting | ATM90E36A register | Address | What to copy |
|---|---|---|---|
| Analogue voltage PGA | `MMode1` | `0x0034` | The **complete word printed for this run**, preserving its other fields. |
| V1 digital correction | `UgainA` | `0x0061` | The printed 16-bit code, in decimal or hex as your firmware expects. |
| V2 digital correction | `UgainB` | `0x0065` | The independently calculated V2 code, if that channel is selected. |
| V3 digital correction | `UgainC` | `0x0069` | The independently calculated V3 code, if that channel is selected. |

**PGA** is analogue amplification inside the metering IC. A higher gain can suit a lower signal but reduces the available analogue input range. It is selected explicitly, not automatically.

| Voltage PGA | Two-bit field code | All three voltage fields, with other fields zero |
|---|---|---|
| 1× | `00` | `0x0000` |
| 2× | `01` | `0x1500` |
| 4× | `10` | `0x2A00` |

The V1/V2/V3 fields occupy bits **9:8 / 11:10 / 13:12** of `MMode1`. The complete word can differ when current-PGA or other fields are present. **Do not write the number `2` into MMode1 to select 2×.** Use the actual printed word and the initialization/register API of the target firmware.

## What the reported multipliers mean

- **`PGA_multiplier`:** the selected analogue gain, 1×/2×/4×.
- **`digital_vs_default`:** final Ugain ÷ **52800 (`0xCE40`)**, the documented default digital coefficient.
- **`digital_from_start`:** final Ugain ÷ the code at the start of this calibration attempt. This is the total digital correction applied during that attempt.
- **`check_reference_over_measured`:** the reference/reading ratio in the final verification window. It should be close to 1 after convergence. It is not an additional coefficient to apply on top of Ugain.

For example, a gain change that corrects 200 V to 240 V has already applied a factor of 1.2. Multiplying the corrected result by 1.2 again gives **288 V**, 20% too high. Any software power/energy calculation using the wrongly scaled voltage can also be affected.

The ratios describe the gain calculation. They are **not extra register values**. Do not apply a ratio again after copying the final Ugain code, or the correction will be counted twice.

## Use the result in another firmware

1. Record the transformer, tap, measured input, reference voltage, board revision and selected channels with the values.
2. Find that firmware's voltage PGA and digital gain configuration. Map `MMode1` and `UgainA/B/C` to its own settings/API; names and formats differ between projects.
3. Preserve unrelated register fields and use the required configuration unlock, complete-block write and checksum handling. This utility's controller demonstrates those transactions.
4. Verify the reading again after installing the target firmware. Another board, divider, transformer, tap or PGA can need different coefficients.

The firmware prints `TC_CAL_RESULT` and the clearer `TC_CAL_REGISTER` records **before restoration**. Those are the calibrated values to retain. A subsequent restoration snapshot contains the original configuration, which is intentionally different. Settings are volatile; successful calibration does not persist them to flash.

A matched reading at one test point is not certified absolute accuracy. Gain calibration does not remove waveform distortion or establish phase, power or energy accuracy.

[Utility instructions and example output](../README.md#example-calibration-output) · [Measured analysis](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) · [Sample data and settings](../../../../Documents/AC-Mains-Transformer-Analysis/README.md)

DitroniX.net
