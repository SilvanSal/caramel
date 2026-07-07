---
id: F-dbr-009
type: finding
kind: evidence
claim_role: generative
claim: "The characteristic matrix of the whole multilayer stack is the ordered product `M_stack = M_1 * M_2 * ... * M_N` taken in the order in which light crosses them."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-003
    locator: p1
    excerpt_sha256: "9380bb99bd5b1e73a7e365efdbc52667cefd49b7cb503871d2d64ce52572bd8b"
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

Scope stated by the source: multilayer stack of thin films
