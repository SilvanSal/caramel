---
id: F-ising-tc
type: finding
kind: evidence
claim_role: invariant
claim: "The 2D square-lattice Ising critical temperature is kT_c/J = 2/ln(1+sqrt(2)) (approximately 2.2692)."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-onsager-1944
    locator: tc
    excerpt_sha256: "dde421238c637320a9a98f8919e6d96c80aa15168d016a5f757817446a13ca2c"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "An implementation returning 2.0 fails the bound test |Tc - 2/ln(1+sqrt(2))| < 1e-6."
implemented_by:
  - path: demo/ising/code/critical_temp.py
    symbol: critical_temperature
    relation: implements
---
The exact Onsager result. A code unit computing the critical temperature must match this value.
