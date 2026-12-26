# TinyML Getting Started version notes

## 0.1.4

- Added optional SSD1306 128x32 OLED support on SDA GPIO8/SCL GPIO9, probing addresses 0x3C and 0x3D at startup.
- Displays the input angle, model prediction, maths reference, error and result status. Serial and LED output continue if no OLED is found.
- Uses pinned GyverOLED 1.6.4, matching the board's existing bring-up reference. Address detection does not identify screen dimensions or controller type.
- Limits display updates to four per second and keeps I2C transfers outside the model's inference timer.

## 0.1.3

- Increased the RGB maximum channel level from 2 to 8 out of 255 after the first setting was too dim on the bench.
- Kept amber proportional to the selected level and kept RGB off when idle.
- Retained the independent user/status heartbeat and non-blocking colour cues.

## 0.1.2

- Added a deliberately dim GPIO48 RGB indication: blue input accepted, amber prediction/comparison, green result, red invalid input/error, and off when idle.
- Non-blocking colour cues are held briefly for visibility; they do not measure inference duration or delay model execution.
- Added host checks for heartbeat timing, RGB states and maximum channel levels.

## 0.1.1

- Added the GPIO2 active-low user/status LED heartbeat: 100 ms pulse every two seconds when ready, faster when the model is not ready.
- User visually confirmed the heartbeat on the physical USB-only board.

## 0.1.0

- First IPEM S3-AI beginner example using a pre-trained int8 sine model and TensorFlow Lite Micro.
- One sketch for the PlatformIO Arduino-framework build and the documented Arduino IDE route.
- `predict`, `sweep`, `info`, `version` and `help`, with bounded serial input and explicit validation.
- Input/output quantization, approximation error, memory and timing explanations.
- Installation instructions for a fresh Windows/Mac setup and Android serial-terminal notes.
- ESP32-S3 build, host verification and a physical USB-only IPEM COM11 run pass; board and host results are recorded separately.

Dependencies are pinned in `platformio.ini`. The included model retains its original copyright and licence; see [model provenance](docs/MODEL_AND_LICENCES.md).

DitroniX.net
