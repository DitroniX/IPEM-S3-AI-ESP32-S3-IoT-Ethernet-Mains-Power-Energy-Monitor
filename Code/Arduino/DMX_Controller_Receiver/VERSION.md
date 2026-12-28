# IPEM S3-AI DMX Audio and Lighting Controller / Receiver - revision notes

## 0.1.1-dev.1

- Explicitly hold the MCU logic RX input at idle HIGH while the transceiver's receive output is disabled/high-impedance.
- Preserve the driver's pin routing; configure pulls with GPIO APIs rather than changing pinMode after UART setup.
- Keep the original pinned esp_dmx4.1.0 dependency; no private diagnostic patch is shipped.
- Add independent RGB and heartbeat settings. RGB defaults off in monitor/throughput; the control demonstration retains its RGB output.
- Explicitly arm a fresh capture at counter reset and report first/last fixture sequences; final counted tests verify the entire range1-N.
- Repeated MCU restarts, 50,000 short packets per direction, full-universe runs and a separate optional-indicator run pass. Exact scope and counts are in the README.
- ESP32-S3 rev102/rev104 tested; ESP32-C6 hardware qualification remains outstanding.

## 0.1.0-dev.1

- First headed/commented standalone Arduino example, with optional pinned PlatformIO builds.
- Initial two-board tests pass at the documented settings; a faster short-frame case exposes an RX-idle configuration issue, corrected in0.1.1-dev.1.
- UART pins, roles, command units, heartbeat and dim RGB indications are documented.
- Wiring is A to A, B to B and GND to GND between the two IPEM S3-AI boards.
- No ATM/DMA, network or microSD activity is part of this application.

DitroniX.net
