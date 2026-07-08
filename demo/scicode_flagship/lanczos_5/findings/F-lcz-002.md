---
id: F-lcz-002
type: finding
kind: evidence
claim_role: generative
claim: "For each step `j`, the unnormalized vector `v` is initialized as `v = A q_j`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p1
    excerpt_sha256: "a7c279549c7b57cb34941f5a32bf307c7facf8016879aaf98a6c78dbde955f10"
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
