---
id: F-dc-daycount
type: finding
kind: evidence
claim_role: invariant
claim: "30E/360 day count is days = 360*(Y2 - Y1) + 30*(M2 - M1) + (D2 - D1) using the adjusted endpoints; fraction = days/360."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-private-bond
    locator: accrual
    excerpt_sha256: "e23c396807ed75ab2535d37fb4e9eee99da2729258b78a6baccb09da83dfff72"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate counting actual calendar days (Actual/360 or Actual/365) fails on every multi-month period."
implemented_by:
  - path: demo/bond_daycount/experiment/score.py
    symbol: reference_accrued
    relation: implements
---
This finding pins the day-count arithmetic and the /360 fraction.
