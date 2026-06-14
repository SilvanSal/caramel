---
id: F-dc-d1-adjust
type: finding
kind: evidence
claim_role: invariant
claim: "30E/360 ISDA start-date rule: if the start day D1 is the last calendar day of its month, set D1 = 30 (incl. last day of February and the 31st)."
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
  result: "A candidate that only maps the 31st to 30 (and not last-day-of-Feb) fails the February-start cases."
implemented_by:
  - path: demo/bond_daycount/experiment/score.py
    symbol: reference_accrued
    relation: implements
---
This finding pins the start-date endpoint adjustment.
