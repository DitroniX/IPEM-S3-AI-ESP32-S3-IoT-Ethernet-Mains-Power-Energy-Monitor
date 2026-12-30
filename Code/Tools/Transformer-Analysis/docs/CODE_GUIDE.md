# Code guide — Transformer Analysis 0.1.7-dev.1

## Start with the data flow

**SPI setup → DMA preview → SPI RMS readings → bounded gain calibration → saved evidence → explicit restore.**

The transformer's actual secondary output and the board's analogue input conditioning come before software. A gain code or a successful protocol check cannot protect an overloaded input.

| File | Responsibility and modification points |
|---|---|
| `src/transformer_compare.cpp` | Command/state machine. `PREVIEW=1600`, eight readings per averaging window, three gain updates maximum, explicit PGA and a 0.1% convergence target. No boot calibration. |
| `include/atm_core.h` | Bench-derived board pins, SPI master/slave roles, receive framing and return to normal SPI. GPIO5 receives ATM SDO through the slave MOSI input; ESP MISO output is disabled in receive mode. |
| `include/transformer_analysis.h` | Host-testable window statistics, waveform estimates, gain maths and complete register-block transactions. |
| `include/version.h` | Dedicated firmware version; board revision is a different identifier. |
| `PC/transformer_compare.py` | One reader owns serial input. Live reference acquisition runs cooperatively with board commands; output folders are not overwritten. |
| `PC/transformer_reference.py` | Fixed volts or read-only OWON identity/function/measurement queries. A fixed value cannot track mains changes. |
| `PC/transformer_record.py` | Derives a settings record from actual register snapshots and logs. Missing readings stay missing. |
| `PC/restore_settings.py` | Restores and verifies the original full snapshot from the selected run; does not blindly write gain words. |
| `PC/serial_waveform.py` / `PC/analyze_waveform.py` | Complete-preview parsing and illustrative finite-record waveform/harmonic analysis. |
| `PC/plot_transformers.py` / `PC/plot_voltage_channels.py` | Offline shape/harmonic comparison and shared-channel overlay. |
| `PC/capture_diagnostic.py` / `PC/plot_residual.py` | Explicit raw/noise diagnostics. They cannot qualify a capture for automatic calibration. Record physical conditions separately. |
| `tests/stubs` | Host-only Arduino/fake-meter implementations; never used by PlatformIO device builds. |

## Settings that users may change

- Change the measured reference through CLI arguments or serial commands. `DEFAULT_REFERENCE_V=0` requires explicit entry; do not set an assumed nominal mains voltage.
- Select AC1-only or shared3 to match the actual sharing links and feed. Do not treat multiple independent phases as a shared calibration source.
- Begin at 1x PGA. Changing PGA requires rechecking physical headroom and the declared ADC RMS envelope. There is no automatic PGA ranging.
- Buffer/preview changes affect RAM and parser expectations; test incomplete/framing rejection and offline plotting after changes.
- Register block start writes reset blocks. Preserve the complete block and checksum rules; isolated gain writes are not a safe substitute.
- Serial input has bounded line length and argument count. Keep commands in the protocol guide and host scripts aligned.

## Units and limits

- References: **mains volts RMS**. Declared ADC input: **differential millivolts RMS**.
- DMA previews: **signed raw sample counts**, with nominal timing. Ugain can change the recorded count scale.
- PGA is an analogue multiplier; Ugain is a separate digital correction coefficient. Neither is a physical input clamp.
- Harmonic percentages are relative to the fundamental amplitude, not voltage-reading errors. A short-record THD estimate is not the chip's on-chip THD+N register reading.
- `raw_wave` deliberately leaves calibration eligibility false. Successful framing of noise is not a valid mains calibration.

## Calibration maths and exported values

[Voltage calibration: calculation and copyable registers](CALIBRATION.md) explains the reference/reading ratio, rounding and rejection limits, MMode1/PGA fields, Ugain addresses and the meaning of the exported multipliers. The README includes a worked output example and Arduino/PlatformIO/YAML integration guidance.

## Further reading

[Analysis and results](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) is the measured companion. [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode) explains the bus roles and visual jumper setup.

`include/transformer_oled.h` owns the optional display. `updateDisplay()` runs
from the normal command loop, using cached calibration-window readings during
calibration. The blocking DMA receive operation cannot overlap that loop's I2C
updates. No display result feeds back into gain calculations or qualification.

DitroniX.net
