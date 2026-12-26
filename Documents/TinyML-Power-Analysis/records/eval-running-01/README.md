# Evaluation: running — known resistive load

We record the same IPEM S3-AI and CT1 setup with voltage present and the test load **running**. The load is nominally 180 ohms, made from two parallel 360-ohm BR200W360 resistors.

- Role: **evaluation**. These separate-session windows are held back from fitting the model.
- Clean, non-overlapping windows: **9**.
- Each window: eight half-second RMS register polls, approximately four seconds.
- Mean voltage across these windows: **240.964 V**.
- Mean current: **1.364078 A**, with the documented software multiplier applied once.
- Settings identifier: **6179cc44**. The full gain words and multipliers are in settings.json.

The first ten seconds settle before accepted windows. We use separate recording sessions for training and evaluation; this remains a small, single-bench test of one known resistive load, not general appliance recognition.

[Feature CSV](features.csv) · [Register settings](settings.json) · [Capture manifest](capture.json) · [Raw serial log](serial.log)

[Test Summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary) · [Compare all sessions](../../README.md) · [Full practical guide](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current) · [Firmware and tools](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Power-Analysis/)

DitroniX.net
