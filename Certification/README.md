# IPEM S3-AI certification documents

<!-- ditronix-resource-guide -->

Certification and compliance reference documents. Each PDF identifies the equipment and scope it covers.

[IPEM S3-AI documentation](https://ditronix.github.io/projects/ipem-s3-ai/) · [Datasheets and Information](../Datasheets%20and%20Information/README.md)

## RF Module Certification

These reports cover the named radio modules and the tests identified in each report.

### Europe (CE)

**United Kingdom.** Great Britain recognises CE marking for products covered by the applicable regulations. In Northern Ireland, CE marking applies under the relevant rules, with UKNI added where a UK conformity assessment body carries out a required third-party assessment. See [UK government guidance for Great Britain](https://www.gov.uk/guidance/placing-ukca-or-ce-marked-products-on-the-market-in-great-britain) and [Northern Ireland radio equipment guidance](https://www.gov.uk/government/publications/radio-equipment-regulations-2017/radio-equipment-regulations-2017-northern-ireland).

- [ESP32-S3-WROOM-1U CE Certification](ESP32-S3-WROOM-1U%20CE%20Certification.pdf)

### United States (FCC)

- [ESP32-S3-WROOM-1U FCC Certification](ESP32-S3-WROOM-1U%20FCC%20Certification.pdf)

### Canada (IC / ISED)

- [ESP32-S3-WROOM-1U IC Certification](ESP32-S3-WROOM-1U%20IC%20Certification.pdf)

### Other regional documents

- [ESP32-S3-WROOM-1U SRRC](ESP32-S3-WROOM-1U%20SRRC.pdf)

### RF test tools

[RF test tools in Code Docs](https://docs.ditronix.net/code/rf-test-tools/) explains the vendor firmware and reference examples.

- [ESP32-S3 RF test guide](https://docs.espressif.com/projects/esp-test-tools/en/latest/esp32s3/development_stage/rf_test_guide/rf_test_guide.html)

## Wireless programme and interoperability records (includes Bluetooth / BLE)

- [ESP32-S3 Module BQB Certification](ESP32-S3%20Module%20BQB%20Certification.pdf)
- [ESP32-S3-WROOM-1U WFA Certification](ESP32-S3-WROOM-1U%20WFA%20Certification.pdf)

## Ethernet and Power over Ethernet (PoE)

These component and board references support the technical documentation for the wired Ethernet and isolated PoE circuits on IPEM S3-AI board revision 1.2611.104.

- [IPEM S3-AI PoE guide](https://docs.ditronix.net/projects/ipem-s3-ai/PoE-%28Power-over-Ethernet%29) — board configuration and PoE operation.
- [WIZnet W5500 Ethernet controller datasheet](https://docs.wiznet.io/Product/Chip/Ethernet/W5500/datasheet) — Ethernet MAC, PHY and controller specifications.
- [WIZnet W5500 supplier downloads](https://shop.wiznet.eu/chips/w5500.html) — WIZnet RoHS declaration and REACH statement for IC products under Downloads.
- [HanRun HR873168AE Ethernet jack](https://www.hanrun.com/rj45_100/189.html) — documentation for the fitted RJ45 connector and magnetics.
- [Skyworks Si3402-B PoE powered-device datasheet](https://www.skyworksinc.com/-/media/Skyworks/SL/documents/public/data-sheets/Si3402-B.pdf) — PoE input interface and power-converter specifications.
- [Coilcraft FA2732-AL PoE transformer datasheet](https://www.coilcraft.com/getmedia/0653199f-e264-42e7-ad1b-d05e6ae56939/fa2671.pdf) — specifications for the transformer in the isolated PoE supply.

Record the finished board's safety and EMC evidence for the Ethernet and PoE configurations in the product technical file.


## Product certification

### Product declarations of conformity

- [IPEM S3-AI declaration of conformity (signed, 2026)](https://docs.ditronix.net/declarations-of-conformity/IPEM%20S3-AI%20DoC%202026%20-%20Signed.pdf)

See the [Compliance index](https://docs.ditronix.net/compliance/) for supporting supplier documents.

### Safety

Before placing a board or finished product on the market, check the safety requirements for the country or market where it will be sold. If safety assessment or approval is required, include the applicable test reports, declaration of conformity and any required approvals in the product certification records for that board or finished product.

When a board is incorporated into a system, assess the complete system in the configuration supplied for its intended market. Where safety certification or approval is required, document it for that system configuration and the country or market of use.

RF reports for intentional radiators cover the named module and the tests stated in each report. Use those reports as supporting evidence alongside the applicable product-level safety assessment. Electrical and other product safety requirements must be assessed for the product as supplied. See the [UK radio equipment guidance](https://www.gov.uk/government/publications/radio-equipment-regulations-2017/radio-equipment-regulations-2017-great-britain) and the [EU Radio Equipment Directive, Article 3](https://eur-lex.europa.eu/eli/dir/2014/53/oj).

## Repository notes

**Certification Documentation - External**

These Certification Documents pertain to the related Manufacturer MCU, covering both Wireless and Bluetooth RF Testing.

[Documents](https://www.espressif.com/en/support/documents/certificates?keys=&field_certificate_product_tid%5B%5D=2235&field_certificate_product_tid%5B%5D=2233)

---

DitroniX · STEM technology for the community · IPEM S3-AI
