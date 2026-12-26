# Understanding the TinyML output

Start with the [installation and command walkthrough](../README.md). These examples use version **0.1.4** and the included pre-trained int8 sine model.

**The primary results below are from the physical IPEM S3-AI, USB-powered on COM11 with sensing inputs disconnected.** Separate host results are also included. Both run the real TensorFlow Lite Micro interpreter and model; `sin()` is calculated separately for comparison.

## Read this first: what does `predict 1.57` mean?

There are two parts to the command:

- **`predict`** tells the board to run the model once.
- **`1.57`** supplies an angle in **radians**. It is approximately **90 degrees**, or a quarter of a circle.

The model's task is to estimate the **sine** of that angle. Sine is a mathematical function that rises and falls across a repeating cycle. You do not need to know trigonometry to try this lesson; the firmware prints the normal mathematical answer beside the prediction.

| Position in a cycle | Angle in degrees | Approximate radians | Mathematical sine |
|---|---|---|---|
| Start | 0 | 0 | 0 |
| Quarter cycle | 90 | 1.5708 | 1 |
| Half cycle | 180 | 3.1416 | 0 |
| Three-quarter cycle | 270 | 4.7124 | -1 |
| Complete cycle | 360 | 6.2832 | 0 |

These are rounded reference values, not a table of model predictions. Use `predict 6.283185` rather than the rounded `6.2832`, which is outside the accepted range.

**The number is not a voltage or a current.** No voltage/current input is read in this example.

For `predict 1.57`, the board's model returns approximately **1.042**. The maths answer is approximately **1.000**. The absolute difference is approximately **0.042**. This is how the example makes model approximation error visible.

### Why choose 90 degrees rather than 120 degrees?

We choose 90 degrees because its mathematical sine is `1`, an easy result to recognise when checking the model.

**Three-phase signals are 120 degrees apart:** 360 degrees divided by three. Their relative phase positions can be written as 0, 120 and 240 degrees. That relationship is unchanged. The 90-degree test here is simply one point on a mathematical sine cycle; it is not a phase setting, a three-phase simulation or a measurement from any ATM90E36A channel.

## Startup information

The numerical output goes over **USB serial to the computer's serial monitor**, at **115200 baud** on the detected board port. On this bench that port is COM11. The board does not automatically save a history to flash or create a file; the downloadable logs/CSV were recorded on the computer.

The RGB gives a brief status cue, while the serial text contains the numbers. Version 0.1.4 also detects a supported optional OLED and shows the last result there.

For this demonstration, the optional user display panel is plugged into the IPEM S3-AI expansion port. Its OLED responds at 0x3C on SDA GPIO8/SCL GPIO9, with the SSD1306 128x32 configuration. It displays In (input angle), ML (prediction), Ref (mathematical reference), Err (absolute error), invocation microseconds and a result/status line.

![Physical TinyML demonstration showing the optional user display panel connected to the IPEM S3-AI expansion port](../examples/IPEM-S3AI-TinyML-OLED-Demonstration.jpg)

### Does `Err:0.042` mean something has failed?

**No. Here, error means the numerical difference between the model prediction and the mathematical reference.** The OLED's `Result ready` message confirms the prediction completed successfully.

```text
Model prediction:       1.042060
Mathematical reference: 0.999998
Absolute difference:   0.042062
OLED rounds this to:   0.042
```

The difference is shown as zero or a positive number, without a minus sign. Zero would mean an exact match for that test input; a smaller value means a closer approximation. A small trained model and 8-bit rounding can produce a difference like this.

It is not a hardware error code, a failed reading, 0.042 volts/amps or a THD value. The firmware reports invalid commands or an execution failure separately with `ERROR:` and a red RGB cue. A successful prediction can have a nonzero numerical difference and still complete normally.

```text
IPEM TinyML Sine 0.1.4 starting
IPEM TinyML Sine 0.1.4 | TensorFlow Lite Micro
heartbeat=enabled pin=GPIO2 active_low pulse_ms=100 period_ms=2000
rgb=enabled pin=GPIO48 max_channel=8 idle=off
oled=detected address=0x3C configured=SSD1306_128x32 sda=8 scl=9
model_bytes=2488 arena_reserved=8192 arena_used=836
input=int8 scale=0.024573976 zero_point=-128
output=int8 scale=0.008472035 zero_point=4
```

- `model_bytes`: 2488 serialized model bytes embedded in flash. This is not the total firmware size.
- `arena_reserved`: 8192 bytes of working RAM reserved for model execution.
- `arena_used`: memory used inside that arena: **836 bytes** in the physical board run. This is not total application RAM.
- `input` / `output`: signed 8-bit tensor type plus the model's scale and zero point. Input and output use different scales.

