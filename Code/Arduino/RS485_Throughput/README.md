# IPEM S3-AI RS485 Throughput

[RS485 interface guide](https://docs.ditronix.net/projects/ipem-s3-ai/RS485-Interface-and-Termination) · [Version and test status](VERSION.md)

**Example 0.1.0-dev.1 - verified two-board bench example.**

Measure acknowledged binary-frame transfer between two boards. Each data payload follows a deterministic pattern, with frame CRC32, sequence and an application acknowledgement.

## Try it

Upload the node and host variants, then send this in the host's **Serial Monitor**:

```text
run 50 1024
```

This requests 50 frames carrying 1024 useful data bytes each. `RS485_RUN` reports the completed result. Supported payloads are 1-1024 bytes; up to 100000 frames can be requested. Use small runs first.

To change bus rate, send `baud 500000` to **both** consoles, keeping the USB consoles at 115200, then run the test again. This app sends only when requested. `halt` stops a run.

## Read the measurement

| Field | Meaning |
| --- | --- |
| `requested` / `good` | Requested frames / pattern-checked acknowledgements received. |
| `timeouts` / `rejected` | Missing replies / explicit failed application checks. |
| `payload_Bps` | Successful payload bytes divided by complete run time. Headers, COBS, CRC, acknowledgement and turnaround reduce this below the raw line rate. |
| `rtt_min_us`, `rtt_max_us`, `rtt_mean_us` | Round-trip statistics for successful frames. |
| `crc_errors`, `format_errors`, `uart_errors` | Host-side counters observed during the run. |

The onboard CS48520x family is rated at 20 Mbit/s, while this installed ESP32-S3 SDK caps its UART at **5 Mbaud**. The example enforces that SDK limit. A configured rate is not automatically a proven reliable rate: record counts, errors, payload size and conditions.

For 8N1, each UART byte uses 10 wire bits. Even before our protocol overhead, useful bytes/s cannot equal baud/8. Report the **highest reliable rate tested**, not an unlimited guarantee for other cables, workloads or firmware.


## Setup

1. Use two IPEM S3-AI boards and USB data cables. No sensing input or current load is needed.
2. With power disconnected, connect **A to A, B to B and GND to GND** between the two IPEM S3-AI boards, using the [interface guide](https://docs.ditronix.net/projects/ipem-s3-ai/RS485-Interface-and-Termination). Do not cross A and B. Verify terminal letters rather than wire colours; other manufacturers may use different naming conventions.
3. For this two-end bench link, fit one 120-ohm termination at each end. Avoid duplicate terminators at the same end.
4. Install Arduino IDE and Espressif's ESP32 board package **2.0.17**.
5. Keep the folder together and open its `.ino` sketch. Select **ESP32S3 Dev Module** and the intended USB port.
6. Leave `IPEM_RS485_HOST=0` in `rs485_config.h` for the node and upload it to one board.
7. Change the setting to `1`, select the other board's port and upload the host.
8. Open both serial consoles at **115200 baud**, with **Newline** enabled.

The node defaults to address **2**; the host uses **1** and targets **2**. Give each additional node a unique `LOCAL_ADDRESS`. `NODE_NAME` is editable in `rs485_config.h`.

The **USB console** stays at 115200 baud. The separate **RS485 bus UART** initially also uses 115200 baud, but its `baud` command changes only the bus. Both ends must use the same bus rate.

This is our addressed diagnostic protocol, not Modbus or DMX. Use the two-board test link first. A scanner for this protocol does not discover arbitrary RS485 equipment.

## Interface and software

| Setting | Meaning |
| --- | --- |
| TX GPIO17 / RX GPIO18 | UART1 connection to the onboard transceiver. |
| Enable GPIO45 | LOW receives; HIGH transmits. Firmware waits for TX completion before returning to receive. |
| Bus format | 8 data bits, no parity, 1 stop bit: 8N1. |
| CRC32 and COBS | Check complete framed packets and transport binary zero bytes. This is not authentication or encryption. |
| `DEFAULT_BAUD` | Initial RS485 bus rate in `rs485_config.h`. |
| `TURNAROUND_US` | Node guard time before replying on the half-duplex pair. |

No additional Arduino library is required. The optional PlatformIO configuration pins the Arduino core. Source is headed and uses grouped comments; `wire_format.h` explains the actual on-wire fields.

## Indicators

- The USER/status LED pulses briefly about every two seconds. Blocking UART sends can delay it at low baud rates.
- Dim amber RGB means waiting for valid traffic.
- Green means valid traffic was recently received; a short blue cue indicates activity.
- An explicit peer-RGB command overrides its RGB status display, including black/off. The separate heartbeat remains active.
- The optional OLED is not used; read results in Serial Monitor.

## Optional PlatformIO

Run these in a **PowerShell/PlatformIO terminal**, using your actual ports:

```powershell
pio run -e node --target upload --upload-port COM11
pio run -e host --target upload --upload-port COM3
```

Mac uses the corresponding `/dev/cu.…` device paths. The environment flags select the role without editing the header. Uploading replaces the board's current application; preserve your installation before testing.

## Status and diagnosis

Send these through **Serial Monitor**, not PowerShell:

```text
version
status
```

| Field | What it tells you |
| --- | --- |
| `selftest` | Software CRC/framing known-vector check; it does not test the cable. |
| `actual_baud` | UART divider's reported rate, rather than an independent oscilloscope measurement. |
| `rx_wire_bytes` | Bytes delivered by the receiver, including undecodable input. |
| `rx_frames` | Frames that pass length, format and CRC checks. |
| `partial_bytes` | Bytes still waiting for a frame delimiter. |
| `crc_errors` | Complete frames whose CRC check fails. |
| `format_errors` | Rejected completed/oversized or malformed frames. |
| `uart_errors` | Errors reported by the UART driver. Zero here does not prove application communication. |

For small diagnostic frames, `debug 1` displays encoded bytes and UART configuration; `debug 0` disables it. Keep debugging off for performance measurements. `testtx` sends a framed diagnostic message without expecting a reply. `loopback 1` uses the **internal UART path**, not the RS485 cable; return to `loopback 0` before external tests.

If bytes arrive but no complete packets are accepted, check bus polarity, framing, baud, common reference and driver direction. A protocol-check rejection or timeout is not by itself a confirmed board fault.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
RS485_Throughput/
├── integrity.h
├── LICENSE
├── platformio.ini
├── README.md
├── rs485_app.h
├── rs485_config.h
├── RS485_Throughput.ino
├── SOURCE_MANIFEST.json
├── VERSION.md
└── wire_format.h
```
<!-- /ditronix-project-tree -->


## Our two-board bench results

We test production revision 104 and revision 102 over the terminated two-board link, with sensing and loads off. These examples use UART1 and do not read the ATM90E36A, use DMA or access microSD.

- Five numbered ping/reply exchanges pass their payload checks.
- The host's RGB command reaches the node and is acknowledged.
- Addressed discovery finds node 2; this is our diagnostic protocol, not a general Modbus scanner.
- All eight baud settings pass with 32, 256 and 1,024-byte payloads, 50 transfers per size in each direction.
- A further **2,000 consecutive 1,024-byte transfers in each direction pass at 5 Mbaud**, with no reported timeouts, rejected payloads or host CRC/format/UART errors.

| Requested baud | Reported baud | 1,024-byte blocks | Useful KiB/s | Result |
| --- | --- | --- | --- | --- |
| 115,200 | 115,211 | 50 in each direction | 10.53-10.53 | PASS |
| 250,000 | 250,000 | 50 in each direction | 21.74-22.23 | PASS |
| 500,000 | 500,000 | 50 in each direction | 37.04-38.47 | PASS |
| 1,000,000 | 1,000,000 | 50 in each direction | 38.46-39.50 | PASS |
| 2,000,000 | 2,000,000 | 50 in each direction | 40.00-41.02 | PASS |
| 3,000,000 | 3,004,694 | 50 in each direction | 40.00-40.00 | PASS |
| 4,000,000 | 4,000,000 | 50 in each direction | 40.91-41.05 | PASS |
| 5,000,000 | 5,000,000 | 50 in each direction | 41.64-41.68 | PASS |

The table shows acknowledged payload throughput, not raw UART bandwidth. The host sends one frame and waits for the node's reply before sending another. Framing, CRC, turnaround and application scheduling all contribute to elapsed time. **5 Mbaud is the highest setting tested and the installed SDK's configurable limit; it is not a guarantee for other wiring or workloads.** One KiB is 1,024 bytes.

[Download this complete example](../IPEM-S3AI-RS485-Throughput.zip) · [All Arduino examples](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Arduino/)

DitroniX.net
