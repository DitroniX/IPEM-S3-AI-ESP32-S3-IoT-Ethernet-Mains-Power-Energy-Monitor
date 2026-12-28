# IPEM S3-AI DMX Frame and Channel Throughput

[DMX overview and connections](https://docs.ditronix.net/projects/ipem-s3-ai/DMX-Lighting-Control) · [Version and test status](VERSION.md)

**Example 0.1.0-dev.1 - verified two-board bench example.**

Measure a standard-rate DMX burst using a numbered, integrity-checked test pattern. This is separate from arbitrary high-baud RS485 traffic: the DMX line stays at250kbit/s with standard framing.

## Try it

Upload a receiver and controller. On the **receiver's Serial Monitor**:

```text
slots 512
reset
```

Then on the **controller's Serial Monitor**:

```text
run 500 512
```

The controller starts at a 20 Hz refresh (`period 50000`). To test faster updates, send `period <microseconds>` on the controller before `run`; choose a verified setting from the bench table below. The driver still needs time to serialize the whole packet.

After `DMX_SENT`, request `stats` from the receiver. Compare its received count and integrity counters with the requested burst. Keep controller and receiver slot settings matched.

The fixture permits 24-512 data slots. It reserves the first four slots for a sequence and the last four for CRC32. This CRC is **our application test data**, not a checksum automatically added by ordinary DMX.

## Read the measurement

- `received_frames` and `sent_frames` distinguish the two directions; plain DMX has no acknowledgement.
- `frames_per_second` comes from receiver completion timestamps.
- `slot_Bps` counts DMX channel bytes; `fixture_data_Bps` subtracts the eight test-metadata slots.
- `sequence_gaps`, `sequence_backwards`, `crc_bad` and `pattern_bad` check the test stream.
- Full512-slot operation is roughly44frames/s under standard timing; shorter frames permit faster updates. The benchmark records its configured slots, timing and actual observed rate.

The minimum24-slot fixture and its standard-rate serialization keep short test packets above the minimum break-to-break period. Do not raise DMX baud to claim a higher DMX rate; that would be a different RS485 protocol.


## Setup

1. Start with the two-board USB-powered test link, with sensing inputs and current loads off.
2. With power disconnected, connect **A to A, B to B and GND to GND** for this two-IPEM-board bench example. Do not cross A and B. For other equipment, follow [DMX audio and lighting connections](https://docs.ditronix.net/projects/ipem-s3-ai/DMX-Lighting-Control) and its documented polarity and termination.
3. Install Arduino IDE and Espressif's ESP32 board package **2.0.17**.
4. Install **esp_dmx 4.1.0** from Library Manager. The optional PlatformIO build pins its official source revision.
5. Open this folder's `.ino` file, keeping its headers beside it. Select **ESP32S3 Dev Module** and the correct USB port.
6. `IPEM_DMX_CONTROLLER=0` builds a receiver; `1` builds a controller where that role is provided. Upload one role to each board.
7. Open Serial Monitor at **115200 baud**, with Newline enabled.

The DMX port uses **UART1: TX17, RX18 and direction45**. Its driver handles **250kbit/s, 8N2, Break and Mark After Break**. The USB console's baud rate is separate.

This S3 RS485 interface is non-isolated. Read the interface guide before connecting equipment beyond the dedicated two-board bench. These examples control only the peer board's dim RGB; DMX carries equipment-control values, not audio samples.

## Common commands and indicators

Send these through **Serial Monitor**, not PowerShell:

```text
version
stats
reset
```

- The status LED gives a brief heartbeat about every two seconds. Driver waits can delay it.
- RGB is dim. Control mode displays the requested colour; diagnostic modes show waiting/activity.
- No OLED output is provided; use the serial fields to identify the current application and result.
- Preserve your original firmware before uploading these standalone applications.

`configured_break_us` and `configured_mab_us` report the driver's transmitter settings. They are not independent measurements of the received waveform. A no-data timeout while no controller is sending is expected; it is not a confirmed hardware fault.

Library: [esp_dmx](https://github.com/someweisguy/esp_dmx), MIT licensed. This is ordinary DMX; RDM discovery requires separate explicit support.

## Optional PlatformIO

The pinned `platformio.ini` provides **receiver / controller** environments. For example, run this in a **PowerShell/PlatformIO terminal**, using your actual port:

```powershell
pio run -e receiver --target upload --upload-port COM11
```

The controller variant, where provided, uses `-e controller`. Mac uses the corresponding `/dev/cu.…` device.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
DMX_Throughput/
├── dmx_app.h
├── dmx_config.h
├── DMX_Throughput.ino
├── integrity.h
├── LICENSE
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->


## Our two-board bench results

We use the same revision 104/revision 102 pair with **250,000 bit/s, 8N2**, a configured 176 us Break and 12 us Mark After Break. No metering inputs or loads are needed.

- Controller/receiver: the receiver verifies the three requested RGB slot values.
- Receive-only monitor: the three-slot stream and its channel values are verified.
- Throughput: both directions pass the deterministic pattern, sequence and CRC checks below, with received frame counts matching the requested counts.

| Data slots | Frames checked | Requested period (us) | Received frames/s | Fixture data KiB/s | Check |
| --- | --- | --- | --- | --- | --- |
| 24 | 5,000 in each direction | 1,500 | 654.46-654.55 | 10.23 | PASS |
| 128 | 500 in each direction | 1,204 | 164.93 | 19.33 | PASS |
| 512 | 500 in each direction | 1,204 | 43.53 | 21.43 | PASS |

DMX remains at its standard line rate. Shorter packets allow a faster frame refresh; full 512-slot packets take longer. The throughput fixture reserves eight slots for sequence and CRC, so useful fixture bytes per frame equal **slots minus 8**. That is our test payload, not a native DMX checksum. These bounded tests do not certify third-party fixtures, long cables or a complete stage installation.

Break/MAB figures are driver settings, not independent oscilloscope measurements. Ordinary DMX has no acknowledgement or automatic fixture discovery; RDM is a separate extension.

At more aggressive short-packet refresh settings, this driver/application combination can miss frames. We retain the reliable bounded settings above rather than treating the fastest attempted setting as a pass. The application defaults to a modest **20 Hz** refresh (`period 50000`); the throughput controller's `period` command is an explicit stress-test adjustment. This observation does not establish a transceiver or board fault.

[Download this complete example](../IPEM-S3AI-DMX-Throughput.zip) · [All Arduino examples](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/)

DitroniX.net