The sketch then lists the commands and runs a 17-point sweep automatically. Open the serial monitor before resetting the board if you want to see everything from startup.

## One prediction, explained

Send this to the **board's serial monitor**:

```text
predict 1.57
```

The physical board prints:

```text
RESULT x=1.570000 used=1.572734 q=-64 predicted=1.042060 sin_used=0.999998 abs_error=0.042062 invoke_us=121 clipped=no
```

In plain language: you requested `1.57`; the int8 model receives the nearby value `1.572734`; it predicts `1.042060`; the separate maths calculation gives `0.999998`. The model invocation took **121 microseconds** for this particular prediction. The remaining fields make the encoding and error visible.

| Field | Meaning |
|---|---|
| `x` | Requested input in radians. |
| `used` | The nearby real value represented by the input integer. This is what the model receives. |
| `q` | Encoded signed 8-bit input value. Here it is `-64`; it is not a negative angle. |
| `predicted` | Output produced by the model, converted back to a real number. |
| `sin_used` | Normal mathematical sine of `used`, calculated separately for comparison. |
| `abs_error` | Numerical prediction difference from `sin_used`, in sine-value units; not a board fault. |
| `invoke_us` | Microseconds spent in `Invoke()` only. Computer-run values are not ESP32-S3 timing. |
| `clipped` | Whether input quantization saturated at `-128` or `127`. It does not describe ADC clipping. |

For this input, the model returns about **1.042** while the reference is about **1.000**. The output is deliberately not forced into `-1 ... 1` to hide the approximation error.

## Try the negative part of the cycle

```text
predict 4.71
```

Physical board result:

```text
RESULT x=4.710000 used=4.718204 q=64 predicted=-1.118309 sin_used=-0.999983 abs_error=0.118325 invoke_us=113 clipped=no
```

This small model overshoots here too. An error of approximately `0.1183` is an absolute numerical difference; it is not a confidence score, voltage error or THD percentage. Avoid percentage error near a sine zero crossing, where the reference approaches zero.

## Plot of the startup sweep

![Physical IPEM board sine model predictions, mathematical reference and absolute error](../examples/board-sine-comparison.png)

The markers show the 17 tested inputs. Lines connect those points for readability; they do not add measurements between them. This is **synthetic model input**, not sampled mains voltage.

- Upper plot: actual model predictions beside `sin(used)`.
- Lower plot: absolute error at each tested point.
- Maximum absolute error for this sweep: approximately **0.118325**.
- Mean absolute error for these 17 points: approximately **0.030530**.
- These are checks on this small demonstration set, not a general accuracy guarantee for every possible input.

At the upper endpoint, the input maps beyond the int8 range and is saturated to `127`. The full output reports `clipped=yes` and shows the resulting `used` value rather than concealing the difference.

## Recorded files and reproduction

- [Physical board output](../examples/board-output.txt) - recorded USB serial output, including the version, info, manual predictions, sweeps and input checks.
- [Board sweep CSV](../examples/board-sweep.csv) - the 17 values behind the primary plot.
- [Board validation details](../examples/BOARD_VALIDATION.json) - setup, checks, memory and board timings.
- [Separate host output](../examples/host-output.txt), [host CSV](../examples/host-sweep.csv) and [host validation](../examples/HOST_VALIDATION.json) - computer verification for comparison.
- [Validation status](VALIDATION.md) - separates the target build, host run, physical board test and untested alternatives.

All files are included in the complete source ZIP. Advanced users can repeat the host run with `scripts/build_host.py` and `scripts/verify_output.py` after obtaining the pinned dependency. Neither step opens a board port.

To redraw the recorded CSV, use `scripts/plot_output.py` with the optional Matplotlib dependency in `scripts/requirements-plot.txt`. No plotting or Python installation is required for the first board example.

## What this physical test establishes

The uploaded application starts, accepts commands and produces model results on the actual IPEM S3-AI. In this run, 37 predictions cover two 17-point sweeps plus three individual commands, including the final value left on the OLED. `Invoke()` takes **38-130 microseconds** across those predictions; that excludes serial output and command handling and is not a throughput guarantee.

This is an **entered number → prediction → output** demonstration. Applying voltage or current would not change it. A later no-input/voltage/current demonstration requires a separate measurement pipeline and a model designed for those inputs.

## Related TinyML pages

[Example instructions](../README.md) · [TinyML Basics](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Next: Power Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current)

DitroniX.net
