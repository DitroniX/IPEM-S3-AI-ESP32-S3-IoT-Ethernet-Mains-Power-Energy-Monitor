# IPEM S3-AI BLE Basics

[Bluetooth LE overview](https://docs.ditronix.net/projects/ipem-s3-ai/BLE) · [Arduino examples](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/) · [Version and test status](VERSION.md)

**Example 0.1.0-dev.1.** Use two IPEM S3-AI boards to send a small message and reply over Bluetooth Low Energy. One source folder builds either role.

[Download the BLE Basics ZIP](../IPEM-S3AI-BLE-Basics.zip), then extract it before opening the sketch.

- The **peripheral** advertises a service and receives `PING 1`.
- The **central** finds that service, connects and sends the message.
- The peripheral replies `PONG 1` by notification.
- The central checks that the reply's sequence matches the request.

This is a communication exercise. It does not read the ATM90E36A, acquire DMA, connect to a broker or send power readings. No Wi-Fi or Ethernet is needed.

## What you need

- Two IPEM S3-AI boards and USB data cables.
- A Windows or Mac computer with Arduino IDE, or optional PlatformIO.
- Espressif's ESP32 Arduino board package **2.0.17**, which includes this example's BLE library.
- USB power only, with sensing inputs and loads off for the bench exercise.

Use the documented core version: BLE APIs differ between Arduino-ESP32 releases. You do not need a separate generic ArduinoBLE library for this sketch. Save any existing firmware/configuration before replacing it.

## Upload the peripheral

1. Keep this folder together and open **BLE_Basics.ino** in Arduino IDE.
2. Select **ESP32S3 Dev Module** and the first board's port.
3. Leave `IPEM_BLE_CENTRAL` at **0** in `ble_config.h`.
4. Upload. Open Serial Monitor at **115200 baud**.
5. Look for `Role PERIPHERAL. Advertising the example service.`

## Upload the central

1. Change `IPEM_BLE_CENTRAL` to **1**.
2. Select the second board's port carefully, then upload.
3. Open its serial output at **115200 baud**.
4. It scans for the example service, connects and requests notifications.
5. A request/reply exchange starts approximately every five seconds.

Changing the source setting does not change firmware already uploaded to the first board. Both boards need the same service and characteristic UUIDs. These identifiers are supplied in `ble_config.h`.

## Expected output

The following illustrates a successful exchange; see the version notes for actual bench-test status.

**Central:**

```text
Role CENTRAL. Looking for the example peripheral.
Central: service found; notifications requested.
TX PING 1
RX PONG 1 | matched replies 1
TX PING 2
RX PONG 2 | matched replies 2
```

**Peripheral:**

```text
Role PERIPHERAL. Advertising the example service.
RX PING 1 | TX PONG 1
RX PING 2 | TX PONG 2
```

`PING` is the request and `PONG` its reply. The number identifies an exchange; it is not a voltage, a prediction or a measurement. A matched reply confirms that this application received the corresponding response. It does not promise loss-free operation in every radio environment.

## Indicators

| Indicator | Meaning |
| --- | --- |
| USER/status LED | A brief heartbeat about every two seconds. Scanning and connection setup can delay it. |
| Dim amber RGB | Waiting for a connection. |
| Dim green RGB | BLE link connected. |
| Brief blue RGB | A reply sent or matched. |

A green link alone does not confirm a complete message exchange. Check the matching `PING`/`PONG` output.

## How the code is organised

- `ble_config.h` holds the role, UUIDs, interval, reply timeout and LED settings.
- The peripheral exposes a **write** characteristic for requests and a **read/notify** characteristic for replies.
- The central finds these characteristics and subscribes to reply notifications.
- Callback functions put short messages into a protected mailbox. The main loop processes them.
- Messages are limited to **20 bytes**, suitable for the default small BLE payload. Oversized messages and mailbox overruns are discarded and counted internally.
- The central waits up to three seconds for a matching reply, then disconnects and scans again if necessary.

The current starter accepts one outstanding exchange at a time. It is not a bulk waveform streamer.

## Optional PlatformIO

Open this same folder and build/upload each role separately:

```powershell
pio run -e ble_peripheral --target upload --upload-port COM11
pio run -e ble_central --target upload --upload-port COM3
```

COM11 and COM3 are examples: use the ports detected on your computer. On Mac, use the relevant `/dev/cu.usbmodem…` or USB-serial device. The PlatformIO role flags override the default in `ble_config.h`.

### Faster request/reply exercise

Build `ble_central_fast` for the central to request an exchange every **50 ms**, while keeping the same peripheral build. It still waits for each matching reply before sending another request.

Our two-board bench capture records **703 matched replies**, about **19.79 replies/s**, with **no reply timeouts** in that run. The reply text represents about **155 bytes/s** of useful reply payload. Requests travel in the other direction as well.

This result is limited by the chosen interval, small text messages and request/reply design. It is not the S3's maximum BLE data rate. The separate [Data Transfer example](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Data_Transfer/) handles larger binary data; the [BLE overview](https://docs.ditronix.net/projects/ipem-s3-ai/BLE#how-fast-is-bluetooth-le) distinguishes radio rate from payload throughput. Use [BLE Scanner](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Scanner/) to see nearby advertisements.

## Troubleshooting and limits

- Keep the boards near each other for the first check.
- Use one central and one peripheral. Two centrals will both scan; two peripherals will both advertise.
- Check that both builds use the same UUIDs and the pinned Arduino core.
- Close any other serial monitor before uploading to its port.
- Only run one copy of this example pair nearby, or give each pair different UUIDs. The central connects to the first matching advertised service.
- This demonstration does not configure pairing, bonding or encrypted/authenticated access. A matching UUID does not prove a peer's identity. Use diagnostic messages only.
- It does not provide equipment control, OTA updates or a Home Assistant integration. Those are separate applications.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
BLE_Basics/
├── BLE_Basics.ino
├── ble_config.h
├── LICENSE
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->

[Bluetooth LE Wiki overview](https://docs.ditronix.net/projects/ipem-s3-ai/BLE) · [MQTT overview](https://docs.ditronix.net/projects/ipem-s3-ai/MQTT)

DitroniX.net
