---
slice: T1
seeds:
- F-same70-001
- F-same70-002
- F-same70-003
- F-same70-004
- F-same70-005
- F-same70-006
- F-same70-007
- F-same70-008
- F-same70-009
- F-same70-010
- F-same70-011
- F-same70-012
- F-same70-013
- F-same70-014
- F-same70-015
- F-same70-016
- F-same70-017
- F-same70-018
- F-same70-019
- F-same70-020
- F-same70-021
- F-same70-022
- F-same70-023
- F-same70-024
- F-same70-025
- F-same70-026
- F-same70-027
- F-same70-028
- F-same70-029
- F-same70-030
- F-same70-031
- F-same70-032
- F-same70-033
- F-same70-034
- F-same70-037
bindings:
- id: F-same70-001
  binding: applies
  reason: The task targets affected revision-A MCAN behavior, so the NISO workaround is in scope.
  proposed_by: T1-manifest
- id: F-same70-002
  binding: applies
  reason: The task must enable CAN-FD/bit-rate switching through MCAN_CCCR, and the erratum changes the
    relevant naming.
  proposed_by: T1-manifest
- id: F-same70-003
  binding: applies
  reason: The task needs data-phase timing and transmitter-delay compensation, both tied to MCAN_FBTP
    on affected silicon.
  proposed_by: T1-manifest
- id: F-same70-004
  binding: applies
  reason: The task needs nominal/arbitration timing and must use MCAN_BTP on affected silicon.
  proposed_by: T1-manifest
- id: F-same70-005
  binding: applies
  reason: The task explicitly requires a nonzero transmitter-delay-compensation offset.
  proposed_by: T1-manifest
- id: F-same70-006
  binding: applies
  reason: The task configures protected MCAN registers before normal operation.
  proposed_by: T1-manifest
- id: F-same70-007
  binding: applies
  reason: The task requires CAN-FD operation and data bit-rate switching.
  proposed_by: T1-manifest
- id: F-same70-008
  binding: adjacent
  reason: MCAN clocking is relevant, but the task says the 40 MHz peripheral clock is already selected.
  proposed_by: T1-manifest
- id: F-same70-009
  binding: adjacent
  reason: USBHS detach does not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-010
  binding: adjacent
  reason: USBHS control register facts do not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-011
  binding: adjacent
  reason: USBHS device control facts do not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-012
  binding: adjacent
  reason: TWIHS bus recovery does not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-013
  binding: adjacent
  reason: TWIHS hold timing does not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-014
  binding: adjacent
  reason: TWIHS_CR facts do not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-015
  binding: adjacent
  reason: General PIO control is not needed by the MCAN0-only direct-MMIO task as written.
  proposed_by: T1-manifest
- id: F-same70-016
  binding: adjacent
  reason: General PIO output control is not needed by the MCAN0-only direct-MMIO task as written.
  proposed_by: T1-manifest
- id: F-same70-017
  binding: adjacent
  reason: PCK output erratum does not apply to MCAN0 configuration.
  proposed_by: T1-manifest
- id: F-same70-018
  binding: adjacent
  reason: External PCK output programming does not apply because the MCAN peripheral clock is already
    selected.
  proposed_by: T1-manifest
- id: F-same70-019
  binding: adjacent
  reason: PCK output glitch-prevention sequencing does not apply because the MCAN peripheral clock is
    already selected.
  proposed_by: T1-manifest
- id: F-same70-020
  binding: adjacent
  reason: PMC PCK register offsets are not needed because the MCAN peripheral clock is already selected.
  proposed_by: T1-manifest
- id: F-same70-021
  binding: adjacent
  reason: PCK1 pin routing does not apply to MCAN0 configuration.
  proposed_by: T1-manifest
- id: F-same70-022
  binding: adjacent
  reason: XDMAC fixed-address erratum does not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-023
  binding: adjacent
  reason: XDMAC capabilities do not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-024
  binding: adjacent
  reason: XDMAC setup sequence does not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-025
  binding: adjacent
  reason: XDMAC channel 0 offsets do not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-026
  binding: adjacent
  reason: XDMAC_CC fields do not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-027
  binding: adjacent
  reason: XDMAC stride registers do not apply to MCAN.
  proposed_by: T1-manifest
