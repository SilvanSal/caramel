# Independent verification pass — F-same70-029..034 (S07 protocol)

_2026-07-05 · reviewer `opus-d-agent` · D-phase runbook W1b._

Second-agent entailment review per `demo/_protocol/VERIFY-PROMPT.md`: each claim judged against
its **cited source excerpt only**, using the extracted datasheet/errata text as the verbatim
source. The reviewer did not author F-029..034 (authored in the prior follow-up re-extraction
pass), so `verification.independent: true` is truthful. Each finding now carries
`verification: {checked_by: opus-d-agent, independent: true}`.

Verdict vocabulary: `support` | `partial` | `neutral` | `contradict` (VERIFY-PROMPT).

---

## F-same70-029 — MCAN_DBTP layout — verdict: support

- Source: `ds-mcan-dbtp` @ p1462 (datasheet §48.6.4 "MCAN Data Bit Timing and Prescaler Register").
- deciding_span: `Name: MCAN_DBTP` · `Offset: 0x0C` · `Reset: 0x00000A33` · `Bit 23 – TDC` ·
  `Bits 20:16 – DBRP[4:0]` · `Bits 12:8 – DTSEG1[4:0]` · `Bits 7:4 – DTSEG2[3:0]` ·
  `Bits 2:0 – DSJW[2:0]`.
- note: every register-layout fact in the claim (offset, reset, all five field positions) is
  stated verbatim in the excerpt. The parenthetical "(silicon revision B)" is NOT in this
  datasheet excerpt; it is a cross-document attribution derived from the errata rev-A rename
  (F-033), not from this source. Substance fully supported; revision label is corpus-structural
  metadata, so no entailment demotion.

## F-same70-030 — MCAN_NBTP layout — verdict: support

- Source: `ds-mcan-nbtp` @ p1468 (datasheet §48.6.8 "MCAN Nominal Bit Timing and Prescaler Register").
- deciding_span: `Name: MCAN_NBTP` · `Offset: 0x1C` · `Reset: 0x06000A03` ·
  `Bits 31:25 – NSJW[6:0]` · `Bits 24:16 – NBRP[8:0]` · `Bits 15:8 – NTSEG1[7:0]` ·
  `Bits 6:0 – NTSEG2[6:0]`.
- note: all four field positions plus offset and reset are verbatim in the excerpt. Same
  "(silicon revision B)" cross-document caveat as F-029; substance fully supported.

## F-same70-031 — TDCO field + delay-compensation bound — verdict: support

- Sources: `ds-mcan-tdcr` @ p1478 (§48.6.15 "MCAN Transmitter Delay Compensation Register") and
  `ds-mcan-tdc-bound` @ p1431.
- deciding_span: `Offset: 0x48` · `Bits 14:8 – TDCO[6:0] Transmitter Delay Compensation Offset` ·
  `0 to 127: Offset value, in CAN core clock periods` · and (p1431) `The sum of the measured delay
  from CANTX to CANRX and the configured delay compensation offset MCAN_TDCR.TDCO has to be less
  or equal 127 CAN core clock periods. In case this sum exceeds 127 CAN core clock periods, the
  maximum value of 127 CAN core clock periods is used`.
- note: 7-bit TDCO[6:0] at bits 14:8, offset 0x48, range 0–127, and the ≤127-else-127 bound are
  all verbatim across the two excerpts. "(silicon revision B)" caveat as above. On rev A this
  register does not exist (F-005/F-033), consistent with the datasheet (rev-B) scope of this claim.

## F-same70-032 — bit-timing arithmetic — verdict: support

- Sources: `ds-mcan-dbtp-arith` @ p1462 and `ds-mcan-nbtp-arith` @ p1468.
- deciding_span: (NBTP) `tq = tcore clock x (NBRP + 1)` · `the length of the bit time is
  (programmed values) [NTSEG1 + NTSEG2 + 3] tq` · `With a CAN core clock frequency of 8 MHz, the
  reset value of 0x06000A03 configures the MCAN for a bit rate of 500 kbit/s`; (DBTP) `tq = (DBRP
  + 1) CAN core clock periods` · `[DTSEG1 + DTSEG2 + 3] tq` · `With a CAN core clock frequency of
  8 MHz, the reset value of 0x00000A33 configures the MCAN for a` 500 kbit/s bit rate.
- note: both tq formulas, both bit-time formulas, and both 8 MHz→500 kbit/s reset statements are
  verbatim. Fully supported.

## F-same70-033 — rev-A MCAN_FBTP override — verdict: support

- Sources: `errata-mcan-fbtp` @ p20 (errata §10.8), `ds-mcan-dbtp-offset`/`ds-mcan-dbtp` @ p1462.
- deciding_span: (errata 10.8) `The MCAN Data Bit Timing and Prescaler (MCAN_DBTP) register is
  named MCAN Fast Bit Timing and Prescaler (MCAN_FBTP) register. The MCAN_DBTP and MCAN_FBTP
  registers do not share the same bit fields.` · `Affected Silicon Revisions: A`; (datasheet)
  `Offset: 0x0C` for MCAN_DBTP.
- note: the rename, the "do not share the same bit fields" statement, the 0x0C offset (same
  physical slot), and the rev-A restriction are all in the excerpts. The finding's own GAP note
  (rev-A FBTP internal field positions not enumerated) is honest and confirmed — the excerpts do
  NOT state them. Fully supported; the recorded gap is the W3 research target.

## F-same70-034 — rev-A MCAN_BTP override — verdict: support

- Sources: `errata-mcan-btp` @ p20 (errata §10.9), `ds-mcan-nbtp-offset`/`ds-mcan-nbtp` @ p1468.
- deciding_span: (errata 10.9) `The MCAN Nominal Bit Timing and Prescaler (MCAN_NBTP) register is
  named MCAN Bit Timing and Prescaler (MCAN_BTP) register.` · workaround `Ensure that the name
  MCAN_BTP is used.` · `Affected Silicon Revisions: A`; (datasheet) `Offset: 0x1C`.
- note: the rename and rev-A restriction are verbatim. Errata 10.9 states NO bit-field difference
  (contrast 10.8, which does), so "name change only" is supported by the erratum's content and
  silence; the inference "MCAN_NBTP layout applies under the name MCAN_BTP" follows from that
  silence and is flagged in the claim itself. Supported.

---

## Census

- Findings reviewed: 6 (F-029..034). Verdicts: support ×6. Demoted: 0. Annotated: F-029/030/031
  carry the "silicon revision B is a cross-document attribution, not in the datasheet excerpt"
  note (no verdict change — the substantive claims are fully entailed).
- Independence: reviewer `opus-d-agent` did not author these findings ⇒ `independent: true`.
