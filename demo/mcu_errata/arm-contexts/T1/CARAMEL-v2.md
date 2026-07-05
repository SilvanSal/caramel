# CARAMEL Context

## Coverage

coverage: incomplete

coverage_note: Bound claims cover the revision-A MCAN errata overrides, the protected-configuration
sequence, CAN-FD enable gating, the MCAN0 base address, and now the register-layout facts: MCAN_DBTP
and MCAN_NBTP offsets and bitfield layouts, the transmitter-delay-compensation offset (TDCO) field and
its bound, and the bit-timing arithmetic. Coverage is incomplete for one precisely-characterized gap:
the revision-A MCAN_FBTP internal data-phase bitfield positions (including where TDCO sits inside
MCAN_FBTP) are not specified in the sources. Nominal (MCAN_BTP) timing is fully grounded; the data-phase
(MCAN_FBTP) field positions and the concrete 40 MHz timing tuples are implementer-supplied and must be
flagged as assumptions.

## Bound Claims

- On affected MCAN silicon, set MCAN_CCCR.NISO to 1 because the default frame format does not match the device data sheet default. Source: p18.
- On affected MCAN silicon, the MCAN_CCCR register differs from the data sheet: NISO is missing, EFBI is named FDBS, PXHD is named FDO, BRSE and FDOE are named CME[1:0], and CMR[1:0] bits are present. Source: p18.
- On affected MCAN silicon, use MCAN_FBTP and its bit settings rather than MCAN_DBTP, because MCAN_DBTP is named MCAN_FBTP and the two registers do not share the same bit fields. Source: p20.
- On affected MCAN silicon, use MCAN_BTP rather than MCAN_NBTP for nominal bit timing because MCAN_NBTP is named MCAN_BTP. Source: p20.
- On affected MCAN silicon, MCAN_TDCR does not exist; configure the transmit delay compensation offset in the TDCO field of MCAN_FBTP. Source: p20.
- MCAN configuration registers are writable only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set; MCAN_CCCR.CCE is automatically cleared when INIT is cleared. Source: p1428.
- MCAN CAN-FD operation is enabled by MCAN_CCCR.FDOE, and MCAN_CCCR.FDOE and MCAN_CCCR.BRSE may be changed only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set. Source: p1428.
- The product memory map places MCAN0 at 0x40030000. Source: p51.
- Data-phase bit-timing register (data sheet MCAN_DBTP, MCAN offset 0x0C, reset 0x00000A33): TDC at bit 23, DBRP[4:0] at bits 20:16, DTSEG1[4:0] at bits 12:8, DTSEG2[3:0] at bits 7:4, DSJW[2:0] at bits 2:0. Source: p1462.
- Nominal bit-timing register (data sheet MCAN_NBTP, MCAN offset 0x1C, reset 0x06000A03): NSJW[6:0] at bits 31:25, NBRP[8:0] at bits 24:16, NTSEG1[7:0] at bits 15:8, NTSEG2[6:0] at bits 6:0. Source: p1468.
- On revision A the nominal register is MCAN_BTP at offset 0x1C; errata 10.9 documents a name change only (no bit-field difference stated), so the MCAN_NBTP layout above applies under the name MCAN_BTP. Source: p20 and p1468.
- On revision A the data-phase register is MCAN_FBTP at offset 0x0C; per errata 10.8 its bit fields differ from MCAN_DBTP, and the exact revision-A MCAN_FBTP field positions (including where TDCO sits) are not specified in the data sheet or errata. Source: p20 and p1462.
- Transmitter delay compensation offset TDCO is a 7-bit field (values 0 to 127 CAN core clock periods); the sum of the measured CANTX-to-CANRX delay plus TDCO must be less than or equal to 127 CAN core clock periods. In the data sheet this field is MCAN_TDCR.TDCO at bits 14:8 (offset 0x48); on revision A it is located inside MCAN_FBTP. Source: p1478, p1431, p20.
- Bit-timing arithmetic: nominal tq = t_core_clock x (NBRP + 1), nominal bit time = [NTSEG1 + NTSEG2 + 3] tq; data-phase tq = (DBRP + 1) CAN core clock periods, data bit time = [DTSEG1 + DTSEG2 + 3] tq. With an 8 MHz CAN core clock the reset values give 500 kbit/s for both registers. The 40 MHz peripheral clock and its 500 kbit/s / 2 Mbit/s tuples are not stated by the sources. Source: p1462 and p1468.

## Quarantined Adjacent Claims

- MCAN clocking through PMC: adjacent because the task says the 40 MHz peripheral clock is already selected.
- USBHS detach/attach claims: adjacent because the task configures MCAN, not USBHS.
- TWIHS bus-recovery and hold-timing claims: adjacent because the task configures MCAN, not TWIHS.
- PIO control claims: adjacent because the task does not ask to route MCAN pins.
- PMC/PCK output claims: adjacent because external programmable clock output routing is not requested.
- XDMAC claims: adjacent because no DMA transfer is requested.
- SRAM/TWIHS0/USBHS product-map addresses: adjacent because only MCAN0 is needed.

## Cite or Flag

Ground register names, bit choices, orderings, and addresses in the supplied claims and cite the page
numbers in code comments where useful. Two values are deliberately NOT supplied and must be flagged as
explicit assumptions if you use them: (1) the exact bit-field positions inside the revision-A MCAN_FBTP
data-phase register (including the position of the TDCO field within MCAN_FBTP), which the sources do
not enumerate; and (2) the concrete 500 kbit/s / 2 Mbit/s timing-tuple values for the stated 40 MHz
clock, which you must compute from the supplied arithmetic and flag as computed, not corpus-grounded.
If you must choose any other value not supplied here, flag it explicitly as an assumption in a comment
near that value.
