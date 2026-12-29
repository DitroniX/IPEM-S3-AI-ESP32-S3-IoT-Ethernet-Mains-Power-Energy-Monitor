# IPEM S3-AI MQTT Basics

[MQTT overview](https://docs.ditronix.net/projects/ipem-s3-ai/MQTT) · [Arduino examples](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/) · [Version notes](VERSION.md)

**Example 0.1.0-dev.1.** Send real board diagnostics to an MQTT broker over Wi-Fi or Ethernet. Home Assistant and Domoticz can receive the same messages through that broker.

[Download the MQTT example ZIP](../IPEM-S3AI-MQTT-Basics.zip), then extract it before opening the sketch.

This communication starter sends uptime, message count, free memory and Wi-Fi signal strength. It does not read the ATM90E36A or produce voltage, current or power measurements. Start here to understand the messaging before adding metering to your own application.

## What you need

- An IPEM S3-AI, a USB data cable and a Windows or Mac computer.
- Arduino IDE with Espressif's ESP32 board package. The optional PlatformIO build uses Arduino core **2.0.17**.
- An MQTT broker reachable from the board. This can be a Mosquitto broker on your local network.
- The broker's host name, port and any username/password.
- Wi-Fi credentials for the default build, or an Ethernet cable for the wired build.
- Optionally, Home Assistant's MQTT integration or a Domoticz MQTT gateway connected to that same broker.

Use USB power with sensing inputs and loads disconnected for this communication-only test. No jumper changes are needed: this sketch does not access the metering interface.

## Open and install

1. Download this example folder and keep its files together. Open **MQTT_Basics.ino** in Arduino IDE.
2. Select **ESP32S3 Dev Module** and the board's USB port.
3. Install **ArduinoMqttClient 0.1.8** and **ArduinoJson 7.4.2** through Library Manager. Install **Ethernet 2.0.2** as well for the Ethernet build.
4. Copy `mqtt_secrets.example.h` to **mqtt_secrets.h**. Edit that private copy with your own settings.
5. Leave `IPEM_USE_ETHERNET` at `0` for Wi-Fi. Set it to `1` in `mqtt_config.h` for Ethernet.
6. Upload, then open Serial Monitor at **115200 baud** with newline enabled.

No Java installation is needed. Arduino IDE handles compilation and USB upload. This standalone Arduino sketch replaces the currently installed firmware; ESPHome OTA does not manage it.

### Private configuration

```cpp
#define DEMO_WIFI_SSID "your-network"
#define DEMO_WIFI_PASSWORD "your-wifi-password"
#define DEMO_MQTT_HOST "your-broker-hostname"
#define DEMO_MQTT_PORT 1883
#define DEMO_MQTT_USERNAME "your-mqtt-user"
#define DEMO_MQTT_PASSWORD "your-mqtt-password"
```

- Port **1883** normally carries unencrypted MQTT. Use it only on a suitably controlled network.
- A web dashboard's port, such as Home Assistant's 8123 or Domoticz's 8080, is not the MQTT broker port.
- Keep `mqtt_secrets.h` out of shared downloads and Git. It is listed in `.gitignore`.
- The Wi-Fi TLS variant requires the broker's TLS port, its trusted CA certificate and a working clock. Certificate checking stays enabled.
- This example does not implement TLS for its Ethernet variant. Select one transport per build; automatic Wi-Fi/Ethernet failover is not implemented.

## Follow a message

```text
IPEM S3-AI -- Wi-Fi or Ethernet --> MQTT broker
                                      |--> Home Assistant
                                      |--> Domoticz
                                      `--> MQTT topic viewer
```

Each board derives a unique identifier from its chip identifier. Serial Monitor prints its complete state topic:

```text
ditronix/ipem_s3ai/<device-id>/state
```

Every five seconds, the board publishes JSON such as this **illustrative output**:

```json
{"uptime_s":42,"message_no":8,"free_heap_b":215000,"transport":"Wi-Fi","firmware":"0.1.0-dev.1","rssi_dbm":-55}
```

| Field | Meaning |
| --- | --- |
| `uptime_s` | Seconds since this firmware booted. |
| `message_no` | Count of state messages successfully handed to the connection. It is not a receipt confirmation from Home Assistant. |
| `free_heap_b` | Free heap memory in bytes. |
| `transport` | The selected Wi-Fi or Ethernet build. |
| `firmware` | This example's version. |
| `rssi_dbm` | Wi-Fi signal strength in dBm; omitted for Ethernet. A less negative value generally indicates a stronger received signal. |

State uses **QoS 0** and is **not retained**. A subscriber can miss a message. Retained discovery describes the sensors, while retained availability reports `online` or `offline`. After an unexpected disconnect, the broker publishes the board's Last Will when it detects the lost connection.

## Home Assistant

1. Add or open **Settings → Devices & services → MQTT**.
2. Connect it to the same broker as the board. Follow the [official MQTT setup guide](https://www.home-assistant.io/integrations/mqtt/).
3. Leave `HOME_ASSISTANT_DISCOVERY=true` in `mqtt_config.h`.
4. Start the board. Look for **IPEM S3-AI MQTT Demo** under the MQTT integration.
5. Add its uptime, telemetry count, free heap and Wi-Fi signal entities to a dashboard. Ethernet provides the first three.

The board publishes retained discovery configuration under `homeassistant/sensor/…/config`. It republishes after reconnecting and when it receives Home Assistant's `online` birth message.

To remove this example's discovery, send `clear-discovery` in Serial Monitor while connected. Then switch off discovery in the configuration before rebooting; otherwise the sketch advertises the sensors again. Cleanup affects only this board's four known discovery topics.

## Domoticz

Use **one** of these routes:

- **Discovery:** add a **MQTT Auto Discovery Client Gateway** and connect it to the same broker. It can consume compatible Home Assistant-format discovery messages. Check the entities created by your installed Domoticz version.
- **Explicit Custom sensor:** create a dedicated demonstration Custom sensor with a seconds unit. Put its IDX into `DEMO_DOMOTICZ_UPTIME_IDX`. The sketch then sends its uptime to `domoticz/in` as a non-retained `udevice` update.

Leave the IDX at **0** to disable the explicit route. Use a sensor IDX, never an equipment-control device. The two routes can create duplicate uptime entities if both are enabled. See the [Domoticz MQTT guide](https://wiki.domoticz.com/MQTT) for gateway configuration.

## Indicators and controls

| Indicator or control | Meaning |
| --- | --- |
| USER/status LED | Brief heartbeat about every two seconds. Connection attempts can briefly delay it. |
| Dim red RGB | Network unavailable or settings incomplete. |
| Dim amber RGB | Waiting for the broker, or for the clock in a TLS build. |
| Dim green RGB | Broker connected. |
| Brief blue RGB | A state message was sent. |
| USER button | Request a message now. Press after boot; holding USER during reset enters the bootloader. |

Serial commands: `version`, `status`, `publish`, `discovery`, `clear-discovery`.

## Optional PlatformIO

Open this same folder in PlatformIO. Its pinned library archives and board configuration are in `platformio.ini`.

```powershell
pio run -e mqtt_wifi
pio run -e mqtt_wifi --target upload --upload-port COM11
pio device monitor --port COM11 --baud 115200
```

Replace COM11 with your detected port. Mac serial ports use names such as `/dev/cu.usbmodem…`. Select `mqtt_ethernet` or `mqtt_wifi_tls` instead to build those variants. Build flags select the transport; you still need your private settings file.

## Troubleshooting

- **No network:** check Wi-Fi settings or Ethernet link, DHCP and the selected transport.
- **Connection timeout/refused:** check the broker host, port, firewall and whether the broker is listening on the LAN.
- **MQTT code 4 or 5:** check credentials and the broker's access rules. Do not solve this by exposing an anonymous broker to the Internet.
- **Broker connected but no Home Assistant entities:** check discovery is enabled and both clients use the same broker and discovery prefix.
- **TLS waits:** check the CA certificate, broker hostname and clock/network access. This build never falls back to an unverified connection.

## Match your consumer settings

1. Enter the broker **host and port** in `mqtt_secrets.h`. The web dashboard's HTTP port is separate from MQTT.
2. Enter a broker client login when required. A Home Assistant web login and an MQTT client login are separate credentials.
3. Match `DISCOVERY_PREFIX` in `mqtt_config.h` to the consumer's configured prefix. Home Assistant normally uses `homeassistant`. The Domoticz gateway in this test uses `domoticz`.
4. Connect the board and consumer to the **same broker**. Two different brokers do not automatically forward messages between them.
5. Look under Home Assistant's MQTT device diagnostics, or Domoticz's Devices list. The Domoticz discovery gateway creates its supported demo sensors automatically.

[Next: E36 voltage and four-CT metering](../MQTT_E36_Metering/) adds real RMS measurements with single-, split- and three-phase profiles.

## Test status

All three variants compile. Production board 104 is physically checked with both local consumer brokers and both transports:

| Consumer | Ethernet | Wi-Fi |
| --- | --- | --- |
| Home Assistant | Three diagnostics discovered and updated | Four diagnostics, including Wi-Fi RSSI, discovered and updated |
| Domoticz 2025.1 discovery gateway | Uptime, message count and free heap updated | The same three fields updated; RSSI device not created |

- The board publishes every five seconds. Consumer values are checked against its real JSON messages; the interface shows the created entities/devices.
- Home Assistant correctly marks the demo unavailable after its MQTT firmware is removed. Retained discovery may leave an unavailable demo device until you remove it or run `clear-discovery` while this example is connected.
- Domoticz RSSI discovery is received, but no separate RSSI device appears in this installation. The signed dBm value remains present in the raw Wi-Fi JSON. Do not treat this consumer mapping limitation as a missing board transmission.
- TLS remains compile-checked only. These LAN tests use TCP port 1883. Optional legacy `domoticz/in` IDX output is not part of this consumer test.
- Original TinyML firmware is restored after the test and confirmed running.

See [Version notes](VERSION.md) for the bounded test scope.

Example JSON above illustrates the format; it is not a captured bench measurement.

## Data rate

- The default interval is **one message every five seconds**.
- `PUBLISH_MS` is editable; this beginner example requires at least **1000 ms** between periodic messages. A button or serial command can request an additional message.
- These are application settings, not MQTT's maximum throughput. MQTT's useful rate depends on payload size, QoS, library, network and broker/subscriber load.
- A JSON message can contain several values. More frequent messages do not increase the metering chip's sample rate.
- The current bench check verifies receipt at the default interval. It is not a saturation or maximum-throughput benchmark.

## Continue with real meter readings

MQTT Basics sends board diagnostics and does not access the ATM90E36A, so it does not require voltage/current calibration.

For real RMS measurements, continue with [MQTT E36 Metering](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/) or its [PlatformIO entry](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/PlatformIO/MQTT_E36_Metering/).

The shared guide includes the [V1 calibration procedure](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/#one-point-v1-calibration), [approximate CT1 resistor-load check](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/#ct-current-check-and-calibration) and [loaded Ethernet results](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/MQTT_E36_Metering/#loaded-ethernet-bench-results). Both platform entries use the same maintained firmware and ZIP.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
MQTT_Basics/
├── LICENSE
├── MQTT_Basics.ino
├── mqtt_config.h
├── mqtt_messages.h
├── mqtt_secrets.example.h
├── mqtt_transport.h
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->

[MQTT Wiki overview](https://docs.ditronix.net/projects/ipem-s3-ai/MQTT) · [IPEM S3-AI documentation](https://docs.ditronix.net/projects/ipem-s3-ai/)

DitroniX.net
