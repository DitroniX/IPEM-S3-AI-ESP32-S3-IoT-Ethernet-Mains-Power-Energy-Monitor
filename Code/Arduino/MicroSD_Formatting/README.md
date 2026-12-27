# IPEM S3-AI MicroSD Formatting

**0.1.0-dev.3 - development example. Dev.2 formatting and read/write checks pass on production 104. Dev.3 changes only the display heading/version and is compile-checked.**

Code location: **Code/Arduino/MicroSD_Formatting**, beside MicroSD_OnBoard_Test and MicroSD_External_Test.

[microSD hardware and card preparation](https://docs.ditronix.net/projects/ipem-s3-ai/MicroSD) | [Expansion connections](https://docs.ditronix.net/projects/ipem-s3-ai/Expansion-Header) | [Arduino setup](https://docs.ditronix.net/projects/ipem-s3-ai/Arduino-IDE)

[Download the complete formatting example](../IPEM-S3AI-MicroSD-Formatting.zip). The archive includes this guide, the sketch, version notes and PlatformIO configuration.

## Choose your development environment

This is an **Arduino sketch**. The same download also supports PlatformIO; choose either route:

- **Arduino IDE:** extract the ZIP and open **`MicroSD_Formatting/MicroSD_Formatting.ino`**. Keep the sketch inside its matching `MicroSD_Formatting` folder. **PlatformIO is not required**; Arduino IDE does not use `platformio.ini`.
- **PlatformIO (optional):** open the extracted **`MicroSD_Formatting` folder**, which contains `platformio.ini`. It builds the same `.ino` sketch with the pinned Arduino framework and library versions.

The [PlatformIO folder view](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/MicroSD_Formatting/) contains the same sketch and build configuration. This page provides the full instructions for both development environments; the shared ZIP works with either.

## What it does

- Initializes one card over the metering SPI bus at a conservative 400 kHz.
- Reports the card's capacity and attempts to mount its existing FAT filesystem without formatting.
- Creates and verifies a new 4 KiB test file when you send `test`.
- Formats the selected card volume as FAT32 only after a fresh USER-button hold within the boot confirmation window.
- Mounts the formatted filesystem and automatically runs the read/write test.
- Leaves the test file on the card. It does not delete older test files.

**Formatting erases data. Back up the card first. A failed format may already have destroyed its previous contents.** This utility formats the selected microSD filesystem; it is not a secure wipe of every sector. It never formats internal ESP32 flash storage or selects another disk after a failure.

## Setup

1. Disconnect every supply before changing cards, jumpers or wiring. Use USB-only board power for preparation; leave sensing and load disconnected.
2. Use the onboard socket with the default `CARD_CS=21`. For an external card on J5, change `CARD_CS` to `3` and remove the onboard card. Use only one card for this example.
3. Keep JP9 Low for ordinary SPI, or the verified open-jumper Low arrangement. Do not select fixed DMA High. The firmware reads GPIO42 and refuses startup if High; it never drives that pin.
4. Open MicroSD_Formatting.ino in Arduino IDE. Install Espressif's **esp32 board package 2.0.17**, select **ESP32S3 Dev Module**, and use the board's USB-to-UART connection.
5. Install **GyverOLED** from the [pinned library ZIP](https://github.com/GyverLibs/GyverOLED/archive/0daa8ab214b891e3fb805d3178be116fd7739a1f.zip) (Arduino IDE: Sketch > Include Library > Add .ZIP Library). The display is optional; set `ENABLE_OLED=0` to compile without its header/library.
6. Upload using the detected port. Open Serial Monitor at **115200 baud**, with newline line endings. Uploading replaces the previously installed application.

### Optional PlatformIO route

If you prefer PlatformIO, open the extracted `MicroSD_Formatting` folder as a project. The supplied `platformio.ini` selects espressif32 6.9.0, Arduino 2.0.17 and the pinned OLED library automatically.

From a terminal in that folder:

```text
pio run -e microsd_format
```

This builds the onboard-card example. Upload only when the board and card are ready, using PlatformIO's Upload action or `pio run -e microsd_format -t upload`.

No additional RGB library is needed with either development environment.

## Check an existing card first

```text
info
test
```

`info` only reports information. `test` writes a uniquely named file such as T123ABCD.BIN using create-new mode, then checks its length and every byte against a known pattern. It does not overwrite an existing file. A filename collision is reported as a failure; try `test` again for a new name.

This is a small functional check, not a complete capacity, fake-card or endurance test.

## Format with USER confirmation

After reboot, the sketch identifies the card and displays the erase warning. The confirmation deadline is **60 seconds from startup**, including card initialization time. No serial command is needed.

1. Read the selected chip-select, card identity, capacity and erase warning in Serial Monitor.
2. Release the board's **USER** button, then hold it continuously for **three seconds**, within the **60-second** confirmation window.
3. Keep power and the card connected until both formatting and verification finish.

If the window expires, reboot with USER released to start again. The optional `arm format` serial command opens another 60-second window without rebooting. Set `ARM_ON_BOOT=false` if you prefer serial-only arming.

- Send `cancel` to disarm before formatting starts. Other commands also disarm.
- A button already held when arming is ignored until released. The OLED shows remaining seconds and the hold progress bar.
- An expired window does not format the card. Once formatting starts, cancellation is unavailable.
- After PASS, another USER hold alone does not restart formatting: a new reboot or `arm format` is needed. Rebooting this utility opens the confirmation window again.

USER is the board's GPIO0 programming button, not RESET or the optional panel's GPIO2 input. Holding USER during reset selects download mode, so press it only after the sketch is running and armed.

## Indicators and optional OLED

The GPIO2 status LED pulses briefly about every two seconds. A separate task maintains this heartbeat while a formatting call is busy. The dim RGB uses brightness 8/255:

| RGB cue | Meaning |
| --- | --- |
| Brief blue pulse | Ready for commands |
| Steady amber | Armed, awaiting a fresh USER hold |
| Flashing amber | Formatting is active |
| Cyan | Test file is being written/read and verified |
| Green pulse | Read/write test passed |
| Red pulse | Operation failed; read Serial Monitor |

The optional I2C panel uses SDA GPIO8 / SCL GPIO9. It probes 0x3C and 0x3D and assumes an SSD1306 128x32 panel at the responding address; an ACK alone does not identify the display model. Change the template to SSD1306_128x64 for that panel. Disable OLED support if another device occupies these addresses.

The display shows reported capacity, the erase warning, an actual USER-hold progress bar, formatting activity, verified byte count and pass/fail status. The moving marker during formatting indicates activity, not percentage complete. Serial remains the detailed diagnostic output.

## Example output and validation

```text
Boot window: 60 seconds from reboot; no serial command required.
FORMATTING selected card volume as FAT32. Do not remove power/card.
FORMAT PASS: FAT32 mounted. Starting read/write verification.
TEST PASS: 0:T6D2E1C5.BIN, 4096 bytes, file retained.
```

Two onboard FAT32 formats and four exact 4 KiB write/read checks pass on production 104 using dev.2. The dev.3 heading/version change compiles; external-card operation remains compile-checked only. The moving formatting marker indicates activity, not percentage completion.

[Version notes](VERSION.md) explain the revisions.

## Filesystem, limits and validation

- This pinned FatFs build enables `f_mkfs` and disables exFAT. The sketch requests FAT32 explicitly and lets FatFs choose the cluster size.
- If the media or partition layout is unsuitable, the formatter reports the FatFs result code. It does not repartition with a separate disk utility or try a different filesystem.
- The sketch uses the IDF 4.4 FatFs API. Newer Arduino/IDF packages may change API signatures; use the documented version for this example.
- Dev.2 has been physically tested with the onboard card on production 104 / COM11. External-card operation is compile-checked only. Dev.3 changes the heading/version only.
- Boot opens a confirmation window but does not format without a fresh USER hold. A mount failure does not automatically format the card.

The companion [SPI, DMA and microSD logging tool](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/SPI-DMA-microSD/) demonstrates metering and waveform files after card preparation.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
MicroSD_Formatting/
├── BUILD_VALIDATION.json
├── LICENSE
├── MicroSD_Formatting.ino
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->

DitroniX.net
