---
id: F-lcz-009
type: finding
kind: evidence
claim_role: generative
claim: "The computed vectors `q_1, q_2, ..., q_{m+1}` are assembled as columns of the output matrix `Q`, which has orthonormal columns."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p4
    excerpt_sha256: "de9f576e0beb8fc969eeb92e9805fd0cba882f6f2758381a5e4de7b81c1752c1"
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

Scope stated by the source: the symmetric Lanczos iteration output
