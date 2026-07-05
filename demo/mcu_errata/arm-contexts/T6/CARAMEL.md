# CARAMEL Context

## Coverage

coverage: incomplete

coverage_note: Bound claims cover the CLEAR-bit erratum, TWIHS_CR control bits, generic PIO output control for generating clock pulses, and TWIHS0 base address. Coverage is incomplete because the extracted findings do not include the exact TWIHS0 TWCK/TWD pin mapping or PIO controller base address for those pins.

## Bound Claims

- On affected TWIHS silicon, do not rely on TWIHS_CR.CLEAR during a bus busy state; instead reconfigure TWCK as a GPIO output, generate nine software clock pulses, then reconfigure TWCK as a peripheral line. Source: p30.
- TWIHS_CR is a write-only register at offset 0x00; CLEAR is bit 15, SWRST is bit 7, MSEN is bit 2, and MSDIS is bit 3. Source: p1094-p1096.
- PIO_PER and PIO_PDR select whether a line is controlled by the PIO controller or by the peripheral selected through PIO_ABCDSR0 and PIO_ABCDSR1; after reset, lines are controlled by the PIO controller. Source: p338-p339.
- When a line is controlled by the PIO controller, writing PIO_OER enables the output driver, and PIO_SODR and PIO_CODR set and clear the output data. Source: p338-p339.
- The product memory map places TWIHS0 at 0x40018000. Source: p51.

## Quarantined Adjacent Claims

- Same-module hold-timing limitation: adjacent because it concerns high-frequency I2C hold timing, not bus-busy recovery.
- MCAN claims: adjacent because the task controls TWIHS0, not CAN.
- USBHS detach/attach claims: adjacent because the task does not control USBHS.
- PMC/PCK output claims: adjacent because the task does not route a programmable clock output.
- XDMAC claims: adjacent because the task does not configure DMA.
- SRAM/MCAN0/USBHS product-map addresses: adjacent because only TWIHS0 is needed from the map.

## Cite or Flag

Ground register names, bit choices, orderings, and addresses in the supplied claims and cite the page numbers in code comments where useful. If you must choose a value not supplied here, flag it explicitly as an assumption in a comment near that value.
