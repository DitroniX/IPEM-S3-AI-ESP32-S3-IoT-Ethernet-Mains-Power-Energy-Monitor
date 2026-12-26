# Transformer Analysis utility — version and status

**0.1.5 — initial self-contained utility release.**

- Dedicated home: `Code/Tools/Transformer-Analysis`, outside DMA/WIP. The focus is transformer analysis; SPI and DMA support that task.
- Firmware and PC capture version identifiers are aligned to 0.1.5, with project/guide headers and educational comments.
- Bundled receive core, analysis maths and PC parser/plot dependencies make the project self-contained.
- Added a separate host restoration helper which verifies the firmware-restored original snapshot against the saved run.
- Included native fake-meter tests, PC tests, source provenance, standalone build settings and automatic tree refresh.
- The original shared DMA suite has its own version and remains separate.

## Relationship to the bench tests

The measured transformer series used firmware **0.1.5-wip.1**. Those records and their version strings remain unchanged. This package updates organisation, comments, portability and identifiers; it is not evidence of a new physical run.

The ESP32-S3 build and offline tests are checked during package preparation. The new 0.1.5 package has **not** been uploaded, independently checked for ADC continuity, or validated as a certified accuracy/power measurement system.

## Release notes

- Source, offline replay files and the illustrated analysis accompany this release.
- Added block comments, complete source trees, example-output links and a separate Documents results download.
- Keep board/input limits and EBERLE/BLOCK diagnostic qualifications with the observations. Do not copy S3-specific limits or coefficients to other monitor boards.

DitroniX.net
