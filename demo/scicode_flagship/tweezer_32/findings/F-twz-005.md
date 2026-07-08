---
id: F-twz-005
type: finding
kind: evidence
claim_role: generative
claim: "The time-averaged optical force `F` on an induced dipole `p` in a total electric field `E` is given by the gradient force `F = (1/2) * Re{ sum_j p_j * grad(E_j*) }`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-003
    locator: p1
    excerpt_sha256: "4f1cd1a237287e3c2b77152e640821ca3a415d60154f0fb5cdae82dfdaec0fd7"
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

Scope stated by the source: an induced dipole p in a total electric field E (time-averaged optical force)
