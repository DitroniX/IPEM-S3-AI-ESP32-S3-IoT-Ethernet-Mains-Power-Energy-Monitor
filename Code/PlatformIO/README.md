# IPEM S3-AI PlatformIO firmware

- [Basic](IPEM%20S3-AI%20ESP32-S3%20Basic/) provides a starting point for IPEM S3-AI development.
- [Test](IPEM%20S3-AI%20ESP32-S3%20Test/) exercises the main GPIOs and reads measurements from the ATM90E36 energy meter.
- [Bring-Up Test](IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/) runs the production checks on assembled rev 104 boards before packaging and shipping. It reports PASS, FAIL and SKIP over serial and shows live voltage and current for all three phases on an optional 0.9-inch I²C OLED.

Open the individual project folder in PlatformIO. Its `platformio.ini` selects the board and declares the library dependencies. The bring-up project README lists the fixture setup and pass criteria.

[Back to code examples](../README.md)
