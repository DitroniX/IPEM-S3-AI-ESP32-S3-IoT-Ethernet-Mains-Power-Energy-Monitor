------------------------------------------------------------
IPEM S3-AI bring-up
Firmware v1.2612.03
OLED detected at 0x3C
OLED display-on command acknowledged

------------------------------------------------------------
Hardware Configuration for ATM90E36A
AC Voltage Inputs:      Single phase - V1 gain used for V1, V2 and V3
Split AC Voltage:       Disabled
CT Current Clamps:      CT1, CT2 and CT3, with CTN for neutral

[Status Values]
System Status:          S0:0x00C0         S1:0x000C
Meter Status:           E0:0x0000         E1:0x0000
PASS  ATM90E36A - SPI/configuration readback

------------------------------------------------------------
Mains RMS Voltage
Voltage 1: 244.57 V
Voltage 2: 242.72 V
Voltage 3: 241.65 V
------------------------------------------------------------
Average Voltage: 242.98 V (V1~V2~V3)

------------------------------------------------------------
Mains RMS Current
Current CT1: 1.36 A     Power 333 W
Current CT2: 0.00 A     Power 0 W
Current CT3: 0.00 A     Power 0 W
Current CTN: 0.00 A
------------------------------------------------------------
Actual Total Current: 1.36 A (CT1~CT2~CT3)
Line Frequency: 50.07 Hz
ATM Die Temperature: 22 C

------------------------------------------------------------
I2C devices
PASS  ADS1115 - configuration and conversions verified
  50 samples per channel
  Raw V     VIN 1.263 | ADC1 0.592 | ADC2 0.591 | ADC3 0.001
  Scaled V  VIN 11.98 | ADC1 14.81 | ADC2 14.79 | ADC3 0.00
PASS  TMP102
  PCB 25.75 C | 78.35 F
PASS  24LC64 EEPROM - read 8 bytes
PASS  DS3231SN RTC - clock advances
  Oscillator-stop flag set. Verify stored time.

------------------------------------------------------------
W5500 Ethernet
PASS  W5500 Ethernet
  VDC 11.98 V | IP 192.168.111.183 | 100 Mbps | Gateway 192.168.111.1 | 2/2 replies

------------------------------------------------------------
Fixture interfaces
PASS  OneWire DS18B20 - ROM and scratchpad CRC valid
  Probe 20.25 C
PASS  Onboard microSD - 512-byte write/read/delete verified
  Capacity 32000.0 MB | Filesystem 0.1 MB used of 31982.0 MB

------------------------------------------------------------
Manual checks
CHECK OLED - verify board result and live phase readings
CHECK GPIO2 LED and dim blue RGB heartbeat
CHECK USER and RESET buttons, PoE power and connector fixtures
CHECK RS-485 - verify the test message at the receiver
INFO USB-C UART - serial output active; host connection is not detectable

------------------------------------------------------------
Board summary
VDC 11.98 V | Supply indication: PoE or 12 V DC input range (approx. 11-13 V)

PASS  Overall - 8 passed | 1 skipped | 0 failed

------------------------------------------------------------
Skipped checks
SKIP  Display panel microSD

------------------------------------------------------------
Passed checks
PASS  ATM90E36A
PASS  ADS1115
PASS  TMP102
PASS  24LC64 EEPROM
PASS  DS3231SN RTC
PASS  W5500 Ethernet
PASS  OneWire DS18B20
PASS  Onboard microSD
------------------------------------------------------------
TEST COMPLETED - ALL CHECKS COMPLETE