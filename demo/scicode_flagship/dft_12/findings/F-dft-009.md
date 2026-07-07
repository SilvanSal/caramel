---
id: F-dft-009
type: finding
kind: evidence
claim_role: constraint
claim: "In atomic units, the Coulomb potential for a hydrogen-like atom reduces to `V(r) = -Z/r`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p4
    excerpt_sha256: "df6370deaa5e4e28b15661898e76a37c7afaaed05fc276784b248c6cc4e8fdd8"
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

Scope stated by the source: Hydrogenic Coulomb potential in Hartree atomic units
