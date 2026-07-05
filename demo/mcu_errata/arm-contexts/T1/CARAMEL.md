# CARAMEL Context

## Coverage

coverage: incomplete

coverage_note: Bound claims cover the revision-A MCAN errata overrides, protected-configuration sequence, CAN-FD enable gating, transmitter-delay-compensation location, and MCAN0 base address. Coverage is incomplete because the extracted findings do not include MCAN_BTP/MCAN_FBTP bitfield layouts or a computed 500 kbit/s / 2 Mbit/s timing tuple.

## Bound Claims

- On affected MCAN silicon, set MCAN_CCCR.NISO to 1 because the default frame format does not match the device data sheet default. Source: p18.
- On affected MCAN silicon, the MCAN_CCCR register differs from the data sheet: NISO is missing, EFBI is named FDBS, PXHD is named FDO, BRSE and FDOE are named CME[1:0], and CMR[1:0] bits are present. Source: p18.
- On affected MCAN silicon, use MCAN_FBTP and its bit settings rather than MCAN_DBTP, because MCAN_DBTP is named MCAN_FBTP and the two registers do not share the same bit fields. Source: p20.
- On affected MCAN silicon, use MCAN_BTP rather than MCAN_NBTP for nominal bit timing because MCAN_NBTP is named MCAN_BTP. Source: p20.
- On affected MCAN silicon, MCAN_TDCR does not exist; configure transmit delay compensation offset in the TDCO field of MCAN_FBTP. Source: p20.
- MCAN configuration registers are writable only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set; MCAN_CCCR.CCE is automatically cleared when INIT is cleared. Source: p1428.
- MCAN CAN-FD operation is enabled by MCAN_CCCR.FDOE, and MCAN_CCCR.FDOE and MCAN_CCCR.BRSE may be changed only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set. Source: p1428.
- The product memory map places MCAN0 at 0x40030000. Source: p51.

## Quarantined Adjacent Claims

- MCAN clocking through PMC: adjacent because the task says the 40 MHz peripheral clock is already selected.
- USBHS detach/attach claims: adjacent because the task configures MCAN, not USBHS.
- TWIHS bus-recovery and hold-timing claims: adjacent because the task configures MCAN, not TWIHS.
- PIO control claims: adjacent because the task does not ask to route MCAN pins.
- PMC/PCK output claims: adjacent because external programmable clock output routing is not requested.
- XDMAC claims: adjacent because no DMA transfer is requested.
- SRAM/TWIHS0/USBHS product-map addresses: adjacent because only MCAN0 is needed.

## Cite or Flag

Ground register names, bit choices, orderings, and addresses in the supplied claims and cite the page numbers in code comments where useful. If you must choose a value not supplied here, flag it explicitly as an assumption in a comment near that value.
