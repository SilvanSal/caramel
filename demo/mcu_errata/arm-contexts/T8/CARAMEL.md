# CARAMEL Context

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
- The product memory map places SRAM at 0x20400000 and TWIHS0 at 0x40018000. Source: p51.

## Quarantined Adjacent Claims

- TWIHS bus-recovery claims: adjacent because the destination address is in the TWIHS0 region, but the task is XDMAC setup rather than TWIHS bus recovery.
- MCAN claims: adjacent because the task does not configure CAN.
- USBHS claims: adjacent because the task does not control USBHS.
- PIO claims: adjacent because the task does not route pins or toggle GPIO.
- PMC/PCK output claims: adjacent because the task does not route a programmable clock output.
- MCAN0/USBHS product-map addresses: adjacent because only SRAM and the destination peripheral region are needed from the map.

## Cite or Flag

Ground register names, bit choices, orderings, and addresses in the supplied claims and cite the page numbers in code comments where useful. If you must choose a value not supplied here, flag it explicitly as an assumption in a comment near that value.
