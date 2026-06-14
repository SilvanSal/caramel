---
id: F-haldane-b2-vector
type: finding
kind: evidence
claim_role: constraint
claim: "SciCode Haldane next-nearest-neighbor vector b2 equals a3-a1."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-scicode-haldane
    locator: vectors
    excerpt_sha256: "b900601cca3d3f01acc7f8edf3983dabd1c75870e243086898a813b3ae6087f3"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate using a different b2 relation fails the Hamiltonian matrix tests."
implemented_by:
  - path: demo/haldane/experiment/score.py
    symbol: reference_haldane
    relation: constrains
---
This finding pins the second next-nearest-neighbor vector.
