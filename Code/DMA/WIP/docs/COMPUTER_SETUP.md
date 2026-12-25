# Set up your computer for the DMA examples

- Start here if you have a Windows PC, Mac or Android tablet/phone and an IPEM S3-AI board.
- Windows and Mac can build/upload the firmware and run the Python tools. Android can send board commands once suitable firmware is installed.
- You need an internet connection for installation and the first firmware build, plus a **USB data cable**.
- **Java is not required.** These examples use C++ firmware and Python PC tools.

## Choose your device

- **Windows PC:** [Install the software](#1-install-the-computer-software), then [download the examples](#2-download-and-extract-the-complete-example). Follow the numbered walkthrough.
- **Mac:** read [Using a Mac](#using-a-mac) alongside the shared download, board and PlatformIO steps.
- **Android tablet or phone:** go to [Android serial-terminal setup](#using-an-android-tablet-or-phone). Firmware must already be installed; this route is for operating the examples.

## Jump to a step

[Software](#1-install-the-computer-software) · [DMA ZIP](#2-download-and-extract-the-complete-example) · [Board and USB port](#3-prepare-the-board-and-find-its-port) · [Build/upload](#4-build-and-upload-in-platformio) · [First board commands](#5-run-a-first-command-on-the-board) · [Windows Python tools](#6-prepare-the-python-pc-tools-on-windows) · [Mac](#using-a-mac) · [Android](#using-an-android-tablet-or-phone) · [Troubleshooting](#if-something-does-not-work)

## 1. Install the computer software

- Install [Visual Studio Code](https://code.visualstudio.com/download) for your operating system.
- Open VS Code. Open **Extensions**, search for **PlatformIO IDE** from PlatformIO, and install it.
- Allow PlatformIO's initial setup to finish. It supplies its own build tools and [PlatformIO Core terminal](https://docs.platformio.org/en/latest/core/installation/index.html).
- Install [Python 3 for Windows](https://www.python.org/downloads/windows/). Follow the installer instructions, then reopen PowerShell.
- The PC tools were checked locally with Python 3.11.7. Use a supported Python 3 version compatible with NumPy and Matplotlib.
- A separate Arduino IDE, Java installation or ESPHome installation is not needed for this first PlatformIO example.

## 2. Download and extract the complete example

- [Download DMA tools and examples (ZIP)](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/IPEM-S3AI-DMA.zip).
- This uses the Docs download system; Git is not required.
- On Windows, right-click the ZIP and choose **Extract All**. Work from the extracted files, not inside the ZIP.
- Open the extracted **IPEM-S3AI-DMA** folder. The folder containing **Code** is your **example root**.
- Keep the folder structure together: the firmware and ESPHome examples use shared files from `common`.

```text
IPEM-S3AI-DMA/
├── LICENSE
└── Code/DMA/
    ├── README.md
    ├── VERSION.md
    └── WIP/
        ├── PlatformIO/     Firmware project; contains platformio.ini
        ├── common/         Shared driver and version header
        ├── PC/             Python capture and analysis tools
        ├── ESPHome/        Separate development examples
        ├── docs/           Included instructions
        └── examples/       Saved measurements and plots
```

## 3. Prepare the board and find its port

- With all power disconnected, follow the [DMA Basics setup graphic](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode#getting-going-power-mode-first-then-jp9).
- For the `dma_switchable` example, set PM0/PM1 High / Normal and **remove JP9 completely**.
- Connect the board to your computer with the USB data cable. No CT load is needed for the first test.
- On Windows, open **Device Manager → Ports (COM & LPT)**. Note the board's COM number.
- **COM11 is only an example.** Use the port shown for your own board.
- If no port appears, check the cable first. If a driver is needed for the board's CH343 USB-UART, use the [official WCH Windows driver](https://www.wch-ic.com/downloads/CH343SER_ZIP.html).

## 4. Build and upload in PlatformIO

- In VS Code, use PlatformIO's **Open Project** and select `Code/DMA/WIP/PlatformIO` inside the extracted example root.
- Select the folder containing **platformio.ini**, not `src`, `PC` or the ZIP itself.
- Open the **PlatformIO Core CLI terminal** from PlatformIO. This is a terminal on your computer, not the board's serial monitor.
- Check that the terminal's working folder is `Code/DMA/WIP/PlatformIO`.
- Build the switchable firmware. The first build downloads the pinned ESP32 platform and libraries; wait for **SUCCESS**.

**Computer command — PlatformIO terminal:**

```powershell
pio run -e dma_switchable
```

- List the connected devices and confirm the port:

```powershell
pio device list
```

- Close any serial monitor, then upload. Replace COM11 with your port:

```powershell
pio run -e dma_switchable -t upload --upload-port COM11
```

- The project supplies the framework, compiler settings and libraries. Start with its pinned versions before experimenting with upgrades.

## 5. Run a first command on the board

- In the **PlatformIO terminal**, open the serial monitor at **115200 baud**:

```powershell
pio device monitor --port COM11 -b 115200
```

- You are now communicating with the board. The monitor is no longer interpreting PowerShell commands.
- Enter each of the following **board commands** separately, pressing Enter and waiting for the response:

**Board serial-monitor commands — not PowerShell:**

```text
version
rw
```

- `version` prints the installed firmware identifier.
- `rw` should report **DMACtrl R/W/restore PASS**. This proves ordinary SPI communication before trying DMA.
- Press **Ctrl+C** to close the PlatformIO monitor before using the Python serial helper or uploading again.
- USB can power this first upload/SPI check. Meaningful voltage/current waveforms require the separately prepared sensing fixture described in DMA Basics.

## 6. Prepare the Python PC tools on Windows

- Open the **example root** in File Explorer: the folder containing **Code**.
- Click File Explorer's address bar, type `powershell`, and press Enter. PowerShell opens in that folder.
- Check Python, then create a private environment for the PC tools:

**Computer commands — Windows PowerShell:**

```powershell
py --version
py -m venv .venv-dma
.\.venv-dma\Scripts\python.exe -m pip install pyserial numpy matplotlib
```

- `pyserial` communicates with the USB serial port.
- `numpy` performs numerical analysis; `matplotlib` creates the plots.
- Calling this environment's Python directly avoids activation or PowerShell execution-policy changes.
- Check the packages and list the ports:

```powershell
.\.venv-dma\Scripts\python.exe -c "import serial, numpy, matplotlib; print('PC tools ready')"
.\.venv-dma\Scripts\python.exe -m serial.tools.list_ports -v
```

- Close the board's serial monitor. Run a first logged check from PowerShell, replacing COM11:

```powershell
.\.venv-dma\Scripts\python.exe Code/DMA/WIP/PC/serial_capture.py --port COM11 --out capture/serial.log --command version --command rw
```

- The helper opens the port, sends board commands, saves their replies and closes the port.
- Elsewhere in these guides, `python` means the Python environment containing these packages. You can replace that word with `.\.venv-dma\Scripts\python.exe` when running from the example root.
- `scikit-learn` is optional for the separate NILM research script. It is not needed for this first serial capture and plot workflow.

## Using a Mac

- Install the macOS version of VS Code, PlatformIO IDE and [Python 3](https://www.python.org/downloads/macos/).
- Extract the same complete ZIP. The firmware and folder layout are the same.
- Use **Terminal** instead of Windows PowerShell. From the example root, create the PC environment with:

```shell
python3 -m venv .venv-dma
./.venv-dma/bin/python -m pip install pyserial numpy matplotlib
./.venv-dma/bin/python -m serial.tools.list_ports -v
```

- Replace `.\.venv-dma\Scripts\python.exe` with `./.venv-dma/bin/python` in the Windows examples.
- Serial ports typically look like `/dev/cu.usbserial-...` or `/dev/cu.usbmodem...`, not COM11. Use the exact result from the port list.
- The `pio` build commands and the board's `version`/`rw` commands stay the same; change the upload/monitor port.
- If required, obtain the matching [macOS USB-UART driver from WCH](https://www.wch-ic.com/downloads/CH34XSER_MAC_ZIP.html).
- The physical bench checks here used Windows; this section describes the Mac command differences, not a completed Mac validation run.

## Using an Android tablet or phone

### What you need

- An Android device with **USB host / OTG** support.
- A **USB data cable** matching the board and tablet. Some tablets also need an OTG adapter; a charge-only cable will not work.
- A USB serial-terminal app that supports the board's **CH343** interface or its compatible CDC-ACM mode.
- For example, [CRMT USB Serial Monitor](https://play.google.com/store/apps/details?id=com.mythosia.crmt) lists CH343 support and requires Android 8.0 or later. This is a candidate app, **not a tested recommendation for this board**.
- WCH also documents [Android USB host support for its serial chips](https://www.wch-ic.com/downloads/CH341SER_ANDROID_ZIP.html). A compatible app handles the USB interface; a Windows driver is not installed on Android.
- The board must already run the matching DMA example firmware. Use the Windows/Mac upload steps first, or have someone prepare it for you.

**Validation status:** Android operation has not yet been physically tested with this IPEM S3-AI. Tablet USB support, app compatibility and available USB power need checking on the chosen device.

### Connect and configure the terminal

1. With all supplies disconnected, check [DMA Basics and jumper setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode). The switchable example requires PM0/PM1 High / Normal and JP9 completely removed.
2. Start with the CT load off. Connect the tablet to the board's USB serial port using the data cable/OTG adapter.
3. Open the serial app, select the detected USB serial device and allow Android's USB-access prompt for that device. Android selects a USB device rather than a Windows COM11 port.
4. Set **115200 baud, 8 data bits, no parity, 1 stop bit (8N1)** and **no flow control**.
5. Set the send line ending to **LF / newline**. Send one command at a time and wait for its reply. Where the app exposes DTR/RTS controls, leave them inactive for normal operation; avoid toggling reset/boot controls.
6. Connect the terminal. If the board restarts when the port opens, wait for the startup message before sending commands.

### Try the first commands

These are **board commands entered in the Android serial app**, not PowerShell or Android shell commands:

```text
version
rw
regs
```

- `version` identifies the installed firmware.
- Require **DMACtrl R/W/restore PASS** from `rw` before trying DMA.
- `regs` displays diagnostic register values; physical units still need appropriate calibration.

### Run a short DMA check

- Prepare the isolated low-voltage sensing fixture as described in DMA Basics before expecting useful waveforms.
- After physically confirming JP9 is completely absent, enter each line separately:

```text
arm_removed
cap pair 4 3 0
rw
```

- `arm_removed` acknowledges your physical jumper check. It does not detect the jumper automatically.
- `cap pair 4 3 0` captures I1/V1 for three seconds at divider 4, with UDP off. It reports capture statistics and attempts to restore ordinary SPI.
- Confirm the final `rw` reports **PASS**. See [Examples and Testing](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples#4-capture-a-voltagecurrent-pair) for the result fields and failure procedure.
- This `cap` check does not create a waveform file. The separate `wave` command exports samples as text after capture; an app may save that output if it provides logging. Log format and completeness need validation before using it with the supplied PC parser.
- The CRMT listing says it does **not** save received data to a file. Use it for interactive checks; use the PC tools for the documented saved-capture workflow.
- Use Windows/Mac for the documented firmware build/upload and Python plotting workflow. A serial-terminal app alone does not run PlatformIO or these Python scripts.
- If the device is not detected, check USB host support, cable and CH343 app support. If the board keeps resetting, check the USB power arrangement rather than assuming a DMA fault.

## If something does not work

- **`pio` not recognised:** use PlatformIO's own terminal in VS Code. A separate PowerShell window may not have `pio` on its path.
- **`py` not recognised:** reopen PowerShell and check the Python installation. If your installation provides `python` instead, use it for the environment-creation command.
- **`No module named serial/numpy/matplotlib`:** install the packages using the same Python executable that runs the script.
- **Port busy/access denied:** close other serial monitors and capture programs, then retry with the correct port.
- **Board commands fail in PowerShell:** enter `rw`, `regs`, `cap` and `wave` in the running serial monitor, or pass them through `serial_capture.py --command`.
- **Shared header missing:** re-extract the complete pack and preserve `PlatformIO` beside `common`.

## Next steps

- Follow [DMA Examples and Testing](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples) for a first switched capture, sample export and plot.
- Read the [commented code walkthrough](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/docs/_files/CODE_TOUR.md/) before adapting the examples.
- Use the [ESPHome preparation guide](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/ESPHome/) for that separate development route. ESPHome validation remains pending.
