# Recorded resistive-load bench model

This model is trained for **one known resistive load**, using the documented IPEM S3-AI, CT1 and measurement configuration.

- Model: 796-byte float TensorFlow Lite graph, FullyConnected + Softmax.
- Training: 18 non-overlapping windows, nine idle and nine running.
- Evaluation: separate repeated sessions, nine idle and nine running; all recognised in this limited test.
- Threshold baseline: also recognises all 18 evaluation windows.
- Required measurement settings identifier: `6179cc44`.
- Model hash and full transforms: [model report](model_report.json).
- Model file: [model.tflite](model.tflite); firmware representation: `model_data.h`.

The normal build uses the untrained template or your own model in `include/model_data.h`. Select `tinyml_power_bench` explicitly to reproduce this bench model. A matching settings identifier alone does not identify a physical CT, transformer or appliance; use the recorded hardware and calibration too.

The actual deployed model reports the expected Idle and Running states. This does not establish general appliance recognition or independent calibration.

[Recorded data and settings](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/) · [Use the example](../../README.md) · [Test summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary)

DitroniX.net
