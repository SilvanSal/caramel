---
id: F-twz-004
type: finding
kind: evidence
claim_role: generative
claim: "For two dipoles aligned perpendicular to the separation vector `R`, the component of the electric field of one dipole at the location of the other that is parallel to the dipole moments is `E_perp(R) = (p/(4*pi*epsilon_0)) * (k^2/R + i k/R^2 - 1/R^3) * exp(i k R)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p2
    excerpt_sha256: "13ba7198db85b166995cccf5512e270cac3e032f401609587e50eff034eb9d36"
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

Scope stated by the source: two oscillating electric dipoles whose moments are aligned perpendicular to the separation vector R (polarized transverse to the line joining them)
