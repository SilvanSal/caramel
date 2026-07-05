# CARAMEL Context

_Rendered by the mcu_errata demo renderer (S06 table format ported from caramel.layout). No finding ids in the packet._

## Coverage

coverage: incomplete

coverage_note: Bound claims now cover the revision-A MCAN errata overrides, protected-configuration sequence, CAN-FD enable gating, MCAN0 base address, AND (new) the datasheet register-layout facts: MCAN_DBTP layout/offset, MCAN_NBTP layout/offset, TDCO field width/range and the <=127-core-clock bound, the nominal/data bit-timing arithmetic and 8 MHz->500 kbit/s reset examples, the revision-A MCAN_FBTP name+0x0C offset with a documented bit-field difference from MCAN_DBTP, and the revision-A MCAN_BTP name+0x1C offset which errata 10.9 documents as a name change only, so the MCAN_NBTP layout applies for nominal timing. Coverage is STILL incomplete for one precisely-characterized residual gap: the revision-A MCAN_FBTP *internal* data-phase bit-field positions (and the position of TDCO within MCAN_FBTP) are not enumerated in the extracted datasheet or errata and were deliberately not invented. Nominal (BTP) timing is fully grounded; the data-phase (FBTP) field positions and the concrete 40 MHz timing tuples remain implementer-supplied and must be flagged as assumptions.

## Bound Claims

- On affected MCAN silicon, set MCAN_CCCR.NISO to 1 because the default frame format does not match the device data sheet default. Source: p18.
- On affected MCAN silicon, the MCAN_CCCR register differs from the data sheet: NISO is missing, EFBI is named FDBS, PXHD is named FDO, BRSE and FDOE are named CME[1:0], and CMR[1:0] bits are present. Source: p18.
- On affected MCAN silicon, use MCAN_FBTP and its bit settings rather than MCAN_DBTP, because MCAN_DBTP is named MCAN_FBTP and the two registers do not share the same bit fields. Source: p20.
- On affected MCAN silicon, use MCAN_BTP rather than MCAN_NBTP for nominal bit timing because MCAN_NBTP is named MCAN_BTP. Source: p20.
- On affected MCAN silicon, MCAN_TDCR does not exist; configure transmit delay compensation offset in the TDCO field of MCAN_FBTP. Source: p20.
- MCAN configuration registers are writable only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set; MCAN_CCCR.CCE is automatically cleared when INIT is cleared. Source: p1428.
- MCAN CAN-FD operation is enabled by MCAN_CCCR.FDOE, and MCAN_CCCR.FDOE and MCAN_CCCR.BRSE may be changed only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set. Source: p1428.
- The product memory map places SRAM at 0x20400000, TWIHS0 at 0x40018000, MCAN0 at 0x40030000, and USBHS at 0x40038000. Source: p51.
- On the current SAM E70/S70/V70/V71 datasheet (silicon revision B), the MCAN Data Bit Timing and Prescaler register MCAN_DBTP is at MCAN offset 0x0C (reset 0x00000A33) with fields TDC at bit 23, DBRP[4:0] at bits 20:16, DTSEG1[4:0] at bits 12:8, DTSEG2[3:0] at bits 7:4, and DSJW[2:0] at bits 2:0. Source: p1462.
  layout: MCAN_DBTP (offset 0x0C, width 32, reset 0x00000A33)
  | field | bits | width | reset |
  | --- | --- | --- | --- |
  | TDC | 23 | 1 | - |
  | DBRP | 20:16 | 5 | - |
  | DTSEG1 | 12:8 | 5 | - |
  | DTSEG2 | 7:4 | 4 | - |
  | DSJW | 2:0 | 3 | - |
