# Validation and test status

**Example version 0.1.4.** Build verification and host inference are separate from a physical IPEM test.

| Check | Status | What it establishes |
|---|---|---|
| ESP32-S3 PlatformIO build | Passed | The sketch links with Espressif32 6.9.0, Arduino-ESP32 2.0.17 and the pinned Chirale 2.0.0 source archive. |
| Model execution on computer | Passed | The actual TFLM interpreter executes the included model through the unchanged sketch using serial/time adapters. |
| Serial input validation on computer | Passed | Commands, finite/range checks, invalid text, CRLF and overlong-line recovery are checked by the host verifier. |
| Output plots | Board and host generated | Compare predictions with `sin(used)` for 17 synthetic input points; the sources are labelled separately. |
| Physical IPEM upload/run | Passed | USB-only COM11 test: startup, info/version, manual predictions, two sweeps, invalid inputs and help. |
| ESP32-S3 inference timing | Recorded | 38-130 microseconds per Invoke in this run; excludes serial/input overhead and is not a throughput guarantee. |
| LED indication | Checked | User confirmed the GPIO2 heartbeat and approved the dim GPIO48 RGB setting at maximum channel level 8. Host checks verify the state/timing logic separately. |
| Optional OLED | Passed with user photo | Detected at 0x3C; the expansion-port display panel visibly shows input, prediction, reference, error and completion. |
| Separate Arduino IDE workflow | Documented, not validated | Uses the same sketch and dependency versions; the reference compile is the PlatformIO Arduino-framework build. |
| Android terminal workflow | Documented, not validated | Requires preinstalled firmware and a compatible USB host/serial setup. |
| Sensor, DMA or NILM integration | Outside this example | No metering data is sampled and no appliance classification is performed. |

## Reference build

From the extracted project in a PlatformIO Core terminal:

```text
pio run
```

The initial reference build uses approximately **350 KB flash** and **29 KB static RAM**. `BUILD_VALIDATION.json` records the exact final build sizes. The 8192-byte tensor arena is part of static RAM; the small model size alone is not the full firmware footprint.

## Host verification for maintainers

This is optional developer work, not required for a beginner's first board run.

1. Run `pio run` to obtain the pinned dependency.
2. Run `scripts/build_host.py` with a C/C++ compiler. It builds the actual library plus `tests/host/main.cpp`.
3. Run `scripts/verify_output.py` against the resulting executable.

The adapters replace Arduino serial/time only. They do not replace model inference with `sin()` or a Python approximation. The same `.ino` file supplies the command handling and prediction code.

The separate host output is labelled **HOST VERIFICATION**. Its time measurements and arena allocation belong to that computer/compiler run. The primary board output is labelled **PHYSICAL IPEM S3-AI USB-ONLY TEST**; its `info` reports 2488 model bytes, 8192 bytes reserved arena and 836 bytes used. Both sources give the same predictions for this example.

## Repeat the physical test

1. Use the USB-only setup described in the README. Record the previous firmware so it can be reinstalled.
2. Build and upload the example, identify the board/port and save the version banner.
3. Send `info`, `predict 1.57`, `predict 4.71` and `sweep`.
4. Save the actual serial output and confirm initialization, valid input/output and the expected approximation behaviour.
5. Record board timing separately from the host output and note the build versions.
6. Reinstall the intended monitoring firmware when finished, if required.

The physical test confirms this standalone numerical example on IPEM S3-AI. Neither that test nor host verification validates capture continuity, AC voltage, transformer behaviour, appliance recognition or a production monitoring application.

## Related TinyML pages

[Example instructions](../README.md) · [TinyML Basics](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Next: Power Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current)

DitroniX.net
