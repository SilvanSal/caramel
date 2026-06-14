---
id: F-ising-finite-size
type: finding
kind: evidence
claim_role: constraint
claim: "On a finite L x L lattice with periodic boundaries the apparent critical temperature approaches kT_c/J = 2/ln(1+sqrt(2)) as L increases."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-scicode-ising
    locator: finite-size
    excerpt_sha256: "f5aeba3beb4c9e3d25429c71a13fc08f7ba32e8c71991851dfbfd9f4d1ce11b6"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A finite-lattice estimate that does not converge toward 2.2692 as L grows violates this."
---
Finite-size caveat: do not expect the sharp transition on small lattices.
