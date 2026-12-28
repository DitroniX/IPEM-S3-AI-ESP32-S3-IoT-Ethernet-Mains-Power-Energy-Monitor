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
- Discovery messages and four discovery-cleanup messages are received by the broker. Direct Home Assistant entity creation and Domoticz sensor receipt have not yet been checked in their user interfaces.
- Original TinyML 0.1.0-dev.4 is restored from its verified full-flash image; 23 valid serial records confirm it is running. COM3 is untouched by the MQTT test.
- TLS is compile-checked only. The supplied bench broker uses ordinary MQTT on port 1883.

DitroniX.net
