# Driver provenance and ownership

The receive driver derives from the published DitroniX DMA firmware suite 0.1.0-wip.1. Its original header and GPL-3.0 licence are retained. The logger's application version is independent of that suite version.

A small public release() helper is added to the example copy: it refuses a live/stalled slave, releases normal SPI only when DMA reads LOW, and leaves the mode input pulled low. Existing stream format, length/padding checks and capture restoration are unchanged.

SD uses the ESP-IDF SDSPI and FatFs APIs bundled with the pinned PlatformIO/Arduino toolchain. The example owns SPI3 exclusively by stage and unmounts/frees SD before recreating the ATM register driver. It does not combine unrelated SPIClass and IDF owners of the same active host.

The schematic names the microSD connections ATM_MOSI, ATM_MISO and ATM_SCLK. CS is GPIO 21, ATM CS GPIO 4 and expansion CS GPIO 3. Ethernet is a separate set of nets/controller pins. Production 1.2612.104 uses the electrical mapping confirmed by the user.

References: [SD shared-bus initialization](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/sdspi_share.html), [bundled-driver FAT API](https://docs.espressif.com/projects/esp-idf/en/v4.4.7/esp32s3/api-reference/storage/fatfs.html).

DitroniX.net
