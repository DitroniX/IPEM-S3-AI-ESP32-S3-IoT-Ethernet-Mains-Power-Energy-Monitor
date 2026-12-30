# Transformer Analysis utility - version and status

**0.1.7-dev.1 - optional OLED and recorded PMA bench test.**

- Added optional SSD1306 128x32 status pages for reference/V1, requested or
  prepared PGA, UgainA, reference difference, calibration progress and V1 THD.
- Display updates occur before DMA or in the command loop, never from a receive
  callback or concurrent display task. Missing values are shown as `--`.
- The board `oled` command reports acknowledgement and displays test status.
- The user-provided bench photograph confirms the physical panel showing the
  recorded THD. The known panel type remains an explicit configuration.
- Production IPEM S3-AI 104 / COM11 completes the PMA voltage-only calibration
  and two waveform checks with zero padding/short-frame errors and SPI restored.
  PGA is 1x; V1 THD(2-15) is 3.75554%. A fixed measured 243.32 V reference is
  used, with 14.03 V secondary. Convergence is not independent accuracy.
- Calibration, waveform analysis, input checks and restoration functions are
  unchanged from the 0.1.6 basis apart from display-state calls. The receive and
  maths headers are unchanged apart from version comments.
- Clarified board-serial commands versus Python options in PC terminals.
- Exact settings and raw data are in the linked Documents sample folder.

This remains a development example, not calibrated/revenue-grade equipment.
Long-term display compatibility, independent ADC continuity and metrology
validation are not established. An address ACK is not display-model detection.

The bench compiler is GCC 8.4.0 with Arduino ESP32 core 2.0.17. Image/upload
tooling uses an already installed esptool 5.6.0 after the old registry archive
returns a download error locally. The distributed configuration retains the
original espressif32 6.9.0 pin; no machine-specific tool path is included.

## Earlier release



**0.1.6 — calibration register and multiplier reporting.**

- Dedicated home: `Code/Tools/Transformer-Analysis`, outside DMA/WIP. The focus is transformer analysis; SPI and DMA support that task.
- Firmware and PC capture version identifiers are aligned to 0.1.6, with project/guide headers and educational comments.
- Bundled receive core, analysis maths and PC parser/plot dependencies make the project self-contained.
- Added a separate host restoration helper which verifies the firmware-restored original snapshot against the saved run.
- Included native fake-meter tests, PC tests, source provenance, standalone build settings and automatic tree refresh.
- The original shared DMA suite has its own version and remains separate.

## Calibration copy report

Release 0.1.6 adds a labelled register report after convergence: MMode1 and selected Ugain registers, addresses, decimal/hex values, analogue PGA, digital gain relative to default and the start of calibration, plus the final reference/reading check ratio. The existing TC_CAL_RESULT line remains unchanged. Calibration/write/restoration logic is unchanged; this adds reporting only.

## Relationship to the bench tests

The measured transformer series used firmware **0.1.5-wip.1**. Those records and their version strings remain unchanged. This package updates organisation, comments, portability and identifiers; it is not evidence of a new physical run.

The ESP32-S3 build and offline tests are checked during package preparation. The new 0.1.6 package has **not** been uploaded, independently checked for ADC continuity, or validated as a certified accuracy/power measurement system.

## Previous package

Version 0.1.5 introduced the self-contained Tools package. Version 0.1.6 adds the clearer output and explanation without changing the calibration/write/restoration algorithm.

## Release notes

- Source, offline replay files and the illustrated analysis accompany this release.
- Added block comments, complete source trees, example-output links and a separate Documents results download.
- Keep board/input limits and EBERLE/BLOCK diagnostic qualifications with the observations. Do not copy S3-specific limits or coefficients to other monitor boards.

DitroniX.net
