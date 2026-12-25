# DMA protocol and engineering notes

- ATM SPI: CS GPIO4, SDI/MOSI GPIO6, SDO/MISO GPIO5, SCLK GPIO7, reset GPIO16, DMA_CTRL GPIO42, IRQ0 GPIO38, IRQ1 GPIO1. SD CS GPIO21 and expansion CS GPIO3 deselected.
- W5500 SPI: CS GPIO10, MOSI GPIO11, MISO GPIO13, SCLK GPIO12, reset GPIO15, IRQ GPIO14. Arduino Ethernet library uses global SPI (FSPI/SPI2); shared meter core reserves SPI3.
- PM0 JP14 and PM1 JP17 both High for normal measurement.
- ATM normal SPI: single 32-clock register transaction, MSB first, 16-bit address with bit15 = read, 16-bit word. Start at 50 kHz; timing table limits normal SPI nominally to 1.2 Mbps, tested sweep capped 1MHz.
- ATM DMA: configure 0x0E while DMA_CTRL Low; switch ESP to slave first; then assert DMA_CTRL. Physical unloaded testing established that PIN_DIR_SEL=0 sends valid waveform data on ATM SDO/GPIO5 on this board. Route GPIO5 to the ESP SPI-slave MOSI receive input; disable the ESP MISO output. The original GPIO6 receive mapping produced constant samples and nonzero padding in every slot. See the local lab report. Clock mode CPOL0/CPHA0. Deassert DMA_CTRL, drain/wait, restore SPI master and original register. Never write registers in ATM master mode.
- DMACtrl B datasheet (Atmel-46004B), b15..9 mask order I4,I1,V1,I2,V2,I3,V3. Some earlier sheets reverse labels: use revision B. 32-bit slots carry signed 24-bit ADC + 8 pad bits, 24-bit slots carry the ADC value alone. ADC rate 8 kHz (125 us groups); SCLK = 16.384 MHz / [2(div+1)]. Rated master DMA bit rate max 1.8 Mbps, divider 4 gives 1.6384 MHz; divider 3 gives 2.048 MHz and is excluded. Valid settings require group + two idle clocks to fit into 125 us.
- Full three-phase 6×32: 192,000 bytes/s, 1.536 Mbit/s payload. Seven channels × 32 would need 1.792 Mbit/s payload, cannot fit inside the divider-4 window; seven × 24 gives 168,000 bytes/s, 1.344 Mbit/s. ESP32 SPI slave GDMA RX requires word aligned buffers and transfer lengths; 18/21-byte frames use FIFO. Exact transaction length, pad and approximate frame rate are checked.
- RX uses separate bounded descriptors, and packet queue copies payload before recycling the RX transaction. No WiFi; never mount SD or use expansion bus during capture.
- Caution: SPI master clock listed is requested; measure actual frequency, CS setup/hold and duty cycle with isolated logic analyser. No lossless assertion without external clock/frame count and waveform continuity. A stall leaves the fixed-high receiver passive, or GPIO42 Low in switchable mode; reboot before retry.

## Ethernet protocol IPD1

UDP destination port 5000. Header exactly 32 bytes, little endian; raw ADC samples big endian. Struct layout: magic 4 ASCII, version u8, kind u8 (0 waveform, 1 synthetic), mask u8, width in bytes u8, frames u16, bytes u16, run/session u32, packet sequence u32, first captured-frame ordinal u32, device timestamp microseconds u64. Payload <=1200 bytes; whole frames only. The ordinal counts accepted frames, not independently observed CS pulses; nominal time must not be used for precise phase/FFT if capture loss is suspected. STAT text summary is best effort UDP (serial log authoritative). Receiver stores length-prefixed original datagrams for replay.

## Primary references
- Microchip ATM90E36A datasheet Atmel-46004B: https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/Atmel-46004-SE-M90E36A-Datasheet.pdf (sections 4.2, 4.3, 6.2, 6.4, 7.1, 7.3)
- https://docs.ditronix.net/projects/ipem-s3-ai/GPIO-Pin-Matrix
- https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
- https://docs.ditronix.net/projects/ipem-s3-ai/Power-Mode-Error---Not-Correct-Data-from-ATM90E36A
- https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/spi_slave.html
- https://esphome.io/components/ethernet/
