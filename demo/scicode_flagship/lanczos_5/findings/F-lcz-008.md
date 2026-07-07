---
id: F-lcz-008
type: finding
kind: evidence
claim_role: invariant
claim: "The vectors `q_1, q_2, ..., q_{m+1}` satisfy orthonormality: `q_i^T q_k = 0` for `i != k` and `q_i^T q_i = 1`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p3
    excerpt_sha256: "a271af0d0c1fd8a284969e81ef488499c35d35344d0e0cefa5d3f87214ec97ba"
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

Scope stated by the source: the symmetric Lanczos iteration in exact arithmetic
