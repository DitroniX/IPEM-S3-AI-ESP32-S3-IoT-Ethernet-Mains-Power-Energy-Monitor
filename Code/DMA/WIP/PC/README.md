# DMA PC tools

- Start with [Computer Setup](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Computer-Setup) for Windows and Mac installation instructions.
- Use Python for these tools; Java is not required.
- Close the serial monitor before a Python tool opens the same port.
- `serial_capture.py` sends commands and saves the board's replies.
- `serial_waveform.py` decodes exported sample rows and creates waveform files; see each script's `--help` for its supported arguments.
- Follow [DMA Examples and Testing](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples) for capture, export and plotting steps.
- [Download DMA tools and examples (ZIP)](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/IPEM-S3AI-DMA.zip) to keep these tools with their matching firmware and shared code.
