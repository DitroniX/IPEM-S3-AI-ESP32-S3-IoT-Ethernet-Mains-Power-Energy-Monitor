# TinyML examples - IPEM S3-AI

Start with [TinyML Getting Started](Getting-Started/). It explains the terms, installation, upload, serial commands and example results from a small model.

TinyML means running a small machine-learning model on a microcontroller. This section keeps each example's firmware, model, instructions and outputs together. Arduino and PlatformIO use the same sketch in the first example.

| Example | What you learn |
|---|---|
| [Getting Started](Getting-Started/) | Run an existing sine model, enter a number and compare the prediction with the mathematical result. No mains input or DMA capture is needed. |

[TinyML basics guide](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Complete code index](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/) · [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode)

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
TinyML/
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
├── IPEM-S3AI-TinyML-Getting-Started.zip
└── README.md
```
<!-- /ditronix-project-tree -->

DitroniX.net
