---
id: F-lcz-010
type: finding
kind: evidence
claim_role: invariant
claim: "The coefficients `alpha_j` and `beta_j` are the diagonal and off-diagonal entries of the tridiagonal projection of `A`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p5
    excerpt_sha256: "fa29bcd213322e6ab3ccbcd3428020141aa378deeccea423df28cd6f47c28779"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "Flagship: excerpt-hash floor + structural validation; no per-claim ablation authored."
---
Extracted task-blind from S-001 by the frozen EXTRACT-PROMPT pass.

Scope stated by the source: the symmetric Lanczos iteration in exact arithmetic
