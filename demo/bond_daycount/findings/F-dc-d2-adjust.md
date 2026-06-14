---
id: F-dc-d2-adjust
type: finding
kind: evidence
claim_role: invariant
claim: "30E/360 ISDA end-date rule: if the end day D2 is the last calendar day of its month, set D2 = 30 (incl. last day of February and the 31st)."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-private-bond
    locator: adjustment
    excerpt_sha256: "22cad6e42147255a7fd598a089acc851a1f3a076d064b2e4161c2359c57719ec"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate that does not adjust the end day for last-day-of-Feb (the basic 30/360 US behaviour) fails the February-end cases."
implemented_by:
  - path: demo/bond_daycount/experiment/score.py
    symbol: reference_accrued
    relation: implements
---
This finding pins the end-date endpoint adjustment (the key divergence from 30/360 US).
