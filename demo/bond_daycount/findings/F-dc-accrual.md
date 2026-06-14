---
id: F-dc-accrual
type: finding
kind: evidence
claim_role: invariant
claim: "Accrued interest = notional * annual_coupon_rate * (days/360), with days from the 30E/360 ISDA day-count."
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
  result: "A candidate that annualizes differently (e.g. divides by 365 in the rate term) fails the scorer."
implemented_by:
  - path: demo/bond_daycount/experiment/score.py
    symbol: reference_accrued
    relation: implements
---
This finding pins the accrued-interest assembly.
