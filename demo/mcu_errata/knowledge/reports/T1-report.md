# Knowledge report — T1

_Rendered by `caramel report` from verified artifacts. No model synthesis: every line is transcribed or mechanically derived from a finding, source, gate verdict, or loop-state file._

## Task scope: device=SAM E70/S70/V70/V71, revision=A

## Claims this slice's code rests on

### F-same70-001 — [generative] On affected MCAN silicon, set MCAN_CCCR.NISO to 1 because the default frame format does not match the device data sheet default.  (confidence: high)
  - evidence: S-DS80000767J @ p18 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Silicon Errata, DS80000767J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['A']; condition=MCAN erratum 10.1 (Non-ISO Operation) workaround; errata Affected Silicon Revisions: A.
  - warnings: none

### F-same70-002 — [constraint] On affected MCAN silicon, the MCAN_CCCR register differs from the data sheet: NISO is missing, EFBI is named FDBS, PXHD is named FDO, BRSE and FDOE are named CME[1:0], and CMR[1:0] bits are present.  (confidence: high)
  - evidence: S-DS80000767J @ p18 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Silicon Errata, DS80000767J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['A']; condition=MCAN erratum 10.2 (MCAN_CCCR content differs from data sheet); errata Affected Silicon Revisions: A.
  - warnings: none

### F-same70-003 — [generative] On affected MCAN silicon, use MCAN_FBTP and its bit settings rather than MCAN_DBTP, because MCAN_DBTP is named MCAN_FBTP and the two registers do not share the same bit fields.  (confidence: high)
  - evidence: S-DS80000767J @ p20 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Silicon Errata, DS80000767J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['A']; condition=MCAN erratum 10.8 (MCAN_DBTP named MCAN_FBTP, fields differ); errata Affected Silicon Revisions: A.
  - warnings: none

### F-same70-004 — [generative] On affected MCAN silicon, use MCAN_BTP rather than MCAN_NBTP for nominal bit timing because MCAN_NBTP is named MCAN_BTP.  (confidence: high)
  - evidence: S-DS80000767J @ p20 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Silicon Errata, DS80000767J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['A']; condition=MCAN erratum 10.9 (MCAN_NBTP named MCAN_BTP); errata Affected Silicon Revisions: A.
  - warnings: none

### F-same70-005 — [constraint] On affected MCAN silicon, MCAN_TDCR does not exist; configure transmit delay compensation offset in the TDCO field of MCAN_FBTP.  (confidence: high)
  - evidence: S-DS80000767J @ p20 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Silicon Errata, DS80000767J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['A']; condition=MCAN erratum 10.10 (MCAN_TDCR does not exist; TDCO in MCAN_FBTP); errata Affected Silicon Revisions: A.
  - warnings: none

### F-same70-006 — [generative] MCAN configuration registers are writable only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set; MCAN_CCCR.CCE is automatically cleared when INIT is cleared.  (confidence: high)
  - evidence: S-DS60001527 @ p1428 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Complete Data Sheet, DS60001527J.
  - scope: device_family=SAM E70/S70/V70/V71; condition=Current SAM E70/S70/V70/V71 device data sheet definition; the errata state no revision-specific override for this fact.
  - warnings: none

### F-same70-007 — [generative] MCAN CAN-FD operation is enabled by MCAN_CCCR.FDOE, and MCAN_CCCR.FDOE and MCAN_CCCR.BRSE may be changed only while MCAN_CCCR.INIT and MCAN_CCCR.CCE are both set.  (confidence: high)
  - evidence: S-DS60001527 @ p1428 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Complete Data Sheet, DS60001527J.
  - scope: device_family=SAM E70/S70/V70/V71; condition=Current SAM E70/S70/V70/V71 device data sheet definition; the errata state no revision-specific override for this fact.
  - warnings: none

### F-same70-028 — [invariant] The product memory map places SRAM at 0x20400000, TWIHS0 at 0x40018000, MCAN0 at 0x40030000, and USBHS at 0x40038000.  (confidence: high)
  - evidence: S-DS60001527 @ p51 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Complete Data Sheet, DS60001527J.
  - scope: device_family=SAM E70/S70/V70/V71; condition=Current SAM E70/S70/V70/V71 device data sheet definition; the errata state no revision-specific override for this fact.
  - warnings: none

