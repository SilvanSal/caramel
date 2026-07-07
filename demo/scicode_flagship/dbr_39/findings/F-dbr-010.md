---
id: F-dbr-010
type: finding
kind: evidence
claim_role: generative
claim: "The stack matrix for one period of a two-material DBR is `M = M(n1) * M(n2)`, where M(n1) and M(n2) are the single-layer matrices for the two materials using their own admittances `eta = n` and the shared quarter-wave phase phi."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-003
    locator: p2
    excerpt_sha256: "9d2bd2c81195b433237c49879b2a1dcd1779cdda6188594ec942ad56cd0f5dbf"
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
Extracted task-blind from S-003 by the frozen EXTRACT-PROMPT pass.

Scope stated by the source: one period of a two-material distributed Bragg reflector
