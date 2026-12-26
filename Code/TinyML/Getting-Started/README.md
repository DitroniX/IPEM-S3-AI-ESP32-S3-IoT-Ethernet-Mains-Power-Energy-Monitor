# TinyML Getting Started - IPEM S3-AI

**Example version 0.1.4.** Run a small, pre-trained model on the ESP32-S3 and see its result in a serial monitor. Start with a Windows PC or Mac, an IPEM S3-AI and a USB data cable.

**Which chip runs it?** The ESP32-S3 runs the model, USB output, LEDs and optional OLED. This lesson does **not communicate with the ATM90E36A**: there are no meter-register reads or DMA captures. Its input is the number you type.

[The Hitchhiker's Guide to TinyML](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Understand the code](docs/CODE_GUIDE.md) · [Output explained](docs/OUTPUT.md) · [Validation](docs/VALIDATION.md) · [Version notes](VERSION.md)

## Choose your route

- [What the example does](#what-the-example-does)
- [Prepare the board](#1-prepare-the-board)
- [Install PlatformIO and download](#2-install-platformio-and-download-the-example) - recommended first route.
- [Build, upload and open the monitor](#3-build-upload-and-open-the-monitor)
- [Run the commands](#4-run-the-commands)
- [Use Arduino IDE instead](#using-arduino-ide-instead)
- [Mac and Android notes](#mac-and-android)
- [Troubleshooting](#troubleshooting)

## What the example does

### What is this model modelling?

It models the relationship between an **angle** and the **sine of that angle**. This is a small mathematical learning exercise, not a model of the mains supply, transformer or an electrical load.

Before this example runs, the model has already been trained on a computer using example input/output pairs. Training adjusts its internal parameters so it can approximate the sine curve. The supplied `model.h` contains those pre-trained parameters and the network structure.

On the IPEM board, the ESP32-S3 uses that existing model to predict an answer for the number you supply. It does not retrain or learn new parameters when you send a command.

- **Input:** an angle in radians, for example `1.57` (approximately 90 degrees).
- **Model output:** its predicted sine value, about `1.042` for that example.
- **Reference:** the firmware separately calculates the normal mathematical sine, about `1.000`, to show how close the prediction is.

The input is **not fixed**. You can send a different number with `predict`, within the documented range. The automatic startup sweep simply supplies 17 different test numbers across a complete cycle.

We start with this known relationship so you can check that a real trained model loads and runs on the ESP32-S3, understand the output and see approximation error. A measurement-based example would need a separate input stage and a model trained for electrical data; this first sine model does not use the ATM90E36A.

### Try a known mathematical relationship

![TinyML training on a computer and inference on the ESP32-S3](examples/TinyML-Training-and-Inference.png)

*Illustrated overview of this lesson: training is already complete; the board runs the model and compares its prediction with a separately calculated reference. Values are rounded.*

You provide a number representing an angle in **radians**. The included model predicts its sine value. The firmware also calculates `sin()` so you can compare the two results.

- At approximately `1.57` radians, the mathematical sine is close to `1`.
- At approximately `4.71` radians, it is close to `-1`.
- `sweep` tries 17 numbers across a complete cycle.
- Results appear as text over USB serial; no internet connection is used for inference.

This is a learning exercise. A normal `sin()` calculation is the sensible way to obtain a mathematical sine in an application. The small model makes the input, inference and output steps easy to inspect.

The sine is **synthetic**. This firmware does not read the ATM90E36A, measure AC, correct transformer distortion or identify appliances. DMA-based model inputs are a later example.

### What triggers a prediction?

- **Startup or reset:** after model initialization, the firmware automatically runs one 17-point demonstration sweep.
- **USB serial command:** `predict 1.57` runs one prediction; `sweep` runs another complete demonstration.
- **User/program button:** not used by this example. No button press or voltage/current input is required to trigger predictions.

After the startup sweep, the board waits for serial commands while its heartbeat continues. It is not continuously sampling electrical inputs.

### Where does the output go?

The model returns one predicted sine value. The firmware prints it, the maths reference and their difference to the **USB serial monitor on your computer**. Use the detected board port at **115200 baud**.

The RGB briefly indicates progress/completion; the numerical result is in the serial text. The board does not automatically save a result history to flash or create a file. To keep your own results, copy the monitor text into a UTF-8 text file. The supplied board log, CSV and plot are recorded examples saved on the computer.

Your own application could use the returned value in its program logic. This lesson prints it so you can understand the result. If a supported optional OLED is detected, the same numerical values also appear on the panel.

## 1. Prepare the board

- Use a USB-only bench setup for this lesson. Disconnect external power and sensing inputs safely before handling connections; there is no need to connect mains or a CT.
- Connect a **USB data cable**, not a charging-only cable, to the board's normal programming/serial connection.
- No jumper changes are required by this sketch. It does not configure the ATM pins, PM jumpers or JP9.
- Record which firmware is currently on your board and how you will reinstall it. Uploading this example replaces the running application, including any ESPHome or monitoring firmware.
- Close any other serial monitor before uploading or opening this one. Only one program should use the port at a time.

See [Computer Setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup#3-prepare-the-board-and-find-its-port) for finding the USB port and resolving a missing serial device. That shared guide also explains Windows PowerShell versus commands sent to the board.

## 2. Install PlatformIO and download the example

1. Install [Visual Studio Code](https://code.visualstudio.com/download) for Windows or macOS.
2. In VS Code, open **Extensions**, find **PlatformIO IDE** by PlatformIO, and install it.
3. Let PlatformIO finish its first-time setup. Restart VS Code if requested.
4. [Download the complete TinyML example ZIP](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/IPEM-S3AI-TinyML-Getting-Started.zip) and extract it. On Windows, use a short working folder such as `C:\IPEM\TinyML` to avoid long file paths.
5. In PlatformIO Home, choose **Open Project** and select **Getting-Started**, the folder containing `platformio.ini`.

The project pins **Espressif32 6.9.0**, which supplies **Arduino-ESP32 2.0.17**. PlatformIO downloads the toolchain, **Chirale_TensorFLowLite 2.0.0** and **GyverOLED 1.6.4** automatically. Both libraries use source archives pinned to specific commits, rather than moving branches.

You do **not** need Java, a separate TensorFlow installation, Python training packages, Git, a cloud account or an API key for this route. Internet access is needed for the initial software and dependency downloads.

## 3. Build, upload and open the monitor

1. Use **PlatformIO: Build** (the checkmark). Wait for `SUCCESS`. The first build compiles the library and takes longer.
2. Use **PlatformIO Home > Devices** to find the board. On Windows it is a COM port; on macOS it is usually `/dev/cu...`.
3. Use **PlatformIO: Upload**. If automatic port selection finds the wrong device, set `upload_port` and `monitor_port` in `platformio.ini` to the detected board port.
4. Open **PlatformIO: Serial Monitor** at **115200 baud**. Press the board's reset button if you missed the startup output.
5. Look for `IPEM TinyML Sine 0.1.4 starting`, model information and the automatic sweep.

### LED indications

- **User/status LED, GPIO2:** a brief heartbeat every two seconds while the model is ready. It shows the main loop is alive, not that voltage/current measurements are validated. It pulses faster if model initialization fails.
- **RGB LED, GPIO48:** blue for accepted input, amber for prediction/comparison, green for a completed result and red for invalid input or an error. It is off when idle.
- RGB channel levels are capped at **8 out of 255** to keep it dim. Change `kRgbLevel` in your own copy if needed; `kRgbEnabled` and `kHeartbeatEnabled` can disable the indicators.
- The colour cue lasts briefly so you can see it; the model itself runs much faster. The colours are not a timing display. During a sweep they indicate the latest operation, rather than delaying every point for an animation.

For this lesson, accepted input means the typed mathematical number. No voltage/current channel is being read.

### Optional user display panel

For this demonstration, the optional user display panel is connected to the **IPEM S3-AI expansion port**. Its OLED shows the input angle, model prediction, mathematical reference and error. USB serial output remains available, and the example also runs without the panel.

- Board I2C pins: **SDA GPIO8**, **SCL GPIO9**.
- At startup, the firmware probes the known OLED addresses **0x3C**, then **0x3D**. It uses the first response. The demonstration panel responds at **0x3C**.
- The configured controller/size is **SSD1306 128x32**, matching the existing bring-up example. An address response does not identify the controller or dimensions; a different panel may need a different template setting.
- The startup `info` text reports the detected address, configured display type and pins.
- The panel updates after a result or error, at most four times per second. It displays the last result rather than an automatically changing voltage/current reading.
- If no OLED responds, serial and LED output continue. Connect the optional panel with power disconnected, then reset to repeat detection.

Example layout after `predict 1.57`:

```text
In:1.570 rad
ML:1.042 Ref:1.000
Err:0.042 120us
Result ready
```

`ML` is the model prediction; `Ref` is the mathematical reference. The displayed microseconds are the measured invocation time for that prediction and will vary. The input is in radians, not volts or amps.

![TinyML result on the optional user display panel connected to the IPEM S3-AI expansion port](examples/IPEM-S3AI-TinyML-OLED-Demonstration.jpg)

*IPEM S3-AI TinyML demonstration with the optional user display panel connected to the expansion port.*

**What does `Err:0.042` mean?** It is the prediction difference, not a board fault. The model gives `1.042060` and the maths reference gives `0.999998`. Their absolute difference is `0.042062`, rounded to `0.042` on the OLED. A smaller number means a closer match for that input. `Result ready` confirms the prediction completed successfully.

This comparison value is not an error code, volts, amps or THD. Nonzero model difference does not trigger the red error indication; invalid commands or model-execution failures are separate conditions.

The generic ESP32-S3 target uses an **8 MB flash layout** and no PSRAM. It is a conservative layout for the IPEM S3-AI used in this project; do not copy these settings to a different ESP32 chip without checking it.

### Optional terminal commands

These run on the **computer**, in the **PlatformIO Core terminal**. In VS Code, open the Command Palette and choose **PlatformIO: Open PlatformIO Core CLI**. Change to your extracted project folder first.

Windows PowerShell example:

```powershell
cd 'C:\IPEM\TinyML\Getting-Started'
pio run
pio device list
```

Replace `COM11` below with the port you actually found. It is an example port, not a requirement.

```powershell
pio run --target upload --upload-port COM11
pio device monitor --port COM11 --baud 115200
```

Exit the monitor with **Ctrl+C** before another upload. Do not type these `pio` commands into the board's serial input.

## 4. Run the commands

These commands go to the **board**, through the serial monitor. Send a newline after each command. In Arduino Serial Monitor, select **Newline** or **Both NL & CR**.

### What does `predict 1.57` mean?

- **`predict`** is the command: ask the board to run the model once.
- **`1.57`** is the input angle, written in **radians**. It is approximately 90 degrees, a quarter of a circle.
- A complete circle is approximately **6.283185 radians**. The example accepts angles from zero up to that value.
- The task is to predict the **sine** of that angle. Around 90 degrees the mathematical answer is `1`.
- This input is a mathematical number, not 1.57 volts, amps or a sensor reading.

The tested board predicts about **1.042**, while the maths result is about **1.000**. That difference shows the small model's approximation error. [Read the output step by step](docs/OUTPUT.md).

**Why 90 degrees?** Its sine is `1`, so it makes an easy first check. This is not the separation between power phases: three-phase signals are **120 degrees apart** (360 divided by 3). This one-input maths exercise does not configure or represent the board's three voltage/current phases.

```text
info
predict 1.57
predict 4.71
sweep
version
help
```

- `info`: firmware version, model size, arena RAM and input/output quantization settings.
- `predict 1.57`: run one prediction at that angle in radians.
- `sweep`: print 17 predictions across `0` to approximately `6.283185` radians.
- `version`: print the example version, useful when checking which firmware is installed.
- `help`: repeat the available commands.

Use a decimal point, for example `1.57`, not a decimal comma. Invalid text and out-of-range inputs produce an error rather than a silent zero.

See [Output explained](docs/OUTPUT.md) for the **physical IPEM board results**, a plot and a field-by-field explanation. The USB-only COM11 run passes startup, commands and both sweeps. Separate host results are retained for comparison.

### Why we are not applying voltage and current yet

This lesson demonstrates **entered number → model prediction → comparison output**. Turning sensing inputs on would not change this model's result, because the sketch never reads them.

A later measurement-based example can demonstrate **no input → voltage connected → current/load connected**, with an appropriate model and defined input processing. Those are different tests. Keep sensing inputs disconnected for this first lesson.

## Using Arduino IDE instead

This route uses the same `TinyML_Sine.ino` and `model.h`. The reference build is PlatformIO with Arduino-ESP32 2.0.17; a separate Arduino IDE build/upload has not yet been validated.

1. Install [Arduino IDE](https://www.arduino.cc/en/software/).
2. In **Preferences > Additional Boards Manager URLs**, add the Espressif stable package URL below.
3. Open **Boards Manager**, find **esp32 by Espressif Systems**, and select **2.0.17** to match the reference build. Install it.
4. Open **Library Manager**, find **Chirale_TensorFLowLite** by Chirale/TensorFlow Authors and install **2.0.0**. Also install **GyverOLED 1.6.4** by AlexGyver. The unusual capital letters in the first name are the published library name.
5. Open `Getting-Started/TinyML_Sine/TinyML_Sine.ino`. Keep `model.h` in that same folder.
6. Choose **ESP32S3 Dev Module**, **8 MB flash** and **PSRAM disabled**, then the detected port. Use the board's normal USB-to-serial programming path; this sketch uses UART0 `Serial`. Native USB CDC is a different configuration.
7. Choose **Verify**, then **Upload**. Open Serial Monitor at **115200 baud** with a newline ending.

Boards Manager package URL:

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

If Library Manager cannot download the library, use **Sketch > Include Library > Add .ZIP Library** with the [pinned upstream library source archive](https://github.com/spaziochirale/Chirale_TensorFlowLite/archive/46da2f989205a9216229d38cd3d1c657d79d6781.zip). This is a third-party dependency download, not the IPEM example ZIP.

## Mac and Android

- **Mac:** the PlatformIO workflow is the same. Extract to a working folder, open the folder containing `platformio.ini`, and use the detected `/dev/cu...` port. In a PlatformIO terminal, use `cd "/your/extracted/path/Getting-Started"`; replace the Windows port in the upload/monitor commands with your Mac port.
- **Android:** once the firmware is installed, a USB-host/OTG-capable tablet or phone with a compatible serial-terminal app and adapter can send the board commands at 115200 baud. This is an operating-terminal option; the documented build/upload route is Windows or Mac. See [Android serial-terminal setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup#using-an-android-tablet-or-phone).

## Troubleshooting

- **No USB device:** try a known data cable and the normal programming connector. Check [the shared USB setup guide](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup#if-something-does-not-work) before installing a driver; match the actual USB interface.
- **Port busy:** close other terminal applications and serial monitors.
- **`pio` is not recognised:** open the PlatformIO Core terminal inside VS Code. An ordinary PowerShell session may not have it on PATH.
- **Library download failed:** check internet access and firewall messages. Rebuild with the pinned `platformio.ini`; do not remove TLS/certificate verification to force a download.
- **Missing headers or linker errors:** check the pinned library/core versions and open the complete project, not just an isolated source file.
- **No startup text:** confirm 115200 baud, the right port and programming connection; reset after opening the monitor. For this tested configuration, changing native USB CDC settings is not part of the first walkthrough.
- **No response to typing:** send a newline. The command is processed only when a line ending arrives.
- **`AllocateTensors failed`:** restore the included model and arena settings. A different model can need different operations and more RAM.
- **Prediction differs from `sin()`:** some approximation error is expected. Quantization and model training both affect it. The reported error is not THD or a voltage-calibration error.

## Change your copy

- Change the demonstration inputs with `predict` or the sweep step count in `sweep()`.
- Change the startup behaviour by removing the final `sweep()` call in `setup()`.
- Read [the code guide](docs/CODE_GUIDE.md) before replacing the model or changing tensor handling.
- Use [version notes](VERSION.md) and [validation](docs/VALIDATION.md) to distinguish build checks, host checks and physical board tests.

The included [model provenance and licences](docs/MODEL_AND_LICENCES.md) identify the third-party model and runtime. Replacing the model requires checking its input format and supported operations; it is not enough to paste different bytes into `model.h`.

## Next: real measurements

Continue with [TinyML Power Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current) and its [firmware and PC tools](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Power-Analysis/). The [Test Summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary) connects the full learning journey to the [recorded results](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/).

## Complete firmware tree

<!-- ditronix-project-tree -->
```text
Getting-Started/
├── docs/
│   ├── CODE_GUIDE.md
│   ├── MODEL_AND_LICENCES.md
│   ├── OUTPUT.md
│   └── VALIDATION.md
├── examples/
│   ├── BOARD_VALIDATION.json
│   ├── board-output.txt
│   ├── board-sine-comparison.png
│   ├── board-sweep.csv
│   ├── HOST_VALIDATION.json
│   ├── host-output.txt
│   ├── host-sweep.csv
│   ├── ILLUSTRATION_PROVENANCE.json
│   ├── IPEM-S3AI-TinyML-OLED-Demonstration.jpg
│   ├── README.md
│   ├── sine-model-comparison.png
│   ├── TinyML-Illustration-Prompt.md
│   └── TinyML-Training-and-Inference.png
├── LICENSES/
│   ├── Apache-2.0.txt
│   └── GyverOLED-MIT.txt
├── scripts/
│   ├── build_host.py
│   ├── create_archive.py
│   ├── plot_output.py
│   ├── requirements-plot.txt
│   └── verify_output.py
├── tests/
│   ├── host/
│   │   ├── Arduino.h
│   │   ├── main.cpp
│   │   └── Wire.h
│   └── README.md
├── TinyML_Sine/
│   ├── model.h
│   ├── README.md
│   └── TinyML_Sine.ino
├── BUILD_VALIDATION.json
├── LICENSE
├── MODEL_PROVENANCE.json
├── PACKAGE_MANIFEST.json
├── platformio.ini
├── README.md
└── VERSION.md
```
<!-- /ditronix-project-tree -->

DitroniX.net
