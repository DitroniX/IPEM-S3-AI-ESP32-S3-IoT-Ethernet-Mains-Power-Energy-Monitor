# DMA examples — IPEM S3-AI

**Firmware suite 0.1.0-wip.1.** [Firmware example revision history](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/_files/VERSION.md/). Send `version` to read the board identifier.

[Transformer analysis and plots](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis) · [Dedicated transformer utility in Tools](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/Transformer-Analysis/) · [Saved test data and settings](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/AC-Mains-Transformer-Analysis/)


[Transformer comparison and automatic voltage calibration](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison) — live OWON or fixed reference, shared three-channel calibration, voltage-only snapshots and recorded PGA/register settings.

- [Set up your computer](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup) — start with a Windows PC or Mac and no development software.
- [Download DMA tools and examples (ZIP)](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/IPEM-S3AI-DMA.zip) — DMA firmware, shared code, PC tools and instructions in one self-contained development section. Keep its folders together.

## Complete firmware tree

The tree includes the firmware examples, shared code, PC tools, documentation and published test evidence.

<!-- ditronix-project-tree -->
```text
DMA/
├── WIP/
│   ├── common/
│   │   ├── atm_core.h
│   │   └── version.h
│   ├── docs/
│   │   ├── CODE_TOUR.md
│   │   ├── COMPUTER_SETUP.md
│   │   ├── ENCODING_AND_GRAPHICS_RULES.md
│   │   ├── GETTING_STARTED_DMA.md
│   │   ├── JP9_MODE_CONTROL.md
│   │   └── PROTOCOL.md
│   ├── ESPHome/
│   │   ├── esphome_wip.h
│   │   ├── ha-dashboard.yaml
│   │   ├── ipem-dma-passive.yaml
│   │   ├── ipem-dma-switchable.yaml
│   │   ├── ipem-register.yaml
│   │   └── README.md
│   ├── examples/
│   │   ├── MEASURED_adc_only_usb_analysis.json
│   │   ├── MEASURED_adc_only_usb_metadata.json
│   │   ├── MEASURED_adc_only_usb_summary.json
│   │   ├── MEASURED_adc_only_usb_waveform.png
│   │   ├── MEASURED_adc_only_usb_waveforms.csv
│   │   ├── MEASURED_analysis.json
│   │   ├── MEASURED_dma_rates.png
│   │   ├── MEASURED_loaded_ct1_analysis.json
│   │   ├── MEASURED_loaded_ct1_metadata.json
│   │   ├── MEASURED_loaded_ct1_summary.json
│   │   ├── MEASURED_loaded_ct1_waveform.png
│   │   ├── MEASURED_loaded_ct1_waveforms.csv
│   │   ├── MEASURED_rectifier_feed_comparison.png
│   │   ├── MEASURED_serial_waveform.png
│   │   ├── MEASURED_spi_rates.png
│   │   ├── MEASURED_voltage_harmonics.csv
│   │   ├── MEASURED_voltage_harmonics.png
│   │   ├── MEASURED_waveform_summary.json
│   │   ├── MEASURED_waveforms.csv
│   │   ├── SYNTHETIC_nilm_comparison.csv
│   │   └── theoretical_speed.png
│   ├── PC/
│   │   ├── analyze_waveform.py
│   │   ├── graphs.py
│   │   ├── nilm.py
│   │   ├── README.md
│   │   ├── receive.py
│   │   ├── requirements.txt
│   │   ├── serial_capture.py
│   │   ├── serial_waveform.py
│   │   ├── test_protocol.py
│   │   └── waveform.py
│   ├── PlatformIO/
│   │   ├── src/
│   │   │   └── main.cpp
│   │   └── platformio.ini
│   ├── validation/
│   │   ├── BUILD_VALIDATION.md
│   │   ├── check_text_encoding.py
│   │   ├── LAB_VALIDATION_2026-12-25.md
│   │   └── test_text_encoding.py
│   └── README.md
├── README.md
└── VERSION.md
```
<!-- /ditronix-project-tree -->


The S3 repository is the canonical home for the DMA firmware, including the Arduino-framework PlatformIO example and ESPHome variants. Examples will expand here as they are validated.

- [DMA Basics: setup, PM0/PM1 Normal mode and the visual JP9 guide](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode)
- [DMA Examples and Testing: upload, measured output and waveform analysis](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples)
- [WIP example source and instructions](WIP/)
- [Home Assistant / ESPHome context](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI)

All examples are grouped here rather than split across the existing board Arduino and PlatformIO collections. The switchable Arduino-framework example has unloaded physical test results; ESPHome hardware validation remains pending.
