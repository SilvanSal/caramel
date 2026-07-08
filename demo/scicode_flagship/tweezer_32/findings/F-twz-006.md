---
id: F-twz-006
type: finding
kind: evidence
claim_role: generative
claim: "The peak on-axis intensity `I_0` of a focused Gaussian trap with power `P` and beam waist `w` is `I_0 = 2 * P / (pi * w^2)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-003
    locator: p2
    excerpt_sha256: "9e7b876997a3d8df7b929c26d6f453e6c35d5d2a06c7ccfd80a4835677f79bc9"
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

Scope stated by the source: a focused Gaussian trap of power P and beam waist w (peak intensity on axis)
