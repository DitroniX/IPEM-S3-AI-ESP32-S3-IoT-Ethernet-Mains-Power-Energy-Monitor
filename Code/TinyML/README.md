# TinyML Code & Tools - IPEM S3-AI

[![TensorFlow](assets/TensorFlow-Official-Logo.svg)](https://www.tensorflow.org/lite/microcontrollers)

Start with [TinyML Getting Started](Getting-Started/). It explains the terms, installation, upload, serial commands and example results from a small model.

TinyML means running a small machine-learning model on a microcontroller. This section keeps each example's firmware, model, instructions and outputs together. Arduino and PlatformIO use the same sketch in the first example.


![TinyML Code and Tools workshop: firmware, models, PC tools and guides](assets/TinyML-Code-and-Tools.png)

| Example | What you learn |
|---|---|
| [Getting Started](Getting-Started/) | Run an existing sine model, enter a number and compare the prediction with the mathematical result. No mains input or DMA capture is needed. |
| [Power Analysis](Power-Analysis/) | Read the E36 by SPI, view OLED/Ethernet output, then train and validate a two-state model. Bench-tested with one known resistive load; includes separate training/evaluation records. |

[TinyML basics guide](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Complete code index](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/) · [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode)

Revision history: [Getting Started](Getting-Started/VERSION.md) · [Power Analysis](Power-Analysis/VERSION.md).

## Follow the TinyML guides

- [Basics](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics): start with a typed number and a small sine model.
- [Power Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current): use real E36 measurements and the OLED/Ethernet outputs.
- [E36 Integration](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-E36-Integration): follow the code's measurement, feature and model paths.
- [Test Summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary): review what we test and what the results establish.
- [Recorded results](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/): inspect the separate training/evaluation sessions, settings and downloads.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
TinyML/
├── assets/
│   ├── BRAND_SOURCES.json
│   ├── ILLUSTRATIONS.json
│   ├── README.md
│   ├── TensorFlow-Official-Logo.svg
│   ├── TinyML-Code-and-Tools-Prompt.md
│   └── TinyML-Code-and-Tools.png
├── Getting-Started/
│   ├── docs/
│   │   ├── CODE_GUIDE.md
│   │   ├── MODEL_AND_LICENCES.md
│   │   ├── OUTPUT.md
│   │   └── VALIDATION.md
│   ├── examples/
│   │   ├── BOARD_VALIDATION.json
│   │   ├── board-output.txt
│   │   ├── board-sine-comparison.png
│   │   ├── board-sweep.csv
│   │   ├── HOST_VALIDATION.json
│   │   ├── host-output.txt
│   │   ├── host-sweep.csv
│   │   ├── ILLUSTRATION_PROVENANCE.json
│   │   ├── IPEM-S3AI-TinyML-OLED-Demonstration.jpg
│   │   ├── README.md
│   │   ├── sine-model-comparison.png
│   │   ├── TinyML-Illustration-Prompt.md
│   │   └── TinyML-Training-and-Inference.png
│   ├── LICENSES/
│   │   ├── Apache-2.0.txt
│   │   └── GyverOLED-MIT.txt
│   ├── scripts/
│   │   ├── build_host.py
│   │   ├── create_archive.py
│   │   ├── plot_output.py
│   │   ├── requirements-plot.txt
│   │   └── verify_output.py
│   ├── tests/
│   │   ├── host/
│   │   │   ├── Arduino.h
│   │   │   ├── main.cpp
│   │   │   └── Wire.h
│   │   └── README.md
│   ├── TinyML_Sine/
│   │   ├── model.h
│   │   ├── README.md
│   │   └── TinyML_Sine.ino
│   ├── BUILD_VALIDATION.json
│   ├── LICENSE
│   ├── MODEL_PROVENANCE.json
│   ├── PACKAGE_MANIFEST.json
│   ├── platformio.ini
│   ├── README.md
│   └── VERSION.md
├── Power-Analysis/
│   ├── docs/
│   │   ├── MODEL.md
│   │   ├── OUTPUT.md
│   │   ├── SCALING.md
│   │   └── VALIDATION.md
│   ├── examples/
│   │   ├── bench-model/
│   │   │   ├── model_data.h
│   │   │   ├── model_report.json
│   │   │   ├── model.tflite
│   │   │   └── README.md
│   │   ├── ILLUSTRATIONS.json
│   │   ├── README.md
│   │   ├── TinyML-E36-Integration-Prompt.md
│   │   ├── TinyML-E36-Integration.png
│   │   ├── TinyML-Power-Analysis-Flow.png
│   │   ├── TinyML-Power-Analysis-Illustration-Prompt.md
│   │   ├── TinyML-Test-Summary-Prompt.md
│   │   └── TinyML-Test-Summary.png
│   ├── include/
│   │   ├── board_config.h
│   │   ├── dashboard_html.h
│   │   ├── meter_spi.h
│   │   ├── model_data.h
│   │   ├── model_report.json
│   │   ├── model_runner.h
│   │   ├── model.tflite
│   │   └── power_math.h
│   ├── scripts/
│   │   ├── capture.py
│   │   ├── create_archive.py
│   │   ├── embed_dashboard.py
│   │   ├── requirements-model.txt
│   │   └── train_model.py
│   ├── src/
│   │   └── main.cpp
│   ├── tests/
│   │   ├── README.md
│   │   ├── replay_model.cpp
│   │   ├── test_dashboard.mjs
│   │   ├── test_math.cpp
│   │   └── test_model.cpp
│   ├── web/
│   │   └── dashboard.html
│   ├── BUILD_VALIDATION.json
│   ├── LICENSE
│   ├── PACKAGE_MANIFEST.json
│   ├── platformio.ini
│   ├── README.md
│   └── VERSION.md
├── IPEM-S3AI-TinyML-Getting-Started.zip
├── IPEM-S3AI-TinyML-Power-Analysis.zip
└── README.md
```
<!-- /ditronix-project-tree -->

DitroniX.net

*TensorFlow, the TensorFlow logo and any related marks are trademarks of Google Inc.*
