---
id: F-dft-003
type: finding
kind: evidence
claim_role: generative
claim: "The coefficient function `f(r)` in the ODE `u''(r) = f(r) u(r)` is defined as `f(r) = l(l+1)/r^2 - (2m/hbar^2) * (E - V(r))`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p3
    excerpt_sha256: "c8e9a00607d366d9837124db066e881cdfa28352e3408657360dffb3cb0b7dfd"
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

Scope stated by the source: Radial ODE for u(r)
