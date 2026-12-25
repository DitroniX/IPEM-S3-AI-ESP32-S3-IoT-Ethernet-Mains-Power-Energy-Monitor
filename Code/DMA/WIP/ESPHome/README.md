# DMA ESPHome development examples

The canonical firmware is in the S3 repository. Start with [DMA Basics](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode) and [measured Arduino-framework tests](https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples). See [Home Assistant integration context](https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI).

PM0 and PM1 must be High / Normal. The switchable YAML requires JP9 completely removed. Fixed-policy YAMLs require their documented shunt position. The corrected shared receive core has not yet been recompiled or physically tested under ESPHome. Review pins, validate/compile the YAML, configure credentials and API/OTA authentication, and install only one firmware at a time.
