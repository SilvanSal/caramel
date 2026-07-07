---
id: F-twz-008
type: finding
kind: evidence
claim_role: generative
claim: "For two identical dipoles, the optical binding force along the separation `R` is obtained by setting `p = alpha * E_trap` for each particle and calculating the force due to the field `E_dip(R)` radiated by the other dipole."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-003
    locator: p4
    excerpt_sha256: "6c96765e0cd4d4e43fbd203776965399cf59dd0bc94df6cb4760d6177bbc225d"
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

Scope stated by the source: optical binding force between two identical induced dipoles along their separation vector
