# Trace the current scaling

The E36's analogue gain, digital current PGA, RMS gain register and an application's multiplier are separate quantities. Copying only the current gain register can produce a different displayed result.

The ATM90E36A [datasheet, MMode1 register](https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/Atmel-46004-SE-M90E36A-Datasheet.pdf) defines:

- `0x34`, bits 1:0: I1 analogue PGA. Codes 0/1/2 select 1×/2×/4×.
- `0x34`, bits 15:14: digital PGA for all four current channels. Codes 0/1/2/3 select 1×/2×/4×/8×.
- `0x62`: phase-A current RMS gain code, separate from those PGA selections.
- The S3's post-read multiplier: software applied after converting the RMS register words.

## This bench's transfer from bring-up

We use the same clamp and unchanged hardware as the bring-up example. The supplied bring-up configuration uses:

| Quantity | Bring-up | Preserved transformer-test configuration |
| --- | --- | --- |
| MMode1, register 0x34 | 0x5555 | 0x0000 |
| I1 analogue PGA | 2× | 1× |
| Current digital PGA | 2× | 1× |
| IgainA, register 0x62 | 16750 | 30000 |
| S3 CT1 multiplier | 2 | Initially 1 |

To transfer the existing bring-up readout scaling while retaining the lower hardware gain:

```text
new software multiplier
  = (reference analogue PGA × reference digital PGA × reference Igain × reference software multiplier)
    / (present analogue PGA × present digital PGA × present Igain)

  = (2 × 2 × 16750 × 2) / (1 × 1 × 30000)
  = 4.4666667
```

Send in the board serial monitor, only for this verified configuration:

```text
scale current 4.4666667
```

The other two current channels use the same transferred factor here because their bring-up Igain is 33500 with software multiplier 1, while their present Igain is also 30000. This equality is specific to these settings; the first example's shared multiplier is not suitable for arbitrary mixed CTs or per-channel ratios.

The observed CT1 readout changes from approximately 0.307 A to 1.37 A without writing any E36 register. At about 242 V, the derived apparent power is approximately 333 VA. The two 360-ohm parallel resistors provide a nominal 180-ohm consistency check; resistor tolerance and temperature make this unsuitable as a precision calibration reference.

This transfers an existing calibration convention. It does not independently certify the CT, resistor, phase or power measurements. Keep `calibration_verified=false`. The report must retain the original settings, formula, final multiplier and comparison readings.

## Avoid double scaling

Once these final readings include the multiplier, do not multiply them by the PGA ratios again in the browser, Home Assistant, logging tool or model. That would inflate current and derived VA by the extra factor.

Changing a register gain or multiplier invalidates this model's settings identifier. Finish scaling first, then record all training and evaluation sessions under the same configuration.

## RMS offset registers

The retained phase-A/B/C current RMS offsets are `IoffsetA` **0x64**, `IoffsetB` **0x68** and `IoffsetC` **0x6C**. All three contain **0x0000** in this bench configuration. The voltage RMS offsets at 0x63/0x67/0x6B are also zero.

These are E36 calibration registers. The application preserves them. They are separate from the user voltage display cutoff, which operates on the final scaled voltage and leaves the underlying measurements unchanged.

## Related TinyML pages

[Firmware and training instructions](../README.md) · [E36 Integration](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-E36-Integration) · [Test Summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary) · [Recorded results](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/)

DitroniX.net
