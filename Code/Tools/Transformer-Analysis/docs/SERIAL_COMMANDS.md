# Serial commands — Transformer Analysis 0.1.7-dev.1

These commands go to the running board in a serial terminal, **not** to PowerShell/bash. Prefer the PC capture and restoration helpers for a recorded test. Close one serial owner before opening another; avoid resetting the board before restoring its saved snapshot.

| Command | Purpose |
|---|---|
| `oled` | Report optional-panel acknowledgement and display the current status; no capture starts. |
| `version` / `help` | Identify this firmware and show its protocol. |
| `rw` / `registers` | Check SPI read/write and report actual register snapshots/defaults. |
| `profile NAME` | Set the unit/tap label used in the report. |
| `channels V1` / `channels shared3` | Select AC1-only or the shared voltage channels. |
| `pga 1` / `pga 2` / `pga 4` | Explicit analogue gain selection; recheck input limits before increasing. |
| `input_checked MV_RMS` | Declare the physically checked worst-case differential ADC input, in millivolts RMS. |
| `maxline VOLTS` | Set the comparison envelope for the reference, not a mains supply standard. |
| `prepare 50` / `prepare 60` | Snapshot/setup the meter for the chosen line frequency. |
| `arm_removed` | Acknowledge that JP9 is physically absent; the firmware cannot inspect the jumper. |
| `reference VOLTS` | Enter an actual fixed DVM mains reading. |
| `reference_live VOLTS` | Fresh PC-fed live reading; do not use this to disguise a stale fixed value. |
| `check` / `wave` | Qualify a waveform and export its retained preview. |
| `raw_wave` | Transport-checked diagnostic export; does not qualify automatic calibration. |
| `calibrate` | Start bounded RMS averaging and gain updates, when the state/quality checks permit. |
| `report` | Reference mode, selected channels, gain values and diagnostic limits. |
| `abort` | Stop active calibration and attempt gain rollback. |
| `restore` | Restore complete saved configuration/adjustment blocks and their original start states. |

Do not issue a new preparation or reset to work around a failed restoration. Keep the logs and re-establish a known configuration. `restore_settings.py` checks the final snapshot against the selected run rather than relying on a single PASS line.

DitroniX.net
