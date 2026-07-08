---
id: F-twz-001
type: finding
kind: evidence
claim_role: generative
claim: "The quasi-static polarizability `alpha` of a homogeneous dielectric sphere of radius `a` and refractive index `n` embedded in vacuum is given by `alpha = 4 * pi * epsilon_0 * a^3 * (n^2 - 1) / (n^2 + 2)` where `epsilon_0` is the vacuum permittivity."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p1
    excerpt_sha256: "0427ca0b8e33d0a641a20cd783dee40e215f3672e67a9c36040a4fecd4720863"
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

Scope stated by the source: a homogeneous dielectric sphere in the Rayleigh approximation (radius much smaller than wavelength) embedded in vacuum
