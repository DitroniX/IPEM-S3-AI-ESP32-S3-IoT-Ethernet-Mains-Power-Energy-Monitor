# IPEM S3-AI tools

**Utilities for board setup, testing and analysis.**

Tools contains task-focused utilities for configuring, checking and understanding a board or its connected hardware. It sits alongside the Arduino, DMA and PlatformIO example areas. Each tool keeps its firmware, PC helpers and instructions together.

The first utility focuses on **transformer comparison and calibration**. SPI register access and DMA waveform capture support that task; it is not primarily a DMA demonstration. Further tools can be added here as they are developed and tested.

| Utility | What it does |
|---|---|
| [Transformer Analysis](Transformer-Analysis/) | Compares low-voltage AC sensing transformers, calibrates voltage scaling and saves voltage waveforms, settings and reference information. |
| [SPI, DMA and microSD logging](SPI-DMA-microSD/) | Reads metering registers, captures bounded waveforms, then writes and verifies files on the shared-bus card. |

[Transformer utility ZIP](IPEM-S3AI-Transformer-Analysis.zip) | [Download the logging tool ZIP](IPEM-S3AI-SPI-DMA-microSD.zip) or read the [microSD guide](https://docs.ditronix.net/projects/ipem-s3-ai/MicroSD).

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
Tools/
├── SPI-DMA-microSD/
│   ├── include/
│   │   ├── atm_core.h
│   │   ├── logger_version.h
│   │   └── version.h
│   ├── PC/
│   │   ├── capture_logger.py
│   │   └── requirements.txt
│   ├── src/
│   │   └── main.cpp
│   ├── .gitignore
│   ├── DRIVER_PROVENANCE.md
│   ├── LICENSE
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_MANIFEST.json
│   ├── VALIDATION.md
│   └── VERSION.md
├── Transformer-Analysis/
│   ├── docs/
│   │   ├── BOARD_COMPATIBILITY.md
│   │   ├── CALIBRATION.md
│   │   ├── CODE_GUIDE.md
│   │   ├── SERIAL_COMMANDS.md
│   │   └── VALIDATION.md
│   ├── include/
│   │   ├── atm_core.h
│   │   ├── transformer_analysis.h
│   │   ├── transformer_oled.h
│   │   └── version.h
│   ├── lib/
│   │   └── GyverOLED/
│   │       ├── src/
│   │       │   ├── charMap.h
│   │       │   ├── GyverOLED.h
│   │       │   ├── icons_7x7.h
│   │       │   └── icons_8x8.h
│   │       ├── library.properties
│   │       └── LICENSE
│   ├── PC/
│   │   ├── _version.py
│   │   ├── analyze_waveform.py
│   │   ├── capture_diagnostic.py
│   │   ├── plot_residual.py
│   │   ├── plot_transformers.py
│   │   ├── plot_voltage_channels.py
│   │   ├── requirements.txt
│   │   ├── restore_settings.py
│   │   ├── serial_waveform.py
│   │   ├── transformer_compare.py
│   │   ├── transformer_record.py
│   │   └── transformer_reference.py
│   ├── scripts/
│   │   ├── create_source_archive.py
│   │   └── update_firmware_tree.py
│   ├── src/
│   │   └── transformer_compare.cpp
│   ├── tests/
│   │   ├── stubs/
│   │   │   ├── Arduino.h
│   │   │   └── atm_core.h
│   │   ├── test_restore_settings.py
│   │   ├── test_transformer.cpp
│   │   └── test_transformer_reference.py
│   ├── .gitignore
│   ├── LICENSE
│   ├── PACKAGE_MANIFEST.json
│   ├── platformio.ini
│   ├── README.md
│   ├── SOURCE_PROVENANCE.json
│   └── VERSION.md
├── IPEM-S3AI-SPI-DMA-microSD.zip
├── IPEM-S3AI-Transformer-Analysis.zip
└── README.md
```
<!-- /ditronix-project-tree -->

Read the chosen utility's README before connecting or uploading. Board pins, metering ICs, dividers and input limits differ across monitors.

[AC Mains Transformer Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) shows the measured results and example outputs.

DitroniX.net