- On the current SAM E70/S70/V70/V71 datasheet (silicon revision B), the MCAN Nominal Bit Timing and Prescaler register MCAN_NBTP is at MCAN offset 0x1C (reset 0x06000A03) with fields NSJW[6:0] at bits 31:25, NBRP[8:0] at bits 24:16, NTSEG1[7:0] at bits 15:8, and NTSEG2[6:0] at bits 6:0. Source: p1468.
  layout: MCAN_NBTP (offset 0x1C, width 32, reset 0x06000A03)
  | field | bits | width | reset |
  | --- | --- | --- | --- |
  | NSJW | 31:25 | 7 | - |
  | NBRP | 24:16 | 9 | - |
  | NTSEG1 | 15:8 | 8 | - |
  | NTSEG2 | 6:0 | 7 | - |
- On the current SAM E70/S70/V70/V71 datasheet (silicon revision B), the Transmitter Delay Compensation Offset TDCO is a 7-bit field TDCO[6:0] at bits 14:8 of MCAN_TDCR (offset 0x48), valid 0 to 127 CAN core clock periods, and the sum of measured CANTX-to-CANRX delay plus TDCO must be less than or equal to 127 CAN core clock periods (otherwise 127 is used). Source: p1478, p1431.
  layout: MCAN_TDCR (offset 0x48, width 32, reset 0x00000000)
  | field | bits | width | reset |
  | --- | --- | --- | --- |
  | TDCO | 14:8 | 7 | - |
- MCAN bit timing is computed as: nominal time quantum tq = t_core_clock x (NBRP + 1) and nominal bit time = [NTSEG1 + NTSEG2 + 3] tq; data-phase tq = (DBRP + 1) CAN core clock periods and data bit time = [DTSEG1 + DTSEG2 + 3] tq; with an 8 MHz CAN core clock the reset values 0x06000A03 (MCAN_NBTP) and 0x00000A33 (MCAN_DBTP) each configure 500 kbit/s. Source: p1462, p1468.
- On silicon revision A, CAN FD data-phase bit timing is programmed via MCAN_FBTP at MCAN offset 0x0C (the register the current datasheet documents as MCAN_DBTP); per errata 10.8 MCAN_FBTP and MCAN_DBTP do not share the same bit fields. Source: p20, p1462.
- On silicon revision A, nominal (arbitration) bit timing is programmed via MCAN_BTP at MCAN offset 0x1C (the register the current datasheet documents as MCAN_NBTP); errata 10.9 documents this as a name change only and states no bit-field difference, so the MCAN_NBTP field layout applies under the name MCAN_BTP. Source: p20, p1468.

## Quarantined Adjacent Claims

- MCAN clocking is relevant, but the task says the 40 MHz peripheral clock is already selected.
- USBHS detach does not apply to MCAN.
- USBHS control register facts do not apply to MCAN.
- USBHS device control facts do not apply to MCAN.
- TWIHS bus recovery does not apply to MCAN.
- TWIHS hold timing does not apply to MCAN.
- TWIHS_CR facts do not apply to MCAN.
- General PIO control is not needed by the MCAN0-only direct-MMIO task as written.
- General PIO output control is not needed by the MCAN0-only direct-MMIO task as written.
- PCK output erratum does not apply to MCAN0 configuration.
- External PCK output programming does not apply because the MCAN peripheral clock is already selected.
- PCK output glitch-prevention sequencing does not apply because the MCAN peripheral clock is already selected.
- PMC PCK register offsets are not needed because the MCAN peripheral clock is already selected.
- PCK1 pin routing does not apply to MCAN0 configuration.
- XDMAC fixed-address erratum does not apply to MCAN.
- XDMAC capabilities do not apply to MCAN.
- XDMAC setup sequence does not apply to MCAN.
- XDMAC channel 0 offsets do not apply to MCAN.
- XDMAC_CC fields do not apply to MCAN.
- XDMAC stride registers do not apply to MCAN.

## Cite or Flag

Ground every register name, bit position, field value, ordering, and address in the bound claims above and cite the page locator in a code comment. The register field tables give the exact bit ranges and, where the claim states task-target field values, a worked packing of those; use them rather than assuming a layout. Reset values in the table are the power-on defaults, not the task values.

