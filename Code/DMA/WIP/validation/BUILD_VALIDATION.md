# Validation status

See [local build and physical validation](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/DMA/WIP/validation/_files/LAB_VALIDATION_2026-12-25.md/). The original handover's six successful builds were historical compilation results. All three current Arduino policies compile locally; only the switchable Arduino policy has been physically tested here. Current ESPHome revalidation, physical Ethernet and calibrated load tests remain pending.

## Educational comments and additional comparison captures

The comment pass covers 20 source/configuration/dependency files. C++ token streams, Python syntax trees, parsed YAML/INI and dependency entries were compared before subsequent PC display/I/O refinements: the annotation pass preserved their executable/configuration content. The PC tools additionally gained an optional plot title, fixture-neutral limitation wording and explicit UTF-8 text I/O.

All three Arduino policies compiled locally after annotation. The PC protocol suite passed 4/4 tests; both new real serial captures parsed as 1,600 complete frames; truncated/missing-row logs were rejected; numerical analysis matched the pre-comment baseline; known-signal power maths passed. ESPHome YAML settings were preserved, but current ESPHome compile/hardware validation remains pending.

Two user-authorised `wave pair 4 1` comparisons passed on the existing firmware 0.1.0-wip.1: CT1 load on before rectifier-feed disconnection, and USB power with the AC-to-rectifier feed removed. Each accepted 8,012 frames, reported zero short/padding errors and restored SPI. Their saved-preview voltage THD estimates were 7.03% and 5.56%, respectively; these are illustrative finite-record values, not calibrated THD measurements. See the rendered waveform-comparison guide for conditions and limitations.
