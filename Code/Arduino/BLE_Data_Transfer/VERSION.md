# BLE Data Transfer - version notes

## 0.1.0-dev.1

- Separate binary-stream example, using Arduino-ESP32 2.0.17.
- 256 KiB default stream, bounded block buffers, transfer IDs and byte offsets.
- Negotiated MTU, GATT writes with response, incremental CRC32 and final application receipt.
- Measured elapsed time and useful payload bytes/s.
- Sender and receiver builds pass with Arduino core 2.0.17.
- 102 → 104: 262144 bytes in 56.498 s, 4639.81 payload bytes/s.
- 104 → 102: 262144 bytes in 56.548 s, 4635.70 payload bytes/s.
- Both use negotiated MTU 247 and 235-byte payload blocks. Both sender/receiver CRC32 values match 40833f98 and the independent PC reference.
- The checks prove these complete transfers in the recorded setup; they do not establish maximum BLE throughput or absence of lower-layer retransmissions.
- Both original full-flash images are restored and hash-verified after the combined transfer/scanner session. TinyML serial output is checked on COM11; COM3's original SPI Monitor image is restored.

DitroniX.net
