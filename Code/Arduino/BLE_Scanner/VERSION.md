# BLE Scanner - version notes

## 0.1.0-dev.1

- Separate asynchronous BLE advertising scanner, using Arduino-ESP32 2.0.17.
- Passive scan by default; editable active-scan option.
- Name, RSSI and first advertised service, with addresses hidden by default.
- Periodic scans, USER/serial trigger, heartbeat and dim RGB.
- Build passes with Arduino core 2.0.17.
- Board 104 / COM11 completes three passive scan passes while board 102 / COM3 advertises the controlled Data Transfer service.
- The controlled service is observed in two of the three scan windows. A short scan is not guaranteed to observe every advertiser.
- Other nearby names/addresses are kept in private bench evidence and excluded from public examples.
- Both boards' original full-flash images are restored and hash-verified after the combined transfer/scanner session; TinyML serial output is checked on COM11.

DitroniX.net
