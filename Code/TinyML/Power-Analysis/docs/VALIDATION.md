# Validation status

The acquisition and trained-model checks below use **0.1.0-dev.1**. The later display-setting checks use **0.1.0-dev.4**; see the [revision history](../VERSION.md) and [display-setting validation](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/DISPLAY_THRESHOLD_VALIDATION.json).

- ESP32-S3 target compilation: passed; detailed final build evidence is retained with the private bench session.
- Real native TensorFlow Lite Micro execution: passed for the untrained graph and a separately labelled synthetic trained fixture. The fixture is not bench data.
- RMS units, zero-input handling, non-overlapping windows, invalid data, polling gaps and millisecond wrap: host checks passed.
- Training rejects failed capture manifests and reused training/evaluation sessions: passed.
- Physical inputs-off stage: 15/15 valid snapshots, no-voltage and untrained-model suppression passed. OLED detected at 0x3C; Ethernet DHCP and actual dashboard/API reads passed.
- HTTP home/data/settings/health, 404/405 handling and a bounded incomplete-client test passed; meter polling continued.
- Actual dashboard light/dark/mobile layouts checked. Its two printed pages retain DitroniX.net at bottom left.
- Voltage-only stage: 12/12 valid snapshots; approximately 242.60/242.69/242.92 V and 49.96 Hz, consistent with the user-provided 242.7 V DMM reading. No gain/scaling adjustment applied.
- Training/evaluation completed with 18 training windows and 18 separate-session evaluation windows. Model and current threshold each recognise all 18 evaluation windows for this one known resistive load.
- The actual exported model also passes real TFLM native replay of the 18 physical evaluation windows. A separate synthetic midpoint tests Unknown rejection and is not added to the physical evaluation count.
- Deployed-model tests passed: no-input inference suppression, Idle with voltage only, Running with the resistor on, exact model hash and settings identifier matching.
- Final dashboard wording is verified live: A small model running on the IPEM S3-AI. OLED detection and actual pre-training/no-input photographs are retained without changing their readings.

## Register checks and display settings

Each register read is checked against ATM90E36A LastSPIData, address 0x0F. Raw RMS words and mismatch/retry counters are available in serial/API snapshots.

The user voltage cutoff applies after register gain and software scaling. Raw values, current readings and model features remain separate from the displayed voltage. The original idle/running deployment records and subsequent display-setting checks identify their firmware versions separately.

The [manufacturer's application note](https://www.microchip.com/content/dam/mchp/documents/OTH/ApplicationNotes/ApplicationNotes/Atmel-46104-SE-M90E36A-ApplicationNote.pdf) describes the SPI readback check.

The recorded evidence retains:

1. Inputs-off baseline, register settings, firmware/model identity and port details.
2. Verified voltage-only measurements, reference method and multipliers.
3. Known load identity and independent or explicitly approximate reference readings.
4. Separate labelled training and evaluation sessions with hashes.
5. PC evaluation, threshold comparison and unknown results.
6. Actual deployed-model known-state checks, with OLED and web output.
7. Network interruptions, invalid-input handling and stale-data behaviour.

The first development build reads an already configured E36. A full meter initialization/calibration workflow is separate and must not silently inherit an undocumented prior bench setup.

## Related TinyML pages

[Firmware and training instructions](../README.md) · [E36 Integration](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-E36-Integration) · [Test Summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary) · [Recorded results](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/)

DitroniX.net
