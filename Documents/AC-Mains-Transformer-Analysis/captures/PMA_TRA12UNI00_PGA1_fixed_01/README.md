# PMA TRA12UNI00 - 240 V / 12 V / 3 VA bench capture

I test the P.M.A.-marked unit on IPEM S3-AI production revision 1.2612.104.
The photographed label confirms 240 V AC primary, 12 V AC secondary, 3 VA and
50/60 Hz. Alternate catalogue spellings include TRA12UN100 and TRA12UNIO;
check the actual label and supplier specification when ordering.

- Primary reference: **243.32 V RMS**, entered from the user's DMM display.
- Measured secondary: **14.03 V RMS**; five USB readings average 14.035376 V.
- Reference method: fixed measured value, not a live mains feed during this run.
- USB board power, AC sensing, existing shared single-phase setup, CT load off.
- Voltage PGA: **1x**. MMode1: **0x0000**.
- UgainA/B/C: **53645 / 53988 / 53952** (0xD18D / 0xD2E4 / 0xD2C0).
- Final convergence residual: at most **0.056614%** of the entered reference.
- Estimated V1 THD, harmonics 2-15: **3.75554%**; V2/V3: 3.75271% / 3.75210%.
- Two 1-second receive checks pass, with zero padding/short-frame errors and
  normal SPI restoration. Each saved preview contains 1,600 voltage samples.
- Actual firmware/PC utility: **0.1.7-dev.1**, adding optional OLED pages to the
  unchanged calibration/capture logic of the published 0.1.6 utility.

![Waveform shape and harmonics](results-comparison.png)

![Recorded voltage channels](results-voltage-channels.png)

These are short-record estimates through the complete transformer/divider/ADC
path. Timing is nominally 8 kHz; independent continuity and simultaneous primary
waveform measurements are not established. The reference is one entered number,
so its fixed statistics do not demonstrate mains stability. Original data and
version strings are retained. Calibration convergence is not independent accuracy.

The 110 V reference model TRA12UNI11 is **not tested in this series** and does not
inherit these voltage, gain or THD results.

[Full result and bench photographs](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis#results-pma)
 · [Transformer catalogue](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Voltage-Transformers#transformer-pma-tra12uni00)
 · [Utility instructions](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/Tools/Transformer-Analysis/)

DitroniX.net
