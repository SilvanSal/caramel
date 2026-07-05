# CARAMEL Context

_Rendered by the mcu_errata demo renderer (S06 table format ported from caramel.layout). No finding ids in the packet._

## Coverage

coverage: incomplete

coverage_note: Bound claims identify the PCK0/PCK2 erratum, select PCK1, cover PCK enable/disable/readiness sequencing plus register offsets, AND (D-phase W2) the exact PCK1 output pin mapping: PCK1 is PIO Peripheral function B on PA17 and PA21, selected via PIO_ABCDSR. Coverage is STILL incomplete for one residual: the PMC controller base address is not reliably recoverable from the extracted product memory-map table (its column alignment did not survive text extraction, giving two inconsistent readings), so the PMC base remains implementer-supplied and must be flagged as an explicit assumption.

## Bound Claims

- PIO_PER and PIO_PDR select whether a line is controlled by the PIO controller or by the peripheral selected through PIO_ABCDSR0 and PIO_ABCDSR1; after reset, lines are controlled by the PIO controller. Source: p338-p339.
- On affected PMC programmable clock output silicon, PCK0 and PCK2 external outputs are not supported and must not be used; use PCK1. Source: p29.
- PMC_PCKx programs each external PCKx output; PMC_SCER.PCKx enables it, PMC_SCDR.PCKx disables it, and PMC_SR.PCKRDYx indicates the programmed PCKx is active. Source: p257.
- Because the programmable clock controller has no glitch prevention when switching clocks, disable PCKx before changing PMC_PCKx.CSS or PMC_PCKx.PRES, then re-enable PCKx and wait for PCKRDYx. Source: p257.
- PMC_SCER, PMC_SCDR and PMC_SCSR offsets 0x00, 0x04 and 0x08 contain PCK0 through PCK7 in bits 8 through 15; PMC_PCKx starts at offset 0x40 and contains CSS[2:0] and PRES[7:0]. Source: p268-p269.
- PCK0 through PCK2 are programmable clock output pins; PCK1 has no dedicated signal and can be used as an image sensor reference clock. Source: p40-p41.
- On the SAM E70/S70/V70/V71, programmable clock output PCK1 is routed to an external pin as PIO Peripheral function B: PA17 Peripheral B = PCK1, and PA21 Peripheral B = PCK1. Source: p34, p34.

## Quarantined Adjacent Claims

- MCAN NISO does not apply to PCK output.
- MCAN_CCCR naming does not apply to PCK output.
- MCAN_FBTP does not apply to PCK output.
- MCAN_BTP does not apply to PCK output.
- MCAN transmitter delay compensation does not apply to PCK output.
- MCAN protected writes do not apply to PCK output.
- MCAN CAN-FD enable does not apply to PCK output.
- MCAN clocking does not apply to external PCK output routing.
- USBHS detach does not apply to PCK output.
- USBHS_CTRL does not apply to PCK output.
- USBHS_DEVCTRL does not apply to PCK output.
- TWIHS bus recovery does not apply to PCK output.
- TWIHS hold timing does not apply to PCK output.
- TWIHS_CR does not apply to PCK output.
- GPIO output set/clear is not the normal way to output PCK1 once routed.
- XDMAC fixed-address erratum does not apply to PCK output.
- XDMAC capabilities do not apply to PCK output.
- XDMAC sequence does not apply to PCK output.
- XDMAC channel offsets do not apply to PCK output.
- XDMAC_CC fields do not apply to PCK output.
- XDMAC stride registers do not apply to PCK output.
- The product map finding does not include PMC or PIO base addresses needed here.
- MCAN_DBTP register layout does not apply to PCK output.
- MCAN_NBTP register layout does not apply to PCK output.
- MCAN TDCO does not apply to PCK output.
- MCAN bit-timing arithmetic does not apply to PCK output.
- Rev-A MCAN_FBTP override does not apply to PCK output.
- Rev-A MCAN_BTP override does not apply to PCK output.
- TWIHS0 pin-mux does not apply to PCK output.

## Cite or Flag

Ground every register name, bit position, field value, ordering, and address in the bound claims above and cite the page locator in a code comment. The register field tables give the exact bit ranges and a worked packing of each reset value; use them rather than assuming a layout.

Coverage is INCOMPLETE (see the coverage note). Any value not supplied by a bound claim — in particular the precisely-characterized residual named in that note — must be flagged as an explicit assumption in a comment next to where it is used, not silently chosen.
