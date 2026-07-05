---
id: F-mcan-dbtp-layout
type: finding
kind: convention
claim_role: invariant
claim: "MCAN_DBTP at offset 0x0C has fields TDC, DBRP, DTSEG1, DTSEG2, DSJW."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-05"
non_vacuity_rationale: "A wrong bit position misconfigures the register; the bound can fail."
layout:
  register: MCAN_DBTP
  offset: "0x0C"
  width: 32
  reset: "0x00000A33"
  fields:
    - name: TDC
      bits: "23"
    - name: DBRP
      bits: "20:16"
    - name: DTSEG1
      bits: "12:8"
    - name: DTSEG2
      bits: "7:4"
    - name: DSJW
      bits: "2:0"
---
Register-layout fixture (P5-S06). Field positions mirror F-same70-029.
