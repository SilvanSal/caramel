---
id: F-haldane-pauli-expansion
type: finding
kind: evidence
claim_role: invariant
claim: "SciCode Haldane Hamiltonian basis: H(k)=d0*I+d1*sigma1+d2*sigma2+d3*sigma3."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-scicode-haldane
    locator: coefficients
    excerpt_sha256: "3e81a3daed66ff800754bd632eb90c82a78988ead10e31e832e7791327232856"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate using an incompatible off-diagonal convention fails the Hamiltonian matrix tests."
implemented_by:
  - path: demo/haldane/experiment/score.py
    symbol: reference_haldane
    relation: implements
---
This finding pins the Pauli expansion used by the scorer.
