---
id: F-dft-004
type: finding
kind: evidence
claim_role: invariant
claim: "In the coefficient `f(r)`, the term `l(l+1)/r^2` represents the centrifugal (angular-momentum) barrier."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p4
    excerpt_sha256: "f9684f0be14693bb0c083caa5c8e15f569facb7098083b82bc5524f3718bb6fd"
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
