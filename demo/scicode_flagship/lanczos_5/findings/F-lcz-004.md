---
id: F-lcz-004
type: finding
kind: evidence
claim_role: generative
claim: "The vector `v` is updated by subtracting `alpha_j q_j` and `beta_j q_{j-1}`: `v = v - alpha_j q_j - beta_j q_{j-1}`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p2
    excerpt_sha256: "48965dae7c007263fc5ec40d8cde49118f59557280e357643c43fb14216c2d96"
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

Scope stated by the source: the symmetric Lanczos iteration for `j = 1, 2, ..., m`
