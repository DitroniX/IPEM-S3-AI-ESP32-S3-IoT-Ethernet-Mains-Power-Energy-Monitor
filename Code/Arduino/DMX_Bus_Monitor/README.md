# IPEM S3-AI DMX Bus Monitor / Channel Scanner

[DMX overview and connections](https://docs.ditronix.net/projects/ipem-s3-ai/DMX-Lighting-Control) · [Version and test status](VERSION.md)

**Example 0.1.1-dev.1 - RX idle fix with verified two-board qualification.**

Observe DMX frames, their slot count, start code and a compact channel view. This is a receive-only monitor; it does not discover fixture identities or send control values.

## Try it

Run the Controller/Receiver example's controller on the other board, then upload this receiver-only monitor. It shows a compact channel update about once per second.

In **Serial Monitor**:

```text
stats
show 1 8
```

Use a count that fits the received slot count; a three-slot stream supports `show 1 3`. A normal short frame can end at the next Break. The monitor lets the library learn the short packet length. If the stream length changes, send `slots 512` to rearm length detection, or set the known slot count explicitly.

The first start-code byte is separate from channels 1-512. Non-zero start codes are counted separately. Standard fixture discovery belongs to **RDM**, not ordinary DMX.


## Setup

1. Start with the two-board USB-powered test link, with sensing inputs and current loads off.
2. With power disconnected, connect **A to A, B to B and GND to GND** for this two-IPEM-board bench example. Do not cross A and B. For other equipment, follow [DMX audio and lighting connections](https://docs.ditronix.net/projects/ipem-s3-ai/DMX-Lighting-Control) and its documented polarity and termination.
3. Install Arduino IDE and Espressif's ESP32 board package **2.0.17**.
4. Install **esp_dmx 4.1.0** from Library Manager. The optional PlatformIO build pins its official source revision.
5. Open this folder's `.ino` file, keeping its headers beside it. Select **ESP32S3 Dev Module** and the correct USB port.
6. `IPEM_DMX_CONTROLLER=0` builds a receiver; `1` builds a controller where that role is provided. Upload one role to each board.
7. Open Serial Monitor at **115200 baud**, with Newline enabled.

The DMX port uses **UART1: TX17, RX18 and direction45**. Its driver handles **250kbit/s, 8N2, Break and Mark After Break**. The USB console's baud rate is separate.

This S3 RS485 interface is non-isolated. Read the interface guide before connecting equipment beyond the dedicated two-board bench. The control example uses the peer board's dim RGB; monitor/throughput examples inspect synthetic channel data. DMX carries equipment-control values, not audio samples.

## Common commands and indicators

Send these through **Serial Monitor**, not PowerShell:

```text
version
stats
reset
```

- The status LED gives a brief heartbeat about every two seconds. Driver waits can delay it.
- RGB is optional and dim when enabled. The control demonstration displays the requested colour; monitor/throughput RGB updates default off.
- No OLED output is provided; use the serial fields to identify the current application and result.
- Preserve your original firmware before uploading these standalone applications.

`configured_break_us` and `configured_mab_us` report the driver's transmitter settings. They are not independent measurements of the received waveform. A no-data timeout while no controller is sending is expected; it is not a confirmed hardware fault.

Library: [esp_dmx](https://github.com/someweisguy/esp_dmx), MIT licensed. This is ordinary DMX; RDM discovery requires separate explicit support.

## Optional PlatformIO

The pinned `platformio.ini` provides **receiver** environments. For example, run this in a **PowerShell/PlatformIO terminal**, using your actual port:

```powershell
pio run -e receiver --target upload --upload-port COM11
```

The controller variant, where provided, uses `-e controller`. Mac uses the corresponding `/dev/cu.…` device.

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
DMX_Bus_Monitor/
├── dmx_app.h
├── DMX_Bus_Monitor.ino
├── dmx_config.h
├── integrity.h
├── LICENSE
├── platformio.ini
├── README.md
├── SOURCE_MANIFEST.json
└── VERSION.md
```
<!-- /ditronix-project-tree -->

## Capture windows and sequence fields

- For a counted test, stop the previous burst, select matching slots, then send `reset` on the receiver before starting the next burst.
- `reset` clears the counters and explicitly rearms reception at the next Break. An incomplete packet from before that capture window is discarded.
- `first_sequence` and `last_sequence` identify the range captured by this throughput fixture. A complete N-packet run starts at 1 and ends at N.
- The sequence and CRC belong to the synthetic test payload; ordinary DMX does not add these fields automatically.
- Resetting or reconfiguring during live traffic starts a new observation window. Do not include an in-flight pre-reset packet in a counted burst.

## Optional indicators

- `IPEM_DMX_RGB_STATUS` controls RGB updates. It defaults ON for the RGB control demonstration and OFF for the monitor and throughput examples.
- `IPEM_DMX_HEARTBEAT` controls the separate USER/status LED heartbeat; it defaults ON.
- Set either macro to `0` in `dmx_config.h` to disable that indicator. With RGB status disabled, the pixel is cleared once before the DMX driver starts and is not updated during transfer.
- Controller/receiver and monitor smoke checks use the same corrected receive-idle setup. The longer table below describes the throughput-core qualification; it does not claim a test of an actual amplifier or mixer.

## RX idle configuration and resolved short-frame loss

**Version 0.1.1-dev.1 resolves the short-frame loss observed with the earlier example.** The baud rate remains **250,000 bit/s, 8N2**. The fix explicitly enables the ESP32 RX input's pull-up after configuring the UART pins.

### What caused it?

- The onboard direction signal controls both driver enable and receiver enable.
- During transmission, the transceiver disables its receive output, RO. The datasheet specifies that RO then becomes **high-impedance**.
- The earlier example leaves the MCU RX pull-up disabled. That logic input can float while RO is disconnected.
- In our cold-transmitter tests, unwanted RX/Break/error interrupts then change the DMX library's shared transmit state. Some packets are reported complete before their transmission could have finished.
- The RX pull-up holds the input at UART idle HIGH. Repeated pull-up on/off comparisons remove and reproduce the failure, with RGB updates disabled throughout.

This is **MCU input/firmware configuration**, not a change to the DMX bit rate. The tested correction requires no PCB modification. It is a pull-up on the **logic RX input**, separate from A/B bus biasing and the 120-ohm terminators.

The fixed firmware applies these settings after `dmx_set_pin(...)`, with error checking in the full source:

```cpp
gpio_pulldown_dis(gpio_num_t(cfg::RX));
gpio_pullup_en(gpio_num_t(cfg::RX));
```

`cfg::RX` is the verified board RX pin: GPIO18 on this IPEM S3-AI. Using the GPIO pull APIs preserves the UART routing. Use the appropriate pin mapping when adapting the code to another board.

### Qualification with the original library

The final fix uses the **unmodified pinned esp_dmx4.1.0 library**. Diagnostic ISR counters and a second receive UART help isolate the cause; they are not included in the released examples.

The final public-source runs use **RGB off and the ordinary GPIO heartbeat enabled**, using two USB-powered ESP32-S3 boards with sensing and loads off. Every counted fixture burst must include the complete sequence range from 1 to the requested count:

| Direction | 24-slot packets | 512-slot packets | Recorded errors |
| --- | --- | --- | --- |
| rev102 to rev104 | 50,000 / 50,000 | 1,000 / 1,000 | 0 |
| rev104 to rev102 | 50,000 / 50,000 | 1,000 / 1,000 | 0 |

- Earlier communications-only qualification of the same RX-idle correction also passes 50,000 short packets and 1,000 full packets per direction with both indicator workloads off.
- Three additional 5,000-packet trials after MCU restarts pass in each direction. USB power remains connected; these are six MCU restart checks, not six full supply power cycles.
- All listed runs match the transmitted counts, with zero recorded framing/slot errors, CRC failures, pattern failures or sequence gaps.
- Short-packet reception is about **672.4-672.4 frames/s**; full 512-slot reception is about **43.5-43.5 frames/s**.
- A separate 5,000-short-packet check with optional RGB/status indicators enabled also passes. RGB is optional; it is not required for communications.

These are bounded bench results, not a guarantee for every cable, fixture, workload or installation, and not independent DMX512-A certification. Break 176 us/MAB 12 us are configured driver values; an external timing analyser has not been used.

An earlier smoke run counts 4,999 of 5,000 packets without an internal sequence gap. A separate four-run boundary probe does not reproduce that observation. The final example explicitly rearms reception between counted bursts and reports first/last sequences, so the final checks verify the complete packet range. This capture-window improvement is separate from the repeatably isolated RX-idle fault.

### What this means for other boards

The input-idle requirement applies wherever a disabled receiver leaves the MCU RX pin undriven. Firmware for other DitroniX boards should check the correct RX GPIO and maintain that idle level. **The measured qualification above is for ESP32-S3 rev102/rev104; an ESP32-C6 board has not been physically tested in this session.** Its own firmware/core and pin mapping need a separate qualification.


[Download this complete example](../IPEM-S3AI-DMX-Bus-Monitor.zip) · [DMX audio and lighting guide](https://docs.ditronix.net/projects/ipem-s3-ai/DMX-Lighting-Control)

DitroniX.net
