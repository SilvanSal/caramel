---
id: F-dft-005
type: finding
kind: evidence
claim_role: invariant
claim: "The sign convention in the ODE is such that the `(E - V)` term enters with a minus sign, as `-(2m/hbar^2)*(E - V(r))`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p5
    excerpt_sha256: "72290b0f57901fec4c4c14a88106e13786113fd95b8f6b5a894514072638dc06"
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
