# MQTT Basics - version notes

## 0.1.0-dev.1

- First communication starter using real board diagnostics.
- Selectable Wi-Fi or W5500 Ethernet; optional certificate-validating Wi-Fi TLS transport.
- Home Assistant discovery, availability, reconnection and optional Domoticz Custom sensor output.
- Heartbeat, dim RGB and USER-triggered publishing.
- Proper headers, grouped comments and private configuration template.

### Validation

- A private PC client connected to the supplied LAN broker and received its own message on a unique non-retained diagnostic topic.
- No equipment topics or Home Assistant discovery entries were changed by that broker check.
- All three public-source builds pass: Wi-Fi, Ethernet and Wi-Fi TLS, using Arduino core 2.0.17.
- Production board 104 / COM11 sends five valid, increasing JSON messages through Ethernet and five through Wi-Fi; the private broker subscriber receives all ten in these bounded checks.
- Discovery messages and four discovery-cleanup messages are received by the broker. Direct consumer validation is now completed below.
- Original TinyML 0.1.0-dev.4 is restored from its verified full-flash image; 23 valid serial records confirm it is running. COM3 is untouched by the MQTT test.
- TLS is compile-checked only. The supplied bench broker uses ordinary MQTT on port 1883.

### Direct consumer validation

- Home Assistant: board 104 connects directly to its authenticated broker. Ethernet creates three diagnostic entities; Wi-Fi adds the fourth RSSI entity. Device-page values update from the physical board.
- Domoticz 2025.1: board 104 connects directly to its separate LAN broker, using the existing discovery gateway prefix `domoticz`. Three Custom sensors update over Ethernet and Wi-Fi; repeated values match the board's JSON.
- Domoticz receives RSSI discovery but does not create an RSSI device in this setup. Raw Wi-Fi RSSI is present; a generic-class diagnostic trial does not resolve the mapping, so the published firmware is unchanged.
- Home Assistant marks all four entities unavailable after firmware restoration, as expected. No equipment-control topics are used and no consumer broker settings are changed.
- Final restoration: full original TinyML flash hash verified; 19 valid TinyML serial records confirm version 0.1.0-dev.4. COM3 is untouched by this Basics test.

### Documentation navigation update

- Link both platform entries to the shared E36 calibration guide, loaded results and actual reading snapshots. Diagnostic firmware and test scope are unchanged.

DitroniX.net
