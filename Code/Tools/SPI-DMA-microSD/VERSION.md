# SPI / DMA / microSD logger revisions

## 0.1.0-dev.3 - development, bench checks passed

- Uses direct exclusive fopen creation compatible with the bundled FAT VFS, avoiding fdopen's unsupported descriptor-flag query.
- Improves operation-specific diagnostics and tests that duplicate CHECK.BIN creation is rejected.
- Production 104: one SPI-only log and five SPI/DMA/SD logs pass. All card probes, raw/CSV readbacks and post-SD SPI restorations pass. Total 8,056 DMA frames, zero reported length/padding failures.
- Buffered export verifies 1,611 frames. Original TinyML is restored and serial output verified after the batch;102 is untouched.

## 0.1.0-dev.2 - development

- SD-first initialization before other traffic,400 kHz clock, capacity/free-space/reserve checks and write/read probe.
- Cold-start card initialization passes. First probe encounters an unsupported descriptor operation; logging stops and SPI returns correctly.

## 0.1.0-dev.1 - development

- Initial staged SPI snapshots, bounded200 ms DMA capture and SD file writing on the shared bus.
- Initial card initialization times out before file access; no format attempted. SPI recovers and TinyML is restored after that trial.

DitroniX.net
