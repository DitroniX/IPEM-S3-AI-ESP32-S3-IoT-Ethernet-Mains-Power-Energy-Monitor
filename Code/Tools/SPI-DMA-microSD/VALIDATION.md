# Logger validation - recorded bench results

| Check | Actual result |
| --- | --- |
| Application | 0.1.0-dev.3, Arduino/PlatformIO, pinned espressif32@6.9.0 |
| Board | Production 1.2612.104 / COM11; JP9 removed, PM0/PM1 Normal |
| Cold startup | User confirms full power cycle; SD-first logger reports ready/no fault |
| Capture stimulus | User confirms AC sensing on; current load off |
| Reported card | APPSD, 33,554,432,000 bytes; mounted filesystem 33,535,557,632 bytes |
| Capacity/free-space guard | Passes before every write; reserve and worst-case burst allowance retained |
| Exclusive create / write/read probe | Six passes; no existing file overwrites, formats or deletes |
| SPI-only storage | One pass: card probe, register CSV write/flush and return to SPI |
| DMA plus SD storage | Five passes; total 8,056 frames with zero reported length/padding failures |
| Binary and waveform CSV readbacks | Both pass for all five DMA runs |
| Post-SD register restoration | Six passes; saved mode/gain fingerprint and R/W restoration checked |
| Final buffered export | 1,611 frames /25,776 raw bytes reconstructed and hashed |
| Original firmware restoration | Full flash written/hash verified; 16 valid TinyML 0.1.0-dev.4 records, 102 untouched |
| Status | Published development example; scope and limits below |

METER.CSV and INFO.TXT writes are checked/flushed; direct byte/value readback is performed for CHECK.BIN, RAW.BIN and WAVE.CSV. The test does not claim whole-card capacity/endurance, calibrated electrical accuracy or independent ADC sample continuity.

This application alternates 200 ms DMA bursts with SD stages of about 5.45–6.05 seconds in the deliberately conservative 400 kHz configuration. Continuous or simultaneous DMA+SD logging and network+SD streaming remain untested. These results do not resolve the separate ESPHome reception investigation.

DitroniX.net
