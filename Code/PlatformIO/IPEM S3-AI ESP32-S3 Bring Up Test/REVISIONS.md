# Firmware revisions

## v1.2612.04 — 19 December 2026

- Added optional ANSI colouring for PASS/FAIL labels.
- Disabled serial colours by default because PlatformIO’s serial monitor displays escape codes literally.
- Added a restart suggestion after failed checks and failed overall tests.
- Updated the bring-up configuration documentation and version references.

## v1.2612.03

- Added user-facing BoardConfig documentation for OneWire, microSD, Ethernet, voltage/current gains, line frequency and current noise floor.
- Added calibration guidance and links to the ATM90E36A, AC-voltage, CT-clamp and Rogowski-coil wiki pages.
- Improved bring-up verdict reporting with separate skipped and passed sections.

## v1.2612.02

- Added per-channel current and power reporting.
- Added supply-voltage indication for USB, PoE and external DC/AC input ranges.
- Added microSD capacity reporting and improved Ethernet diagnostics.
- Added the reusable PlatformIO “Flash Existing Build” task.

## Earlier revisions

Earlier firmware revisions are retained in the repository history. This file records the current bring-up firmware milestones and is updated with the newest revision at the top.
