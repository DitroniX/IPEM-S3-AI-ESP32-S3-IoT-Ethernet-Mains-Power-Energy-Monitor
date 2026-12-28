# IPEM S3-AI BLE Scanner

[Bluetooth LE overview](https://docs.ditronix.net/projects/ipem-s3-ai/BLE) · [Ping-Pong example](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Basics/) · [Version and test results](VERSION.md)

**Example 0.1.0-dev.1.** Show nearby **Bluetooth Low Energy advertisements** in Serial Monitor, including signal strength, advertised names where present and the first advertised service identifier.

[Download the BLE Scanner ZIP](../IPEM-S3AI-BLE-Scanner.zip).

The scanner listens for BLE advertisements. It does not connect or pair with the devices. It does not scan Bluetooth Classic devices, so it is not a complete list of every nearby Bluetooth speaker, headset or phone.

## Install and run

1. Use an IPEM S3-AI, USB data cable and Windows or Mac computer.
2. Install Arduino IDE and Espressif's ESP32 board package **2.0.17**. The required BLE library is included.
3. Keep the example folder together and open **BLE_Scanner.ino**.
4. Select **ESP32S3 Dev Module** and your board's port, then upload.
5. Open Serial Monitor at **115200 baud**.

Use USB power with sensing inputs and loads off for this communication-only test. Installing this example replaces the current firmware. It does not read the ATM90E36A or use DMA, Ethernet, Wi-Fi or microSD.

### Optional PlatformIO

```powershell
pio run -e ble_scanner --target upload --upload-port COM11
pio device monitor --port COM11 --baud 115200
```

Replace COM11 with the actual port. On Mac, use the appropriate `/dev/cu.…` device.

## What you see

A three-second scan starts approximately every ten seconds. Output follows this format:

```text
SCAN 1 started: 3 seconds, passive
SCAN 1 complete: 1 advertising addresses seen
Index | RSSI dBm | Name | First advertised service
1 | -55 | (not advertised) | c4b30b20-e4eb-4cbc-a203-5e62e44e6301
```

This is illustrative output for our Data Transfer receiver. The count, RSSI and names depend on the nearby devices and radio environment.

| Field | Meaning |
| --- | --- |
| Index | Position in this scan's list, not a permanent device identity. |
| RSSI dBm | Received signal strength. A less negative value generally means a stronger received signal; it is not a calibrated distance. |
| Name | Advertised name if available. Some devices omit it or provide it only in a scan response. |
| First advertised service | One advertised service UUID, if present. This is not a full connected-device service discovery. |

The count represents advertising addresses observed during that pass. Devices can change addresses, and devices that are not advertising may not appear. Do not treat it as a precise count of physical devices or people.

In the bench check, board 104 completes three passive scans and observes board 102's controlled Data Transfer service in two of them. This illustrates why one short scan is not a guarantee that every device will appear. See the [version notes](VERSION.md).

## Controls and settings

- Press USER after boot, or send **s** in Serial Monitor, to request another scan.
- `SCAN_SECONDS` selects the duration; `PERIOD_MS` selects the interval between scan starts.
- `ACTIVE_SCAN=false` listens passively. Set it to `true` to request additional scan-response data, which may include names. Active scanning still does not connect or pair.
- `SHOW_ADDRESSES=false` keeps Bluetooth addresses out of the normal view. Enable it only if you need that diagnostic detail.
- Non-printable name characters are replaced in the terminal view; displayed names are capped at 48 characters.

The status LED gives a brief heartbeat about every two seconds. Dim blue RGB indicates scanning, a short green cue marks completion, and dim amber indicates waiting. The scan runs asynchronously so the loop can continue servicing the heartbeat.

Nearby names and addresses can identify personal devices. Keep full scan logs private; share only the rows needed for your example.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
BLE_Scanner/
├── BLE_Scanner.ino
├── LICENSE
├── platformio.ini
├── README.md
├── scanner_config.h
├── SOURCE_MANIFEST.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->

[Bluetooth LE Wiki](https://docs.ditronix.net/projects/ipem-s3-ai/BLE) · [Binary Data Transfer](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/BLE_Data_Transfer/)

DitroniX.net
