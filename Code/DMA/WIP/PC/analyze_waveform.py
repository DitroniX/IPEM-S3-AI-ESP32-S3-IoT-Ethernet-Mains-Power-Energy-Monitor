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

"""Illustrative RMS/frequency/harmonic analysis of raw DMA CSV, not a calibrated meter."""
import argparse
import csv
import json
from pathlib import Path
import numpy as np


# Input: matching raw voltage/current arrays and assumed samples/s. Optional
# vscale (V/count) and iscale (A/count, including polarity) must be supplied
# together. Output: a JSON-ready result; no calibration factors are invented.
def analyze(voltage, current, rate, vscale=None, iscale=None, harmonics=15):
    v = np.asarray(voltage, dtype=float)
    i = np.asarray(current, dtype=float)
    if len(v) < 128 or len(v) != len(i) or not np.isfinite(v).all() or not np.isfinite(i).all():
        raise ValueError("Need matching finite voltage/current samples, at least 128 frames")
    if not np.isfinite(rate) or rate <= 0:
        raise ValueError("Sample rate must be positive and finite")
    # Remove record DC offsets before AC RMS, zero crossings and harmonics.
    # This does not correct clipping, transformer distortion or phase error.
    v = v-v.mean()
    i = i-i.mean()
    # Use positive-going voltage crossings with linear interpolation between samples.
    # Retain only candidate periods in the 40-70 Hz band; short/noisy records can fail.
    # This is an illustrative estimate, not the ATM frequency register.
    indices = np.flatnonzero((v[:-1] <= 0) & (v[1:] > 0))
    crossings = indices-v[indices]/(v[indices+1]-v[indices])
    periods = np.diff(crossings)
    periods = periods[(periods > rate/70) & (periods < rate/40)]
    if len(periods) < 2:
        raise ValueError("Could not establish a 40–70 Hz voltage period from this capture")
    frequency = float(rate/np.mean(periods))
    # Hann-window the finite record to reduce spectral leakage. Evaluate at the
    # estimated fundamental and its multiples, stopping before the Nyquist limit.
    # Amplitudes are peak ADC counts; this is not a standards-compliant THD method.
    window = np.hanning(len(v))
    times = np.arange(len(v))/rate
    harmonic_rows = []
    for order in range(1, harmonics+1):
        if order*frequency >= rate/2:
            break
        amplitude = abs(2*np.sum(v*window*np.exp(-2j*np.pi*frequency*order*times))/window.sum())
        harmonic_rows.append({"order": order, "frequency_hz": order*frequency,
                              "peak_adc_counts": float(amplitude)})
    # Report each harmonic relative to the estimated fundamental amplitude.
    # THD below sums available orders 2..harmonics; it is not a full-band noise metric.
    fundamental = harmonic_rows[0]["peak_adc_counts"]
    for row in harmonic_rows:
        row["percent_of_fundamental"] = 100*row["peak_adc_counts"]/fundamental
    # AC RMS is sqrt(mean(x^2)) after DC removal. Do not substitute peak/sqrt(2)
    # when the measured waveform is distorted.
    vrms, irms = float(np.sqrt(np.mean(v*v))), float(np.sqrt(np.mean(i*i)))
    result = {"frames": len(v), "assumed_sample_rate_hz": rate,
              "duration_s": len(v)/rate, "voltage_ac_rms_counts": vrms,
              "current_ac_rms_counts": irms, "voltage_frequency_estimate_hz": frequency,
              "voltage_thd_estimate_percent": float(100*np.sqrt(sum(r["peak_adc_counts"]**2 for r in harmonic_rows[1:]))/fundamental),
              "voltage_harmonics": harmonic_rows, "calibrated_power_estimates": None,
              "limitations": ["Nominal sample timing; independent capture continuity must be verified.",
                              "Windowed finite-record harmonic estimates, not a standards-compliant THD measurement.",
                              "Load conditions and calibration must be recorded independently; this script does not establish them."]}
    # Keep engineering-unit power disabled unless both calibrated scales exist.
    # A negative current factor can correct verified CT polarity; zero is invalid.
    if (vscale is None) != (iscale is None):
        raise ValueError("Provide both calibrated scale factors, or omit both")
    if vscale is not None:
        if not np.isfinite(vscale) or not np.isfinite(iscale) or vscale <= 0 or iscale == 0:
            raise ValueError("Use a positive finite V/count factor and nonzero finite A/count factor")
        v, i = v*vscale, i*iscale
        # Instantaneous-product mean gives real W; RMS product gives apparent VA.
        # Their ratio is total power factor, including distortion. Gain, polarity,
        # offset and phase calibration are prerequisites; unloaded noise proves none.
        real = float(np.mean(v*i))
        apparent = float(np.sqrt(np.mean(v*v)*np.mean(i*i)))
        result["calibrated_power_estimates"] = {"voltage_ac_rms_v": vrms*vscale,
            "current_ac_rms_a": irms*abs(iscale), "real_power_w": real,
            "apparent_power_va": apparent, "power_factor": real/apparent if apparent else None,
            "active_energy_wh_for_record": real*len(v)/rate/3600}
        result["limitations"].append("Power/energy require valid gain, offset, polarity and phase calibration; none is supplied by this script.")
    return result


# USER OPTIONS: choose CSV channel columns and nominal sample rate. Optional
# --voltage-scale/--current-scale enable physical power estimates only after
# independent calibration; omit them to keep honest raw-count diagnostics.
def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", type=Path)
    parser.add_argument("--out", type=Path, default=Path("analysis"))
    parser.add_argument("--sample-rate", type=float, default=8000)
    parser.add_argument("--voltage", default="V1")
    parser.add_argument("--current", default="I1")
    parser.add_argument("--voltage-scale", type=float)
    parser.add_argument("--current-scale", type=float)
    parser.add_argument("--plot", action="store_true")
    args = parser.parse_args()
    with args.csv.open(newline="", encoding="utf-8") as handle:
        rows = list(csv.DictReader(handle))
    result = analyze([float(r[args.voltage]) for r in rows], [float(r[args.current]) for r in rows],
                     args.sample_rate, args.voltage_scale, args.current_scale)
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out/"analysis.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
    with (args.out/"voltage_harmonics.csv").open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=result["voltage_harmonics"][0].keys())
        writer.writeheader()
        writer.writerows(result["voltage_harmonics"])
    # Static harmonic chart describes this particular captured sensing waveform.
    # Do not interpret the supplied unloaded example as current-load validation.
    if args.plot:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        rows = result["voltage_harmonics"]
        fig, axis = plt.subplots(figsize=(9, 4.5))
        axis.bar([r["order"] for r in rows], [r["percent_of_fundamental"] for r in rows], color="#087c87")
        axis.set(xlabel="Voltage harmonic order", ylabel="Amplitude (% of fundamental)",
                 title="Measured sensing-fixture waveform: illustrative voltage harmonics")
        axis.set_xticks([r["order"] for r in rows])
        fig.text(.5, .015, "0.2-second record; nominal 8 kHz timing. Not a calibrated or standards-compliant harmonic measurement.", ha="center", fontsize=8)
        fig.tight_layout(rect=(0,.06,1,1))
        fig.savefig(args.out/"voltage_harmonics.png", dpi=160)
        plt.close(fig)
    print(json.dumps({k: v for k, v in result.items() if k != "voltage_harmonics"}, indent=2))


if __name__ == "__main__":
    main()
