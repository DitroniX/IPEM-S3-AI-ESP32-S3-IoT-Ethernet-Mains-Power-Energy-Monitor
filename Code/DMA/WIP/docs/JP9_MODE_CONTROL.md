# JP9 – Hardware and Firmware DMA Mode Selection

**For the combined Arduino / PlatformIO SPI and DMA test application, remove JP9 completely.** Do not leave it bridging either pair. This permits the ESP32-S3 to control the ATM90E36A DMA_CTRL input via GPIO42.

## Hardware setup (all power disconnected)

1. Disconnect USB, PoE and any other power or AC supply before moving jumpers.
2. Confirm JP14 (PM0) bridges the bottom pair 1-2 (High) and JP17 (PM1) bridges the bottom pair 1-2 (High). Both are necessary for normal measurement mode.
3. Remove the JP9 shunt entirely. Store it safely, without bridging pins.
4. Check board revision and GPIO42 continuity against the schematic. Reconnect the isolated voltage-sense fixture and power.
5. Upload `dma_switchable`. At boot the firmware selects the normal SPI state with GPIO42 input/pulldown; it verifies Low before configuring the host as SPI master. The explicit serial command `arm_removed` enables GPIO42 output after the operator has verified JP9 is absent. Do not arm with the shunt installed.

| JP9 state | ATM_DMA / GPIO42 | ATM90E36A | ESP32-S3 |
|---|---|---|---|
| 2–3 (Low) | Fixed Low, MCU input | SPI slave | SPI master |
| 1–2 (High) | Fixed High, MCU input | DMA waveform master | SPI slave RX |
| Removed | Firmware controlled | Low: SPI slave; High: DMA master | Low: master; High: slave |

The software does not auto-detect a fixed Low jumper reliably. Physical removal is mandatory for the switchable build. Never drive GPIO42 against a fitted jumper; this can electrically short the output to a supply rail.

## Firmware sequence
- GPIO42 Low: read RMS/CT/frequency, verify write/read/restore of DMACtrl, configure selected waveform format.
- Disable ESP32 SPI master and put the pins into input-safe state. Initialise ESP32 SPI slave, queue receive buffers.
- GPIO42 High: ATM90E36A sends interleaved raw voltage/current samples; capture throughput and waveform data.
- GPIO42 Low: the chip stops after the current group. Wait at least 125 us; ensure outstanding receive transactions are accounted for.
- Reinitialise ESP32 SPI master, restore saved DMACtrl, verify RMS/CT readings and register read/write.

If the capture stalls, keep GPIO42 Low and reboot before retrying; do not initialise a master on an active ATM transmitter.

For an equal-format comparison (JP9 removed), run `cap24 three 4 3 0`. Then disconnect all power, fit JP9 High, use the **dma_passive** build, cold power-cycle, and run `passive 3 0`. Both target the six-channel, 24-bit, divider-4 format. To compare ESP FIFO against ESP GDMA, use `cap three 4 3 0` (32-bit slots). These are not identical payload sizes: report rates with the frame format.

## Physical header orientation and defaults

PM0/JP14 and PM1/JP17 have pin 1 at the bottom in the board view; High / Normal uses their bottom pairs, pins 1-2. JP9 has pin 1 at the top in its separate visual table. The PCB line bars mark default positions. For firmware-controlled SPI/DMA, JP9 is completely removed instead of using its fixed SPI default.
