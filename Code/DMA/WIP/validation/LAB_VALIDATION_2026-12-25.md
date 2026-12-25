# Physical DMA lab validation — 25 December 2026

Board: IPEM S3-AI, ESP32-S3 revision v0.2, detected 16 MB flash and 8 MB embedded PSRAM. Arduino example uses an 8 MB flash layout and no PSRAM. User confirmed JP9 removed, PM0/PM1 High, AC sensing connected and CT load off. No current load was introduced.

## Build and upload

PlatformIO espressif32 6.9.0; framework-arduinoespressif32 3.20017.241212+sha.dcc1105b (Arduino 2.0.17); Ethernet 2.0.2; esptool 4.5.1. All three final Arduino policies compile. Only dma_switchable was uploaded and physically tested. Upload hashes verified. Fixed-policy and ESPHome hardware tests remain pending; the corrected core has not yet been revalidated under ESPHome.

## Selected passing unloaded runs

| Profile | Slot bits | Duration | Accepted frames | Frames/s | Payload kbit/s | Short | Pad errors | SPI restored |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| pair | 32 | 1 s preview run | 8013 | 8001.142 | 512.073 | 0 | 0 | Yes |
| single | 32 | 10 s | 80018 | 8000.682 | 1280.109 | 0 | 0 | Yes |
| three | 24 | 3 s | 24013 | 8000.493 | 1152.071 | 0 | 0 | Yes |
| all | 24 | 3 s | 24013 | 8000.493 | 1344.083 | 0 | 0 | Yes |
| split | 32 | 3 s | 24013 | 8000.613 | 1024.078 | 0 | 0 | Yes |
| neutral | 32 | 3 s | 24014 | 8000.832 | 512.053 | 0 | 0 | Yes |

SPI: 200 read/echo pairs at each requested clock, 50 kHz, 100 kHz, 200 kHz, 400 kHz, 600 kHz, 800 kHz and 1 MHz: zero failed pairs. Transaction throughput about 2,137–16,458/s.

Pair sweep: dividers 4–13 passed, requested SCLK 1.6384 MHz down to 585.1 kHz; nominal ADC cadence stayed near 8 kHz and payload near 512 kbit/s. The final guarded sweep skipped 14/15 and completed without framing errors or SPI recovery failures.

## Findings and limits

Original receive on GPIO6: about 8 kHz frame cadence, constant sample values and nonzero padding in every 32-bit slot. Input-only GPIO5 test produced valid dynamic samples and zero short/pad errors. Default RX was corrected to GPIO5, with ESP MISO output disconnected.

Before the timing guard, six-channel 32-bit capture at divider 4 returned 1 accepted frame and 24,012 short frames; pair at divider 14 returned 1 accepted frame and 24,012 short frames. Both retained SPI restoration. Both frame formats occupy about 117.2 us of the 125 us frame window. The final example reserves >=15 us for receiver rearming, rejects these settings and recommends three-phase 24-bit capture. The exact hardware timing failure mechanism remains unproven without an external trace.

A bounded 1,600-frame raw I1/V1 preview was saved after capture stopped. The plotting parser verified consecutive rows and a complete end marker; truncated/missing-row fixtures were rejected. Its voltage frequency estimate was 50.09 Hz at assumed 8 kHz timing; illustrative windowed voltage THD over harmonics 2–15 was about 6.92%. This describes the sensing fixture, not a calibrated standards measurement. The power mathematics was checked separately using a known synthetic sine/phase pair, with no synthetic output presented as hardware data.

The original four host protocol tests pass, including corruption rejection and UDP loopback. UDP loopback is a host check, not a physical Ethernet throughput result.

Register voltages were roughly 317–319 V, frequency about 50.1 Hz and unloaded currents about 0.001 A with the existing gain setup. These are uncalibrated register observations. No reference-meter calibration, current-load performance, independent sample continuity, actual SCLK trace, Ethernet throughput, fixed-jumper comparison or ESPHome hardware validation is claimed.

The initial ESP boot region read entirely erased for its first 64 KB. Installing the bootloader/partition table/application cleared the repeated invalid-header boot failure. A power cycle alone had not resolved it.
