# microSD logging sample data

This sample accompanies the [SPI, DMA and microSD logging guide](https://docs.ditronix.net/projects/ipem-s3-ai/SPI-DMA-microSD-Logger) and the [logging utility](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/SPI-DMA-microSD/).

The capture uses AC voltage sensing with the CT load off. Values are uncalibrated ADC counts, not volts or amps. The time axis uses the nominal 8 kHz sample-group rate; accepted-frame indices do not independently prove ADC continuity.

| File | Contents |
| --- | --- |
| [Waveform CSV](spi-dma-microsd-verified-export.csv) | Final 1,611-frame buffered export, obtained after saved binary/CSV read-back and SPI restoration checks. |
| [Settings](SETTINGS.json) | Board routing, capture format, nominal rate, card clock and verification scope. |
| [V1 waveform](spi-dma-microsd-v1-verified.png) | Plot of the saved V1 counts. |

![Verified V1 waveform](spi-dma-microsd-v1-verified.png)

[Download the complete sample pack](MicroSD-Logging-Results.zip).

Plot V1_counts against nominal_offset_us / 1000 to reproduce the waveform. I1_counts, I2_counts and I3_counts are also present, but no current load is applied during this capture.

The six-run batch comprises one SPI-only log and five bounded DMA-then-SD logs. The sample CSV is the last verified buffered export, not every file from all six runs. Raw binary and waveform CSV read-backs pass for all five captures. This is burst logging with gaps, not simultaneous gap-free capture and card writing.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
MicroSD-Logging/
├── MicroSD-Logging-Results.zip
├── README.md
├── SETTINGS.json
├── spi-dma-microsd-v1-verified.png
└── spi-dma-microsd-verified-export.csv
```
<!-- /ditronix-project-tree -->

DitroniX.net
