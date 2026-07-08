---
id: F-dft-001
type: finding
kind: evidence
claim_role: generative
claim: "The reduced radial function `u(r)` is related to the full radial function `R(r)` by `u(r) = r * R(r)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p1
    excerpt_sha256: "04d6ffa8e091a5b62ee4644ce3ccceb73a2350ab4804339b469be4e8fc5f42c2"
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

Scope stated by the source: Radial part of the Schrödinger equation for a particle in a central potential
