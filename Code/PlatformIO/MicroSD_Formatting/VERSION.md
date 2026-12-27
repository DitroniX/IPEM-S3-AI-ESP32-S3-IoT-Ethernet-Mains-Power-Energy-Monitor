# microSD Format and Test revisions

## 0.1.0-dev.3

- OLED heading expanded to IPEM S3-AI MicroSD at user request.
- Display-heading/version change only; card and confirmation logic unchanged from physically tested dev.2.
- This heading revision is compile-checked; no additional card formatting is required or claimed.

## 0.1.0-dev.2

- OLED heading changed to IPEM S3-AI.
- Startup opens a 60-second confirmation window from reboot at user request; no serial command needed. Three-second fresh USER hold is unchanged; OLED shows seconds remaining.
- Two onboard FAT32 formats and four exact 4 KiB write/read checks pass on production 104. USER confirms the format; the OLED pass and green RGB pulse are observed.
- Dev.1 card detection, non-destructive 4 KiB read/write, indicators and two 30-second confirmation timeouts also pass. The attempted dev.2 timeout check is interrupted by a USER hold and becomes the second format; a 60-second expiry result is not claimed.

## 0.1.0-dev.1

- Initial Arduino development example for one onboard or external card.
- Explicit serial arming plus fresh three-second USER confirmation within 30 seconds.
- FAT32 formatting followed by exact 4 KiB write/read verification.
- Independent heartbeat, dim RGB states and optional SSD1306 OLED activity/confirmation graphics.
- Grouped educational comments, setup instructions and capacity/filesystem notes.
- Compile validation only; no hardware upload or destructive card test performed.

DitroniX.net
