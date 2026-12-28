# IPEM S3-AI BLE Data Transfer

[Bluetooth LE overview](https://docs.ditronix.net/projects/ipem-s3-ai/BLE) · [Simple Ping-Pong](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Basics/) · [Version and test results](VERSION.md)

**Example 0.1.0-dev.1.** Transfer a **256 KiB binary stream** between two IPEM S3-AI boards. Check the complete byte count and CRC32, then report useful payload bytes per second.

[Download the Data Transfer ZIP](../IPEM-S3AI-BLE-Data-Transfer.zip).

This is a separate application from the short Ping-Pong exercise. It shows how a larger body of data travels in blocks. The test uses an original, repeatable byte pattern, so it needs no media file, SD card or large RAM buffer.

## What it demonstrates

- One board is the **central/sender**; the other is the **peripheral/receiver**.
- The sender requests a **247-byte ATT MTU** and uses the negotiated value.
- Each data block contains a transfer identifier, absolute byte offset and payload.
- A block carries up to **235 useful bytes** with a 247-byte MTU. Smaller negotiated MTUs reduce the payload automatically.
- The receiver rejects an unexpected offset or transfer identifier.
- A final reply confirms the byte count and CRC32 of the complete stream.
- The sender prints elapsed time and payload bytes/s.

All Bluetooth data ultimately travels in packets. This example assembles and verifies a larger application-level stream rather than exchanging individual text messages.

## Install and upload

1. Use two IPEM S3-AI boards, USB data cables and a Windows or Mac computer.
2. Install Arduino IDE and Espressif's ESP32 board package **2.0.17**. Its BLE library is included.
3. Keep the example folder together and open **BLE_Data_Transfer.ino**.
4. Select **ESP32S3 Dev Module** and the receiver's port.
5. Leave `IPEM_TRANSFER_CENTRAL` at **0** in `transfer_config.h`, then upload.
6. Change that setting to **1**, select the sender's port and upload again.
7. Open the serial outputs at **115200 baud**. A transfer starts automatically after connection.

Save the existing firmware before replacing it. For this communication-only bench example, use USB power with sensing inputs and loads off. The application does not access the ATM90E36A, DMA, Ethernet or microSD.

After completion, a fresh USER press on the **sender** requests another transfer. Do not hold USER during reset, as that enters the bootloader.

### Optional PlatformIO

```powershell
pio run -e data_receiver --target upload --upload-port COM11
pio run -e data_sender --target upload --upload-port COM3
```

Use your actual ports. Mac ports typically appear under `/dev/cu.…`. The PlatformIO role flags override the default role in the header.

## Read the result

The sender prints `TRANSFER START`, periodic byte progress, then either `TRANSFER PASS` or `TRANSFER FAIL`. The receiver prints its own `RECEIVE PASS` or `RECEIVE FAIL`.

| Output field | Meaning |
| --- | --- |
| `bytes` | Useful binary bytes transferred; 262144 bytes equals 256 KiB. |
| `elapsed_ms` | End-to-end transfer duration in milliseconds, including application start/final replies. |
| `payload_Bps` | Useful stream bytes divided by elapsed seconds. This excludes headers and radio overhead. |
| `mtu` | Negotiated ATT maximum transmission unit. |
| `chunk` | Maximum useful data bytes in each application data block. |
| `crc` | Final CRC32 in hexadecimal. Both ends must agree. |

Multiply bytes/s by **8** for payload bits/s, or divide bytes/s by **1024** for KiB/s. The boards' serial logs provide the result; no OLED is required.

The CRC32 detects accidental data corruption. It does not authenticate the peer or encrypt the content. This starter does not configure pairing or bonding.

## Why this is not the radio's maximum rate

This implementation uses **GATT writes with a response**, one block at a time. That makes the first example easier to follow and check, but adds round-trip overhead. It does not configure a tuned 2M PHY bulk-data path.

The [BLE overview](https://docs.ditronix.net/projects/ipem-s3-ai/BLE#how-fast-is-bluetooth-le) distinguishes the S3's radio capability, Espressif's tuned benchmark and the measured result of these examples. Useful throughput depends on MTU, connection interval, acknowledgement method, radio conditions and the application.

### Measured two-board results

| Direction | Stream | Elapsed | Useful payload | Integrity |
| --- | --- | --- | --- | --- |
| Board 102 to board 104 | 256 KiB | 56.498 s | 4639.81 bytes/s | PASS |
| Board 104 to board 102 | 256 KiB | 56.548 s | 4635.70 bytes/s | PASS |

Both negotiate MTU **247** and use **235-byte payload blocks**. Both ends agree on CRC32 **40833f98**, which also matches an independent PC calculation.

This is about **4.53 KiB/s**, or **37.1 kbit/s** of useful data, in this acknowledged-write implementation. These two transfers do not establish the maximum sustainable BLE throughput. No range or congested-radio test is claimed.

## Could it transfer an MP3?

An MP3 file is a sequence of bytes, so a similar transport can carry it. This example supplies a generated byte stream and verifies it incrementally; it **does not save a received file or decode/play audio**.

For perspective, a 128 kbit/s compressed stream needs about 16,000 bytes/s before application overhead. This simple measured implementation does not sustain that playback rate; an offline file can still be copied more slowly. Faster streaming needs a separately tuned and measured transport.

To make a file-transfer application, replace the generator with a file reader and the receiving sink with checked file writes. Keep explicit file length, transfer identity, integrity checks, storage limits and interrupted-transfer handling. File transport is separate from Bluetooth audio profiles and playback hardware.

## Change the test

- `TRANSFER_BYTES` selects the stream size; the supplied receiver accepts up to **1 MiB**.
- `MAX_RECEIVE_BYTES` bounds the receiver's accepted transfer length.
- Service and characteristic UUIDs must match on both boards. They differ from the Ping-Pong example's identifiers.
- The heartbeat pulses about every two seconds. Scanning and blocking GATT operations can delay it.
- Dim amber means waiting, green means connected, and a blue cue marks a completion reply. Use the serial PASS/FAIL result to judge integrity.
- A three-second application-reply timeout and a three-minute overall timeout stop stalled tests.

Only one transfer is active at a time. A failed or interrupted stream must be restarted; this starter does not resume a partial file.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
BLE_Data_Transfer/
├── BLE_Data_Transfer.ino
├── LICENSE
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
├── transfer_config.h
└── VERSION.md
```
<!-- /ditronix-project-tree -->

[Bluetooth LE Wiki](https://docs.ditronix.net/projects/ipem-s3-ai/BLE) · [BLE Scanner](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Scanner/)

DitroniX.net
