# Software validation — Transformer Analysis 0.1.7-dev.1

These checks do not use physical COM ports. They verify packaging, controller logic, parsing and restoration evidence. Hardware tests belong in the separate analysis records.

## ESP32-S3 build

From the utility root:

```powershell
pio run -e transformer_compare
```

This compiles only. Do not add an upload target when performing a software-only review.

## Native controller regression

A host C++17 compiler is required for the fake-meter controller test. For example, with `g++` available:

```powershell
g++ -std=c++17 -DENABLE_TRANSFORMER_OLED=0 -I tests/stubs -I include -I src tests/test_transformer.cpp -o tests/test_transformer.exe
tests/test_transformer.exe tests/native-protocol.log
```

On macOS/Linux, use `-o tests/test_transformer` and run `./tests/test_transformer tests/native-protocol.log`. Test stubs simulate register resets, checksums, waveform framing and failures; they never communicate with a board.

## PC tests

From the utility root in Windows PowerShell:

```powershell
$env:PYTHONPATH = (Resolve-Path PC).Path
.\.venv\Scripts\python.exe -m unittest discover -s tests -p "test_*.py" -v
```

On macOS/Linux:

```bash
PYTHONPATH=PC .venv/bin/python -m unittest discover -s tests -p 'test_*.py' -v
```

The native test creates `tests/native-protocol.log` for the actual-controller parser test. A supplied synthetic fixture is used when that freshly generated file is absent, so PC tests can also run without a host C++ compiler. The fixture is fake-meter output, not physical measurement evidence. Run the native test when changing controller logic.

## What remains separate

- A build/test PASS is not an upload, hardware continuity test or certified accuracy result.
- Earlier bench captures identify firmware 0.1.5-wip.1. The PMA run uses 0.1.7-dev.1, physically tested on revision 1.2612.104 with the optional OLED, two passing DMA format checks and verified restoration of the original E36 settings. The native controller test disables the display; it does not emulate I2C hardware.
- Keep measured reference modes, ADC pin limits, transformer ratings and capture provenance with each future hardware run.

DitroniX.net
