# IPEM S3-AI Basic

This minimal Arduino-framework example checks serial output and the GPIO2 LED on the ESP32-S3. It prints a startup message at 115200 baud, then repeats an LED heartbeat with 50 ms LOW and 1000 ms HIGH. It does not perform the peripheral or energy-meter checks provided by the separate Bring-Up Test.

## Project files

- [platformio.ini](platformio.ini) selects the esp32s3 environment, esp32-s3-devkitc-1 board and Arduino framework.
- [src/main.cpp](src/main.cpp) contains the startup message and LED loop.
- include, lib and test contain PlatformIO placeholder documentation.

## Getting started

1. Open this folder in PlatformIO.
2. Build the esp32s3 environment.
3. Upload to the connected board. The configured upload speed is 921600 baud.
4. Open the serial monitor at 115200 baud and reset the board to see the startup message.

USB power is sufficient for this example. For the production fixture and peripheral tests, use the separate [Bring-Up Test project](../IPEM%20S3-AI%20ESP32-S3%20Bring%20Up%20Test/).
