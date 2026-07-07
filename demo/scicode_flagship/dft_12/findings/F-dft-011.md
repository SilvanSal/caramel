---
id: F-dft-011
type: finding
kind: evidence
claim_role: constraint
claim: "For the hydrogen atom (`Z = 1`), the potential energy in atomic units is `V(r) = -1/r`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p6
    excerpt_sha256: "5a8cfb364d38a09c96ea2d53ab6682880562f0d0f41765e269a9c887913ebca5"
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

Scope stated by the source: Hydrogen atom in Hartree atomic units
