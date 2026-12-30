# Board compatibility — Transformer Analysis 0.1.7-dev.1

## Other IPEM and EPEM monitors

Transformer selection and RMS-calibration principles can be useful across the monitor family. **The firmware in this example is specifically for S3-AI.** Metering-chip capability and the board control route must be checked separately.

| Board / variant | Meter raw-sample DMA mode | Selection/control route | Board-specific voltage guides |
|---|---|---|---|
| IPEM S3-AI | ATM90E36A: supported | GPIO42, with JP9 removed; verified in this bench series. | [Transformers](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Voltage-Transformers) · [Sense input](https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Voltage-Sense-Input) |
| IPEM SIX | Two ATM90E32AS devices: no documented E36-style raw DMA stream | Normal SPI metering; a generic schematic-symbol DMA label is not proof of a connected/supported streaming function. | [Transformers](https://docs.ditronix.net/projects/ipem-six/AC-Mains-Voltage-Transformers) · [Sense input](https://docs.ditronix.net/projects/ipem-six/AC-Mains-Voltage-Sense-Input) |
| IPEM Plus | ATM90E36A: supported | Fixed JP7 jumper on schematic 1.2606.104P; no MCU GPIO route shown. | [Transformers](https://docs.ditronix.net/projects/ipem-plus/AC-Mains-Voltage-Transformers) · [Sense input](https://docs.ditronix.net/projects/ipem-plus/AC-Mains-Voltage-Sense-Input) |
| EPEM | E36 supports raw DMA; E32 does not have the E36-style stream | E36 revision 2.2611.102: fixed JP5 jumper. E32 and E36 variants must be distinguished. | [Transformers](https://docs.ditronix.net/projects/epem/AC-Mains-Voltage-Transformers) · [Sense input](https://docs.ditronix.net/projects/epem/AC-Mains-Voltage-Sense-Input) |
| IPEM NB-IoT | ATM90E36A: supported | Fixed JP10 jumper on prototype 1.2606.101; later revisions need their own check. | [Transformers](https://docs.ditronix.net/projects/ipem-nb-iot/AC-Mains-Voltage-Transformers) · [Sense input](https://docs.ditronix.net/projects/ipem-nb-iot/AC-Mains-Voltage-Sense-Input) |
| IPEM PiHat | ATM90E36A: supported | Full/Lite PiHat: selectable manual control or PCA9671 P12 expander output; depends on DIP configuration. | [Transformers](https://docs.ditronix.net/projects/ipem-pihat/AC-Mains-Voltage-Transformers) · [Sense input](https://docs.ditronix.net/projects/ipem-pihat/AC-Mains-Voltage-Sense-Input) |
| IPEM Power and Energy Monitor | ATM90E36 variant supports raw DMA; E32 variant differs | Original E36 revision 1.2306.204P documents GP12 through the configurable auto-DMA solder link SJ14. | [Transformers](https://docs.ditronix.net/projects/ipem/AC-Mains-Voltage-Transformers) · [Sense input](https://docs.ditronix.net/projects/ipem/AC-Mains-Voltage-Sense-Input) |

- **S3-AI is not the only software-controlled DMA option.** The original IPEM has a [GP12 auto-DMA configuration](https://docs.ditronix.net/projects/ipem/Board-Solder-Jumps); PiHat uses [PCA9671 P12](https://docs.ditronix.net/projects/ipem-pihat/GPIO-Configuration-%E2%80%90-IPEM-PiHat). Their pins, control paths and host software differ from this example.
- The [IPEM SIX device reference](https://docs.ditronix.net/projects/ipem-six/Board-Devices-and-Functions) identifies two ATM90E32AS devices. Compare the [ATM90E32AS datasheet](https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/Atmel-46003-SE-M90E32AS-Datasheet.pdf) with the ATM90E36A raw-data interface before making DMA claims.
- A microcontroller using its own DMA peripheral for ordinary SPI transfers is not the same feature as the meter acting as a raw ADC-stream master.
- The Plus, EPEM-E36 and NB-IoT jumper routes above are schematic checks, not new DMA captures. PiHat/original-IPEM software-control routes are documented hardware options, not a claim that this S3 utility has been ported or tested on them.
- Use the exact board revision and assembly. This comparison does not establish a capability for every historical or future variant.


The prepared firmware build targets S3-AI only. The listed other-board routes are source-backed hardware/documentation checks, not hardware tests of this utility on those boards.

DitroniX.net