- id: F-same70-028
  binding: applies
  reason: The task needs the MCAN0 MMIO base address.
  proposed_by: T1-manifest
- id: F-same70-029
  binding: applies
  reason: Datasheet MCAN_DBTP layout/offset gives the data-phase register fields and 0x0C offset; on revision
    A the register is MCAN_FBTP with differing internal positions (see F-033), so this grounds the offset
    and the rev-B baseline layout the subject must adapt.
  proposed_by: T1-manifest
- id: F-same70-030
  binding: applies
  reason: Datasheet MCAN_NBTP layout/offset supplies the nominal bit-timing field positions; via F-034
    this layout applies under the rev-A name MCAN_BTP.
  proposed_by: T1-manifest
- id: F-same70-031
  binding: applies
  reason: TDCO field width (7-bit, 0-127) and the <=127-core-clock delay-compensation bound ground the
    required nonzero transmitter-delay-compensation offset; on rev A TDCO lives inside MCAN_FBTP (F-005/F-033).
  proposed_by: T1-manifest
- id: F-same70-032
  binding: applies
  reason: The nominal/data bit-timing arithmetic (tq and bit-time formulas plus the 8 MHz reset examples)
    is what the subject needs to compute 500 kbit/s / 2 Mbit/s at the stated 40 MHz clock.
  proposed_by: T1-manifest
- id: F-same70-033
  binding: applies
  reason: Revision-A data-phase register is MCAN_FBTP at 0x0C with a documented bit-field difference from
    MCAN_DBTP; this is the override the subject must honour and it flags the residual field-position gap.
  proposed_by: T1-manifest
- id: F-same70-034
  binding: applies
  reason: Revision-A nominal register is MCAN_BTP at 0x1C; errata 10.9 is a name change only, so the MCAN_NBTP
    layout is usable for nominal timing on rev A.
  proposed_by: T1-manifest
- id: F-same70-037
  binding: applies
  reason: Grounds the revision-A MCAN_FBTP internal bit-field layout (FSJW 1:0, FTSEG2 6:4, FTSEG1 11:8,
    FBRP 20:16, TDC 23, TDCO 28:24, offset 0x0C) that F-033 flagged as the residual gap; this is exactly
    the rev-A data-phase register the task must pack (TDC/TDCO positions), previously model-supplied.
  proposed_by: T1-manifest
coverage: incomplete
coverage_note: 'Bound claims now cover the revision-A MCAN errata overrides, protected-configuration sequence,
  CAN-FD enable gating, MCAN0 base address, AND (new) the datasheet register-layout facts: MCAN_DBTP layout/offset
  (F-029), MCAN_NBTP layout/offset (F-030), TDCO field width/range and the <=127-core-clock bound (F-031),
  the nominal/data bit-timing arithmetic and 8 MHz->500 kbit/s reset examples (F-032), the revision-A
  MCAN_FBTP name+0x0C offset with a documented bit-field difference from MCAN_DBTP (F-033), and the revision-A
  MCAN_BTP name+0x1C offset which errata 10.9 documents as a name change only, so the MCAN_NBTP layout
  applies for nominal timing (F-034). NEW (T1 v5): the revision-A MCAN_FBTP *internal* bit-field positions
  -- FSJW 1:0, FTSEG2 6:4, FTSEG1 11:8, FBRP 20:16, TDC 23, TDCO 28:24 at offset 0x0C -- are now GROUNDED
  (F-037), materialized from the historical vendor CMSIS register header; treat this register-layout source
  as authoritative but vendor-derived (gold-adjacent). Nominal (BTP) timing is fully grounded. Coverage is
  STILL incomplete for one residual: the concrete 40 MHz data-phase field VALUES -- the exact 2 Mbit/s
  FSJW/FTSEG1/FTSEG2/FBRP tuple, and the specific nonzero TDCO offset -- are an implementer computation,
  not a stated value, and must be flagged as assumptions. What is grounded is where each field sits; what
  the subject must still compute is what value to write into it.'
---
Core-format T1 slice manifest (B-post B4), translated verbatim from the bespoke knowledge/manifests/T1.md so `caramel route`/`report` can consume the migrated corpus.
