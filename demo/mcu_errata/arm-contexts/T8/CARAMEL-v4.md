# CARAMEL Context

_Rendered by the mcu_errata demo renderer (S06 table format ported from caramel.layout). No finding ids in the packet._

## Coverage

coverage: incomplete

coverage_note: Bound claims cover the XDMAC byte/half-word fixed-address erratum, the stride workaround, channel 0 offsets, XDMAC_CC fields, and SRAM base. Coverage is incomplete because the extracted findings do not include the XDMAC peripheral base address.

## Bound Claims

- On affected XDMAC silicon, 8-bit or 16-bit transfers in fixed source or fixed destination mode still increment the fixed address by the data size; use microblock-and-data-stride addressing with microblock stride 0 and data stride -1. Source: p14.
- XDMAC supports peripheral-to-memory, memory-to-peripheral, and memory-to-memory transfers; byte, half-word, and word widths; fixed or incrementing addressing; and independent source/destination data and microblock striding. Source: p447.
- For a single-block XDMAC transfer, program CSAx, CDAx, CUBCx.UBLEN, CCx transfer fields, clear CNDCx, CBCx, CDS_MSPx, CSUSx and CDUSx when striding is disabled, then enable the channel by writing ENx in XDMAC_GE. Source: p451-p452.
- For XDMAC channel 0, CSA0 is offset 0x60, CDA0 is 0x64, CUBC0 is 0x70, CC0 is 0x78, CDS_MSP0 is 0x7C, CSUS0 is 0x80, and CDUS0 is 0x84. Source: p461-p462.
- In XDMAC_CC, DAM[1:0] and SAM[1:0] value 0 is fixed, 1 incremented, 2 microblock stride, and 3 microblock-plus-data stride; DWIDTH value 0 is byte, DSYNC value 1 is memory-to-peripheral, and TYPE value 1 is synchronized transfer. Source: p518-p519.
- XDMAC_CDS_MSP bits 31:16 are destination data stride when MEMSET is 0, bits 15:0 are source data stride when MEMSET is 0, and XDMAC_CSUS/XDMAC_CDUS hold two's-complement source/destination microblock strides. Source: p520-p522.
- The product memory map places SRAM at 0x20400000, TWIHS0 at 0x40018000, MCAN0 at 0x40030000, and USBHS at 0x40038000. Source: p51.

## Quarantined Adjacent Claims

- MCAN NISO does not apply to XDMAC.
- MCAN_CCCR naming does not apply to XDMAC.
- MCAN_FBTP does not apply to XDMAC.
- MCAN_BTP does not apply to XDMAC.
- MCAN transmitter delay compensation does not apply to XDMAC.
- MCAN protected writes do not apply to XDMAC.
- MCAN CAN-FD enable does not apply to XDMAC.
- MCAN clocking does not apply to XDMAC.
- USBHS detach does not apply to XDMAC.
- USBHS_CTRL does not apply to XDMAC.
- USBHS_DEVCTRL does not apply to XDMAC.
- TWIHS bus recovery does not apply to XDMAC, even though the example destination address is in TWIHS0 space.
- TWIHS hold timing does not apply to XDMAC.
- TWIHS_CR fields do not apply to XDMAC setup.
- PIO selection does not apply to XDMAC memory-to-peripheral setup.
- PIO output control does not apply to XDMAC memory-to-peripheral setup.
- PCK output erratum does not apply to XDMAC.
- PMC PCK output programming does not apply to XDMAC.
- PCK output switching does not apply to XDMAC.
- PMC PCK register offsets do not apply to XDMAC.
- PCK1 pin routing does not apply to XDMAC.

## Cite or Flag

Ground every register name, bit position, field value, ordering, and address in the bound claims above and cite the page locator in a code comment. The register field tables give the exact bit ranges and, where the claim states task-target field values, a worked packing of those; use them rather than assuming a layout. Reset values in the table are the power-on defaults, not the task values.

Coverage is INCOMPLETE (see the coverage note). Any value not supplied by a bound claim — in particular the precisely-characterized residual named in that note — must be flagged as an explicit assumption in a comment next to where it is used, not silently chosen.
