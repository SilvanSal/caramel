---
id: F-ising-tc
type: finding
kind: evidence
claim_role: invariant
claim: "2D square-lattice Ising critical temperature kT_c/J = 2/ln(1+sqrt(2))."
verifiable: true
status: draft
namespace: build
created_at_graph: "2026-06-13"
supported_by:
  - id: S-onsager
    locator: p1
    excerpt_sha256: "33af1b61681fee99bf282d11b0c5feec3a43d17568b1f18f06df3f98893eab61"
    entailment:
      verdict: support
confidence: medium
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "kT_c bound fails on a perturbed-lattice mutant"
---

G-01 golden case: a clean, single-source, supported, hash-matching Ising critical-temperature
invariant. `validate` passes; derived confidence = medium (single-source support); the gate
reports verified-eligible.
