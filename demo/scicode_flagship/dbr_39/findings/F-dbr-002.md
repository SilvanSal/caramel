---
id: F-dbr-002
type: finding
kind: evidence
claim_role: generative
claim: "The elements of the characteristic matrix are written as `A = cos(delta)`, `B = (i/eta) sin(delta)`, `C = i eta sin(delta)`, `D = cos(delta)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p2
    excerpt_sha256: "ada2f4bf9cd9c465759cd05456fe07ef1eac4d8f3794bffdf156854d082305d3"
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

Scope stated by the source: characteristic matrix of a single homogeneous dielectric layer
