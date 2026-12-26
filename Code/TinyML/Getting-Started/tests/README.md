# TinyML host checks

These optional maintainer checks run the actual TFLM library and unchanged Arduino sketch on a computer. `host/Arduino.h` and `host/Wire.h` adapt serial/time and satisfy unused interface includes. They do not implement or simulate model inference.

1. Build the board target with `pio run` to download the pinned dependency.
2. Use `scripts/build_host.py` from the project root, supplying installed GCC/G++ compiler paths through `--cc` and `--cxx` if they are not on PATH.
3. Run `scripts/verify_output.py` with the executable path produced by that build.

On Windows, keep the compiler's runtime DLL directory on the process PATH. This development setup is separate from the beginner PlatformIO installation; a native C/C++ compiler is not required for the board walkthrough.

The verifier checks startup, arena bounds, integer bounds, a 17-point sweep, endpoint saturation, model predictions, invalid text/nonfinite/range rejection, CRLF and overlong-line recovery. Its loose `0.2` absolute-error threshold is a smoke check for the supplied educational model, not a general accuracy specification.

[Validation and limits](../docs/VALIDATION.md) · [Recorded outputs](../examples/README.md)

DitroniX.net