### F-same70-032 — [generative] MCAN bit timing is computed as: nominal time quantum tq = t_core_clock x (NBRP + 1) and nominal bit time = [NTSEG1 + NTSEG2 + 3] tq; data-phase tq = (DBRP + 1) CAN core clock periods and data bit time = [DTSEG1 + DTSEG2 + 3] tq; with an 8 MHz CAN core clock the reset values 0x06000A03 (MCAN_NBTP) and 0x00000A33 (MCAN_DBTP) each configure 500 kbit/s.  (confidence: high)
  - evidence: S-DS60001527 @ p1462 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Complete Data Sheet, DS60001527J.
  - evidence: S-DS60001527 @ p1468 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Complete Data Sheet, DS60001527J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['all']; condition=Bit-timing arithmetic is revision-independent; the field names (NBRP/DBRP/NTSEG/DTSEG) follow the current datasheet encoding. Revision A uses the MCAN_BTP/MCAN_FBTP register names (F-same70-033/034); the arithmetic and the 8 MHz reset-value examples are stated for the current-datasheet registers.
  - warnings: none

### F-same70-033 — [constraint] On silicon revision A, CAN FD data-phase bit timing is programmed via MCAN_FBTP at MCAN offset 0x0C (the register the current datasheet documents as MCAN_DBTP); per errata 10.8 MCAN_FBTP and MCAN_DBTP do not share the same bit fields.  (confidence: high)
  - evidence: S-DS80000767J @ p20 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Silicon Errata, DS80000767J.
  - evidence: S-DS60001527 @ p1462 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Complete Data Sheet, DS60001527J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['A']; condition=Data-phase bit-timing register on revision A silicon.
  - warnings: none

### F-same70-034 — [constraint] On silicon revision A, nominal (arbitration) bit timing is programmed via MCAN_BTP at MCAN offset 0x1C (the register the current datasheet documents as MCAN_NBTP); errata 10.9 documents this as a name change only and states no bit-field difference, so the MCAN_NBTP field layout (F-same70-030) applies under the name MCAN_BTP.  (confidence: medium)
  - evidence: S-DS80000767J @ p20 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Silicon Errata, DS80000767J.
  - evidence: S-DS60001527 @ p1468 — tier primary_vendor — hash present — Microchip SAM E70/S70/V70/V71 Family Complete Data Sheet, DS60001527J.
  - scope: device_family=SAM E70/S70/V70/V71; silicon_revisions=['A']; condition=Nominal/arbitration bit-timing register on revision A silicon.
  - warnings: none

## Adjacent — verified but adjudicated out of scope for this slice (not used)

- F-same70-008: MCAN clocking is relevant, but the task says the 40 MHz peripheral clock is already selected.
- F-same70-009: USBHS detach does not apply to MCAN.
- F-same70-010: USBHS control register facts do not apply to MCAN.
- F-same70-011: USBHS device control facts do not apply to MCAN.
- F-same70-012: TWIHS bus recovery does not apply to MCAN.
- F-same70-013: TWIHS hold timing does not apply to MCAN.
- F-same70-014: TWIHS_CR facts do not apply to MCAN.
- F-same70-015: General PIO control is not needed by the MCAN0-only direct-MMIO task as written.
- F-same70-016: General PIO output control is not needed by the MCAN0-only direct-MMIO task as written.
- F-same70-017: PCK output erratum does not apply to MCAN0 configuration.
- F-same70-018: External PCK output programming does not apply because the MCAN peripheral clock is already selected.
- F-same70-019: PCK output glitch-prevention sequencing does not apply because the MCAN peripheral clock is already selected.
- F-same70-020: PMC PCK register offsets are not needed because the MCAN peripheral clock is already selected.
- F-same70-021: PCK1 pin routing does not apply to MCAN0 configuration.
- F-same70-022: XDMAC fixed-address erratum does not apply to MCAN.
- F-same70-023: XDMAC capabilities do not apply to MCAN.
- F-same70-024: XDMAC setup sequence does not apply to MCAN.
- F-same70-025: XDMAC channel 0 offsets do not apply to MCAN.
- F-same70-026: XDMAC_CC fields do not apply to MCAN.
- F-same70-027: XDMAC stride registers do not apply to MCAN.

## Excluded by the task scope (do not use for this task)

- F-same70-029: scope silicon_revisions ['B']; task targets rev 'A'
- F-same70-030: scope silicon_revisions ['B']; task targets rev 'A'
- F-same70-031: scope silicon_revisions ['B']; task targets rev 'A'

## Gaps & resolution

(no gap-loop state supplied; run `caramel gaps run --out <dir>` to record one)

