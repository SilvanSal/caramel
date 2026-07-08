---
id: F-dbr-005
type: finding
kind: evidence
claim_role: invariant
claim: "At normal incidence the optical admittance eta equals the refractive index n (`eta = n`) in free-space admittance units."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p4
    excerpt_sha256: "3948a2dd7de1b8d1ff93269d78c072f1e25b2fdbe9a62857e6915dba11029f01"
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

Scope stated by the source: optical admittance of a layer at normal incidence
