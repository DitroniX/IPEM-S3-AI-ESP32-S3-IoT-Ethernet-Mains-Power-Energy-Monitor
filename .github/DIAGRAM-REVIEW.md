# Review workflow for subsequent board diagrams

Use the S3 diagram as the visual style reference. Device selection and connections must come from the latest schematic for the board being drawn, rather than from the S3 diagram.

## Two-way device coverage

Prepare a coverage record for each schematic revision and board variant:

| Schematic device/reference | Sheet | Function | Diagram block or detail | Verified |
| --- | --- | --- | --- | --- |

1. **Schematic to diagram:** account for every device, including controllers, sensors, memory, clocks, radios, interface devices, drivers, power regulators, and supporting control or feedback devices. Grouped support devices must be named in the coverage record and identified in the relevant diagram block or associated detail.
2. **Diagram to schematic:** verify every device and labelled connection in the diagram against the schematic. Confirm the exact device, interface, pin assignment, supply rail, power direction, and optional or fitted status. Do not assume that a device or power feature carries over from another board.
3. Resolve every unaccounted schematic device and every unverified diagram item before publication. Keep the component-reference coverage record separate from the uncluttered, firmware-facing visual overview.

## Variant and power checks

- Review EPEM E32/E36 and PiHat/PiHat Lite separately, even when they share one project reference page.
- PoE is specific to the S3 in the current board range. Do not copy its PoE path into the other board diagrams.
- Check support circuitry as well as application-facing devices, and distinguish external expansion options from fitted components.
- Use the schematic as the hardware authority. Firmware and existing Wiki material add configuration and descriptive context; discrepancies require review.

## Export and publication checks

- Derive PNG, SVG, and PDF from the same reviewed diagram source.
- Identify the board/schematic revision, and use versioned assets when a diagram changes.
- Check text fitting, wire crossings, bus junctions, direction arrows, and the power paths visually.
- Verify the printable PDF is a single landscape page with suitable margins and no clipped labels.
- Verify the full-size image opens in a new tab, the PDF opens directly, and the diagram page is linked from Board devices and functions and Schematic Diagrams.
