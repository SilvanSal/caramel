---
id: F-dc-convention
type: finding
kind: evidence
claim_role: constraint
claim: "The note's accrued interest uses a 30E/360 last-day-of-month day-count (30E/360 ISDA), not Actual/365, Actual/Actual, or basic 30/360 US."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-private-bond
    locator: convention
    excerpt_sha256: "338b3b0a2603030d8af6dc8c13643079124fd0bfbeff5379c240aff6712cbf19"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate using Actual/365 or basic 30/360 US produces a different accrued figure on month-end dates and fails the scorer."
implemented_by:
  - path: demo/bond_daycount/experiment/score.py
    symbol: reference_accrued
    relation: implements
---
This finding pins which day-count convention the instrument uses.
