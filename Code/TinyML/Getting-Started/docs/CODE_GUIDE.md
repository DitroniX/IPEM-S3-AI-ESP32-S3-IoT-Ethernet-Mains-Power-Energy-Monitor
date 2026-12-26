# How the TinyML example works

Read the [installation walkthrough](../README.md) first. The complete application is in `TinyML_Sine/TinyML_Sine.ino`; `model.h` holds the pre-trained model data.

## The main parts

| Part | Purpose | Where to change it |
|---|---|---|
| `kVersion` | Identifies the firmware at startup and with `version`. | Update when changing a released example. |
| `arena` | A reserved, aligned RAM buffer for tensors and intermediate results. | `kArenaBytes` reserves 8192 bytes; `info` shows actual use. |
| `model.h` | Serialized model, including network structure and learned parameters. | Replace only with a compatible, licensed model and update its provenance. |
| `resolver` | Makes the required operation available to the interpreter. | This model uses `FullyConnected`; a different model may need more operations. |
| `setup()` | Starts serial, checks the schema, allocates tensors and validates the input/output contract. | Startup behaviour and model initialization. |
| `predict()` | Encodes input, invokes the model, decodes output and prints a comparison. | Model-specific preprocessing and result interpretation. |
| `sweep()` | Tries 17 synthetic inputs across one cycle. | Number and spacing of demonstration points. |
| `execute()` / `loop()` | Read bounded, newline-terminated commands and reject invalid inputs. | Add commands here while keeping input validation. |
| `updateHeartbeat()` | Service the active-low GPIO2 status LED from `millis()`. | Enable flag, 2-second period and 100 ms pulse. |
| `updateRgb()` | Show dim progress/error cues on GPIO48 without a blocking animation. | Enable flag and `kRgbLevel` (default maximum 8/255). |
| `initOptionalDisplay()` / `updateDisplay()` | Detect a known OLED address and display the latest result/status. | Enable flag, SDA8/SCL9 and verified panel type; default SSD1306 128x32. |

## Training and inference

- **Training:** a computer adjusts the model's parameters from examples. The included model is already trained.
- **Inference:** the ESP32-S3 runs that existing model on a new input. It does not change the learned parameters.
- **Runtime/library:** TensorFlow Lite Micro supplies the interpreter and operations that execute the model.
- **Tensor:** the model's input, output or working array of numbers. Here the input and output each contain one number.

The model is separate from the firmware's normal maths comparison. `Invoke()` produces the prediction; `sin()` produces the reference value displayed beside it.

## Quantization, step by step

The model uses signed 8-bit integers (`int8`), which represent integers from **-128 to 127**. Each tensor has its own **scale** and **zero point**.

```text
q = round(real_input / input_scale) + input_zero_point
q = limit q to -128 ... 127
used_input = (q - input_zero_point) * input_scale
real_output = (output_q - output_zero_point) * output_scale
```

- The input and output scales are usually different. The firmware reads them from the model rather than guessing them.
- Several nearby decimals can map to the same integer. That is why the output includes both `x` and `used`.
- At an endpoint, the integer can saturate. `clipped=yes` makes this visible; it does not refer to an ADC or an overloaded sensing input.
- The comparison uses `sin(used)`, the value corresponding to the number actually encoded for the model.

These values are **model quantization settings**. They are unrelated to ATM90E36A analogue PGA, Ugain registers, mains calibration or transformer ratios.

## Memory and timing

The heartbeat and RGB output are separate from model inference. RGB colours are held briefly for human visibility; they are not measurements of how long reading or comparison takes. The inference timer excludes LED writes, serial printing and input parsing.

OLED updates are also outside that timer. The display uses buffered I2C transfers, limited to four refreshes per second. Both candidate-address buffers reserve RAM, including when no panel is attached. Host verification excludes the physical OLED driver; the real panel is checked separately on the board.

- The model byte array is read-only program data in flash.
- The tensor arena is working RAM. `arena_used` is not total application RAM.
- The compiled firmware includes the framework and interpreter as well as the small model.
- `invoke_us` times `Invoke()` only. It excludes serial printing and input parsing.
- A host run measures the computer's execution time. Only a physical board run can establish the ESP32-S3 timing for this build.

## Moving towards DMA data

The [DMA examples](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples) provide a separate capture workflow. A future model could accept waveform samples or carefully defined features from those captures.

Before doing that, define the sample rate, channel order, window length, scaling and expected input shape. Training and board inference must use matching preprocessing. Validate on recordings that were not used for training and account for capture gaps, noise and transformer differences.

That is a further example. This sine model has not learned appliance signatures, power measurements, normal/abnormal mains behaviour or NILM.

## Related TinyML pages

[Example instructions](../README.md) · [TinyML Basics](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Next: Power Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current)

DitroniX.net
