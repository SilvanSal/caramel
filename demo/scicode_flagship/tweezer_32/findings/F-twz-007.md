---
id: F-twz-007
type: finding
kind: evidence
claim_role: generative
claim: "The squared magnitude of the trapping field amplitude `|E_trap|^2` is related to the on-axis intensity `I_0` by `|E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0)`, derived from the relation `I_0 = (1/2) * c * epsilon_0 * |E_trap|^2`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-003
    locator: p3
    excerpt_sha256: "8556d79dee00610784014baccd2bb918dffed4dc8c5b1679d2ee1d99e581750c"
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

Scope stated by the source: the trapping-field amplitude of a focused Gaussian beam
