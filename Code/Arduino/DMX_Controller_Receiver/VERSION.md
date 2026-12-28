# IPEM S3-AI DMX Audio and Lighting Controller / Receiver - revision notes

## 0.1.0-dev.1

- First headed/commented standalone Arduino example, with optional pinned PlatformIO builds.
- Hardware checks pass on revision 104 and revision 102; the README lists the precise scope and results, including DMX refresh limits where applicable.
- UART pins, roles, command units, heartbeat and dim RGB indications are documented.
- Wiring is A to A, B to B and GND to GND between the two IPEM S3-AI boards.
- No ATM/DMA, network or microSD activity is part of this application.

DitroniX.net
