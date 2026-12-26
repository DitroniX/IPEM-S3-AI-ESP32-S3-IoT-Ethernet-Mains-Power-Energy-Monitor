# DMA example suite revision history

The list below records firmware changes and their validation scope. Documentation refinements are kept separate from runtime changes.

## 0.1.0-wip.1

Released: 25 December 2026. First unloaded physical-test baseline; development prerelease.

- Arduino-framework PlatformIO switchable SPI/DMA capture, corrected GPIO5 receive input, receiver timing guard and guarded sweep.
- Bounded serial waveform export, PC capture/plotting, RMS/frequency and illustrative harmonic analysis.
- Optional calibrated P/S/PF/energy mathematics; no calibration coefficients supplied.
- Editable Visio setup guide and visual JP9 table; PM0 and PM1 High / Normal, JP9 removed for GPIO control.
- ESPHome variants included for development; physical validation pending. Fixed-jumper policies compile; not physically tested in this session.

`common/version.h` supplies the C++ runtime identifier. The firmware prints it at startup and through the `version` command. ESPHome project metadata and startup logging use the same suite version. Every code/configuration example includes the version and project references in its header.

The suite version identifies these examples. It is separate from the hardware revision, ATM identity, PlatformIO platform version, Arduino framework version and ESPHome version. Validation scope is recorded in `WIP/validation/LAB_VALIDATION_2026-12-25.md`.

## Educational refinement of this WIP baseline

Expanded source/configuration comments and a code walkthrough explain the SPI-first workflow and modification points. Added loaded CT1 and rectifier-disconnected waveform examples, a configurable PC plot title and explicit UTF-8 text I/O. The firmware protocol and hardware-control logic remain at the tested 0.1.0-wip.1 baseline.

## Dedicated Transformer Analysis utility 0.1.5

The separate task-focused utility now lives in [Code/Tools/Transformer-Analysis](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/Transformer-Analysis/), with its own version and source download. The original DMA suite keeps its tested protocol/version; this revision groups explanatory comments into blocks. See the [analysis and measured outputs](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis).

DitroniX.net
