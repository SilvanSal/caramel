---
id: F-syn
type: finding
kind: synthesis
claim_role: generative
claim: "Combining the CFL bound and the diffusion-number bound yields a single explicit-scheme stability envelope."
verifiable: true
status: draft
namespace: build
created_at_graph: "2026-06-13"
derived_from:
  - F-a
  - F-b
confidence: high
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 2
  contradiction_scan: none_found
  parent_confidence_floor: medium
---

G-08 golden case: a synthesis finding stores `confidence: high`, but its
`parent_confidence_floor` is only `medium`. The derivation rule does not license `high` for a
synthesis unless the parent floor is `high`, so `validate` must reject this with
`confidence_not_derivable` — confidence is derived, never self-reported.
