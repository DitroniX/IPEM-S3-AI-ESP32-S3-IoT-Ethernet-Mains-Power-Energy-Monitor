# Dave Williams, DitroniX 2019-2026 (ditronix.net)
# IPEM S3-AI | ESP32-S3 | ATM90E36A | SPI / DMA waveform examples
# Example suite version: 0.1.0-wip.1
# Development example: verify hardware, timing and calibration before use.
# Website: https://ditronix.net
# Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
# DMA source: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code/DMA
# DMA basics: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
# Examples: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples
# Home Assistant / ESPHome: https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI
# Repository licence and notices apply; supplied AS IS.

"""Run bounded, sequential DMA lab commands; preserve output and stop on errors."""
import argparse
import datetime
import json
import pathlib
import re
import time

import serial


# Collect bytes until the required completion marker AND a quiet interval.
# A quiet gap alone can occur before a DMA capture ends, so markers prevent
# truncating results. timeout/quiet are seconds and use a monotonic clock.
def receive(port, timeout, quiet=0.8, require_data=True, marker=None):
    data = bytearray()
    deadline = time.monotonic() + timeout
    last = time.monotonic()
    while time.monotonic() < deadline:
        chunk = port.read(4096)
        if chunk:
            data.extend(chunk)
            last = time.monotonic()
        elif time.monotonic() - last >= quiet and (data or not require_data) and (marker is None or marker in data):
            return bytes(data), True
    return bytes(data), False


# Run exactly the --command lines the user supplies, in order. This helper
# cannot inspect jumpers; arm_removed must follow the documented physical checks.
def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", default="COM11")
    parser.add_argument("--out", required=True)
    parser.add_argument("--command", action="append", default=[])
    args = parser.parse_args()
    output = pathlib.Path(args.out)
    output.parent.mkdir(parents=True, exist_ok=True)
    records = []
    port = serial.Serial()
    port.port, port.baudrate, port.timeout = args.port, 115200, 0.1
    # Set control-line states before opening the port to avoid an unnecessary
    # reset on common USB-UART boards. Close other monitors before opening this port.
    port.dtr = port.rts = False
    with output.open("w", encoding="utf-8") as log:
        # Preserve complete UTF-8 output in the log and JSON sidecar. Only the console
        # preview is shortened; the saved evidence is not truncated.
        def record(command, data, complete):
            text = data.decode("utf-8", errors="replace")
            log.write(f"\n>>> {command}\n{text}\n")
            log.flush()
            preview = text if len(text) < 6000 else text[:1600] + "\n[full response saved in log]\n" + text[-1200:]
            print(f"\n>>> {command}\n{preview}".encode("ascii", "backslashreplace").decode(), flush=True)
            records.append({"time": datetime.datetime.now().isoformat(), "command": command,
                            "complete": complete, "output": text})
            output.with_suffix(".json").write_text(json.dumps(records, indent=2), encoding="utf-8")
            return text

        port.open()
        try:
            data, complete = receive(port, 4, require_data=False)
            record("initial output", data, complete)
            if b"invalid header" in data:
                raise RuntimeError("Board is not reaching application firmware")
            # Do not pipeline commands: send one, wait for its complete response, then
            # check its success before the next. Fixed host timeouts suit the short lab
            # examples; captures near the firmware 120 s maximum need longer host timeouts.
            for command in args.command:
                port.write((command + "\n").encode("ascii"))
                port.flush()
                # A cap response contains DMA statistics; wave needs WAVE_END; sweep needs
                # SWEEP_DONE. These markers describe different amounts of work.
                marker = b"DMA," if command.startswith(("cap ", "cap24 ", "cap_sdo ")) else None
                if command.startswith("wave "):
                    marker = b"WAVE_END"
                if command.startswith("sweep "):
                    marker = b"SWEEP_DONE"
                data, complete = receive(port, 50 if command.startswith("sweep ") else 25, marker=marker)
                text = record(command, data, complete)
                if not complete or not text.strip():
                    raise RuntimeError(f"No completed response for {command}")
                # Stop on explicit device errors or reset messages. help is exempt because
                # its column descriptions include words such as failed_pairs.
                if command != "help" and re.search(r"\bFAIL\b|\bfailed\b|suspect|Invalid|Unknown|unavailable|Guru Meditation|rst:|Not ready", text, re.I):
                    raise RuntimeError(f"Device reported failure during {command}; stopped")
                if command == "rw" and "DMACtrl R/W/restore PASS" not in text:
                    raise RuntimeError("Missing explicit register R/W/restore PASS")
                if command == "arm_removed" and "ARMED:" not in text:
                    raise RuntimeError("Missing explicit arm acknowledgement")
                # For switched captures, require BOTH format_ok=1 and restored=1 in the
                # final two CSV fields. Do not continue after a failed return to register mode.
                if command.startswith(("cap ", "cap24 ", "cap_sdo ")):
                    lines = [line for line in text.splitlines() if line.startswith("DMA,")]
                    if len(lines) != 1 or lines[0].split(",")[-2:] != ["1", "1"]:
                        raise RuntimeError("Capture format or SPI restoration did not pass")
        # Release COM even if validation raises an error, so another monitor can open it.
        finally:
            port.close()


if __name__ == "__main__":
    main()
