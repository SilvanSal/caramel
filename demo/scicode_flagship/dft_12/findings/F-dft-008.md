---
id: F-dft-008
type: finding
kind: evidence
claim_role: generative
claim: "For a hydrogen-like atom of nuclear charge Z, the potential energy in SI units is `V(r) = -Z * e^2 / (4*pi*epsilon_0 * r)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p3
    excerpt_sha256: "c929fedc8be77ffbe191b492933c5d5e925fb80826ec1c1210a340773c58cb16"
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

Scope stated by the source: Hydrogenic Coulomb potential
