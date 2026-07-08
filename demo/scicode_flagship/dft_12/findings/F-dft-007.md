---
id: F-dft-007
type: finding
kind: evidence
claim_role: constraint
claim: "In atomic units, the factor `2m/hbar^2` that multiplies the energy term becomes `2`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p2
    excerpt_sha256: "1a2aa5d344fa602293643f5f982f4f2e6d1a28ad273e5a6a36b94e0d0dee07ac"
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

Scope stated by the source: Radial Schrödinger equation in Hartree atomic units