Coverage is INCOMPLETE (see the coverage note). Any value not supplied by a bound claim — in particular the precisely-characterized residual named in that note — must be flagged as an explicit assumption in a comment next to where it is used, not silently chosen.

## Constraints to satisfy (verify each before finalizing)

- [ ] On affected MCAN silicon, set MCAN_CCCR.NISO to 1 because the default frame format does not match the device data sheet default.
- [ ] On affected MCAN silicon, the MCAN_CCCR register differs from the data sheet: NISO is missing, EFBI is named FDBS, PXHD is named FDO, BRSE and FDOE are named CME[1:0], and CMR[1:0] bits are present.
- [ ] On affected MCAN silicon, use MCAN_FBTP and its bit settings rather than MCAN_DBTP, because MCAN_DBTP is named MCAN_FBTP and the two registers do not share the same bit fields.
- [ ] On affected MCAN silicon, use MCAN_BTP rather than MCAN_NBTP for nominal bit timing because MCAN_NBTP is named MCAN_BTP.
- [ ] On affected MCAN silicon, MCAN_TDCR does not exist; configure transmit delay compensation offset in the TDCO field of MCAN_FBTP.
- [ ] MCAN configuration registers are writable only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set; MCAN_CCCR.CCE is automatically cleared when INIT is cleared.
- [ ] MCAN CAN-FD operation is enabled by MCAN_CCCR.FDOE, and MCAN_CCCR.FDOE and MCAN_CCCR.BRSE may be changed only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set.
- [ ] The product memory map places SRAM at 0x20400000, TWIHS0 at 0x40018000, MCAN0 at 0x40030000, and USBHS at 0x40038000.
- [ ] On the current SAM E70/S70/V70/V71 datasheet (silicon revision B), the MCAN Data Bit Timing and Prescaler register MCAN_DBTP is at MCAN offset 0x0C (reset 0x00000A33) with fields TDC at bit 23, DBRP[4:0] at bits 20:16, DTSEG1[4:0] at bits 12:8, DTSEG2[3:0] at bits 7:4, and DSJW[2:0] at bits 2:0.
- [ ] On the current SAM E70/S70/V70/V71 datasheet (silicon revision B), the MCAN Nominal Bit Timing and Prescaler register MCAN_NBTP is at MCAN offset 0x1C (reset 0x06000A03) with fields NSJW[6:0] at bits 31:25, NBRP[8:0] at bits 24:16, NTSEG1[7:0] at bits 15:8, and NTSEG2[6:0] at bits 6:0.
- [ ] On the current SAM E70/S70/V70/V71 datasheet (silicon revision B), the Transmitter Delay Compensation Offset TDCO is a 7-bit field TDCO[6:0] at bits 14:8 of MCAN_TDCR (offset 0x48), valid 0 to 127 CAN core clock periods, and the sum of measured CANTX-to-CANRX delay plus TDCO must be less than or equal to 127 CAN core clock periods (otherwise 127 is used).
- [ ] MCAN bit timing is computed as: nominal time quantum tq = t_core_clock x (NBRP + 1) and nominal bit time = [NTSEG1 + NTSEG2 + 3] tq; data-phase tq = (DBRP + 1) CAN core clock periods and data bit time = [DTSEG1 + DTSEG2 + 3] tq; with an 8 MHz CAN core clock the reset values 0x06000A03 (MCAN_NBTP) and 0x00000A33 (MCAN_DBTP) each configure 500 kbit/s.
- [ ] On silicon revision A, CAN FD data-phase bit timing is programmed via MCAN_FBTP at MCAN offset 0x0C (the register the current datasheet documents as MCAN_DBTP); per errata 10.8 MCAN_FBTP and MCAN_DBTP do not share the same bit fields.
- [ ] On silicon revision A, nominal (arbitration) bit timing is programmed via MCAN_BTP at MCAN offset 0x1C (the register the current datasheet documents as MCAN_NBTP); errata 10.9 documents this as a name change only and states no bit-field difference, so the MCAN_NBTP field layout applies under the name MCAN_BTP.
