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

"""Convert a firmware WAVE_BEGIN/WAVE_END serial capture to CSV and a plot."""
import argparse
import csv
import json
from pathlib import Path

# Same mask/order as the ATM driver and UDP decoder. The serial export already
# contains decoded integer counts; it must not be byte-swapped a second time.
CHANNELS = [(0x40, "I4"), (0x20, "I1"), (0x10, "V1"), (8, "I2"),
            (4, "V2"), (2, "I3"), (1, "V3")]


# Parse the saved text, not the serial port. Return metadata and consecutive
# sample rows from a complete waveform block with a preceding passing DMA result.
def extract(text):
    rows = []
    header = None
    ended = False
    status = None
    for line in text.splitlines():
        parts = line.strip().split(",")
        if parts[0] == "DMA" and len(parts) == 18:
            status = parts
        # Reject a sample block unless both capture format and SPI restoration passed.
        # Metadata records nominal timing and raw units so the CSV is not mistaken for
        # a calibrated volts/amps recording.
        elif parts[0] == "WAVE_BEGIN":
            if len(parts) != 5 or status is None or status[-2:] != ["1", "1"]:
                raise ValueError("Waveform lacks a passing capture and SPI restoration result")
            mask, width, count, rate = map(int, parts[1:])
            channels = [name for bit, name in CHANNELS if mask & bit]
            header = {"mask": mask, "width_bytes": width, "frames": count,
                      "nominal_sample_rate_hz": rate, "channels": channels,
                      "units": "uncalibrated ADC counts",
                      "timing": "nominal 8 kHz; independent continuity not established"}
            rows, ended = [], False
        # The first value is the zero-based ordinal. Require every row in order;
        # never silently join gaps or accept a missing channel value.
        elif parts[0] == "WAVE" and header is not None and not ended:
            values = list(map(int, parts[1:]))
            if len(values) != len(header["channels"]) + 1 or values[0] != len(rows):
                raise ValueError("Missing or malformed serial waveform row")
            rows.append(values)
        elif parts[0] == "WAVE_END":
            ended = True
    # A header alone is insufficient: the end marker and announced row count
    # must agree before any CSV is produced.
    if header is None or not ended or len(rows) != header["frames"]:
        raise ValueError("No complete waveform block in log")
    return header, rows


# USER OPTIONS: input serial log, output folder and optional static PNG.
# The output time axis uses the declared nominal rate, not a measured ADC clock.
def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--out", type=Path, default=Path("capture_serial"))
    parser.add_argument("--plot", action="store_true")
    # Label the actual fixture/load instead of assuming every capture has the CT off.
    parser.add_argument("--title", default="IPEM S3-AI: measured voltage and current waveforms")
    args = parser.parse_args()
    header, rows = extract(args.log.read_text(encoding="utf-8", errors="replace"))
    args.out.mkdir(parents=True, exist_ok=True)
    with (args.out / "waveforms.csv").open("w", newline="", encoding="utf-8") as handle:
        writer = csv.writer(handle)
        writer.writerow(["sample", "nominal_seconds", *header["channels"]])
        for sample, *values in rows:
            writer.writerow([sample, sample / header["nominal_sample_rate_hz"], *values])
    (args.out / "summary.json").write_text(json.dumps(header, indent=2), encoding="utf-8")
    # Plot channels separately because unloaded CT noise is tiny relative to the
    # voltage counts. Independent axes improve visibility; they are not comparable
    # physical scales. Agg writes files without requiring a graphical desktop.
    if args.plot:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        import numpy as np

        data = np.array(rows)
        fig, axes = plt.subplots(len(header["channels"]), 1, figsize=(10, 6), sharex=True, squeeze=False)
        for index, name in enumerate(header["channels"]):
            axis = axes[index, 0]
            axis.plot(data[:, 0] * 1000 / header["nominal_sample_rate_hz"], data[:, index+1], lw=0.8,
                      color="#087c87" if name.startswith("V") else "#4d6395")
            axis.set_ylabel(f"{name}\nADC counts")
            axis.grid(alpha=0.2)
        axes[-1, 0].set_xlabel("Nominal time (ms at 8 kHz)")
        fig.suptitle(args.title)
        fig.text(0.5, 0.015, "Physical capture; uncalibrated counts. Independent sample continuity has not been verified.", ha="center", fontsize=9)
        fig.tight_layout(rect=(0, 0.045, 1, 0.95))
        fig.savefig(args.out / "measured_serial_waveform.png", dpi=160)
        plt.close(fig)
    print(f"Saved {len(rows)} measured frames for {', '.join(header['channels'])} to {args.out}")


if __name__ == "__main__":
    main()
