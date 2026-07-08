---
id: F-dft-010
type: finding
kind: evidence
claim_role: generative
claim: "For a hydrogen-like atom in atomic units, the coefficient `f(r)` becomes `f(r) = l(l+1)/r^2 - 2*E - 2*Z/r`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p5
    excerpt_sha256: "46fffce39d5446e0ba08c6854e37efe216d8cc52559974701c5c1e08d8033127"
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
Extracted task-blind from S-002 by the frozen EXTRACT-PROMPT pass.

Scope stated by the source: Radial ODE for a hydrogen-like atom in Hartree atomic units
