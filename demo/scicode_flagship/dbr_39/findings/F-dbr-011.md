---
id: F-dbr-011
type: finding
kind: evidence
claim_role: constraint
claim: "Matrix multiplication in the stack product is not commutative; the order `M(n1)` then `M(n2)` must be preserved."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-003
    locator: p3
    excerpt_sha256: "a7e440aa3e860be273645906837cf2f8bbb0e0e4b89c6efc76a5d1b5023dea6b"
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

Scope stated by the source: multilayer stack matrix product
