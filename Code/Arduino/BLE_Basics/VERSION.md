# BLE Basics - version notes

## 0.1.0-dev.1

- One commented Arduino sketch, with central and peripheral build choices.
- Short numbered request/reply messages, bounded callback mailbox and reconnect behaviour.
- Heartbeat and dim RGB indications.
- Uses the BLE library bundled with Arduino-ESP32 2.0.17.

### Validation

- Peripheral, central and faster-central builds pass with Arduino-ESP32 2.0.17.
- Boards 104 / COM11 and 102 / COM3 complete five matched request/reply exchanges at the default interval.
- After resetting only the peripheral, the central rediscovers the service and completes three further matched exchanges.
- The 50 ms faster exercise records 703 matched replies. Across the 35.47-second span between its first and last replies, the rate is 19.79 matched replies/s and 155.34 reply-payload bytes/s. No reply timeout appears in that capture.
- These are short diagnostic messages, one request outstanding at a time. This is not maximum BLE throughput, a radio-range test or a large-file transfer.
- RGB/heartbeat code is included; its appearance has not been separately confirmed visually during this BLE session.
- Both original full-flash images are restored and hash-verified after testing. TinyML 0.1.0-dev.4 serial output is checked on COM11; COM3's original SPI Monitor image is restored from a fresh private backup.

DitroniX.net
