---
id: F-dft-002
type: finding
kind: evidence
claim_role: generative
claim: "The reduced radial function `u(r)` satisfies the second-order ODE `u''(r) = [ l(l+1)/r^2 - (2m/hbar^2) * (E - V(r)) ] * u(r)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p2
    excerpt_sha256: "b848a4108910c146c509a1d5284fe1717e8bab260020047b84476f998ed624e7"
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

Scope stated by the source: Radial Schrödinger equation for a particle of mass m in a central potential V(r)
