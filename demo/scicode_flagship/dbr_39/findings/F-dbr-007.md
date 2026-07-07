---
id: F-dbr-007
type: finding
kind: evidence
claim_role: generative
claim: "For a quarter-wave layer, the phase shift phi for incident light of wavelength lambda_in is `phi = pi * lambda_b / (2 * lambda_in)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p2
    excerpt_sha256: "52973bb02b707590c24c26501adbe140e5a1bf37a8b803ff23c22aab83ffa3fd"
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

Scope stated by the source: quarter-wave layer in a distributed Bragg reflector
