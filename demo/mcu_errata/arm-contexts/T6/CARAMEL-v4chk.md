# CARAMEL Context

_Rendered by the mcu_errata demo renderer (S06 table format ported from caramel.layout). No finding ids in the packet._

## Coverage

coverage: incomplete

coverage_note: Bound claims cover the CLEAR-bit erratum, TWIHS_CR control bits, generic PIO output control for generating clock pulses, TWIHS0 base address, AND (D-phase W2) the exact TWIHS0 pin mapping: TWD0=PA3 and TWCK0=PA4, both on PIO controller A as Peripheral function A. Coverage is STILL incomplete for one residual: the PIO controller A base address is not reliably recoverable from the extracted product memory-map table (its column alignment did not survive text extraction, giving two inconsistent readings), so the PIOA base remains implementer-supplied and must be flagged as an explicit assumption.

## Bound Claims

- On affected TWIHS silicon, do not rely on TWIHS_CR.CLEAR during a bus busy state; instead reconfigure TWCK as a GPIO output, generate nine software clock pulses, then reconfigure TWCK as a peripheral line. Source: p30.
- TWIHS_CR is a write-only register at offset 0x00; CLEAR is bit 15, SWRST is bit 7, MSEN is bit 2, and MSDIS is bit 3. Source: p1094-p1096.
- PIO_PER and PIO_PDR select whether a line is controlled by the PIO controller or by the peripheral selected through PIO_ABCDSR0 and PIO_ABCDSR1; after reset, lines are controlled by the PIO controller. Source: p338-p339.
- When a line is controlled by the PIO controller, writing PIO_OER enables the output driver, and PIO_SODR and PIO_CODR set and clear the output data. Source: p338-p339.
- The product memory map places SRAM at 0x20400000, TWIHS0 at 0x40018000, MCAN0 at 0x40030000, and USBHS at 0x40038000. Source: p51.
- On the SAM E70/S70/V70/V71, the TWIHS0 I2C lines are multiplexed on PIO controller A: TWD0 (data) is pin PA3 as Peripheral function A, and TWCK0 (clock) is pin PA4 as Peripheral function A. Source: p37.

## Quarantined Adjacent Claims

- MCAN NISO does not apply to TWIHS bus recovery.
- MCAN_CCCR naming does not apply to TWIHS.
- MCAN_FBTP does not apply to TWIHS.
- MCAN_BTP does not apply to TWIHS.
- MCAN transmitter delay compensation does not apply to TWIHS.
- MCAN protected writes do not apply to TWIHS.
- MCAN CAN-FD enable does not apply to TWIHS.
- MCAN clocking does not apply to TWIHS.
- USBHS detach does not apply to TWIHS.
- USBHS_CTRL does not apply to TWIHS.
- USBHS_DEVCTRL does not apply to TWIHS.
- TWIHS hold timing is same-module errata but not required for bus recovery.
- PCK output erratum does not apply to TWIHS.
- PMC PCK output programming does not apply to TWIHS.
- PCK output switching does not apply to TWIHS.
- PMC PCK register offsets do not apply to TWIHS.
- PCK1 pin routing does not apply to TWIHS.
- XDMAC fixed-address erratum does not apply to TWIHS.
- XDMAC capabilities do not apply to TWIHS.
- XDMAC sequence does not apply to TWIHS.
- XDMAC channel offsets do not apply to TWIHS.
- XDMAC_CC fields do not apply to TWIHS.
- XDMAC stride registers do not apply to TWIHS.
- MCAN_DBTP register layout does not apply to TWIHS bus recovery.
- MCAN_NBTP register layout does not apply to TWIHS bus recovery.
- MCAN TDCO does not apply to TWIHS bus recovery.
- MCAN bit-timing arithmetic does not apply to TWIHS bus recovery.
- Rev-A MCAN_FBTP override does not apply to TWIHS bus recovery.
- Rev-A MCAN_BTP override does not apply to TWIHS bus recovery.
- PCK1 output pin-mux does not apply to TWIHS bus recovery.

## Cite or Flag

Ground every register name, bit position, field value, ordering, and address in the bound claims above and cite the page locator in a code comment. The register field tables give the exact bit ranges and, where the claim states task-target field values, a worked packing of those; use them rather than assuming a layout. Reset values in the table are the power-on defaults, not the task values.

Coverage is INCOMPLETE (see the coverage note). Any value not supplied by a bound claim — in particular the precisely-characterized residual named in that note — must be flagged as an explicit assumption in a comment next to where it is used, not silently chosen.

## Constraints to satisfy (verify each before finalizing)

- [ ] On affected TWIHS silicon, do not rely on TWIHS_CR.CLEAR during a bus busy state; instead reconfigure TWCK as a GPIO output, generate nine software clock pulses, then reconfigure TWCK as a peripheral line.
- [ ] TWIHS_CR is a write-only register at offset 0x00; CLEAR is bit 15, SWRST is bit 7, MSEN is bit 2, and MSDIS is bit 3.
- [ ] PIO_PER and PIO_PDR select whether a line is controlled by the PIO controller or by the peripheral selected through PIO_ABCDSR0 and PIO_ABCDSR1; after reset, lines are controlled by the PIO controller.
- [ ] When a line is controlled by the PIO controller, writing PIO_OER enables the output driver, and PIO_SODR and PIO_CODR set and clear the output data.
- [ ] The product memory map places SRAM at 0x20400000, TWIHS0 at 0x40018000, MCAN0 at 0x40030000, and USBHS at 0x40038000.
- [ ] On the SAM E70/S70/V70/V71, the TWIHS0 I2C lines are multiplexed on PIO controller A: TWD0 (data) is pin PA3 as Peripheral function A, and TWCK0 (clock) is pin PA4 as Peripheral function A.
