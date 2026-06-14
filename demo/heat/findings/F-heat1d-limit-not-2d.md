---
id: F-heat1d-limit-not-2d
type: finding
kind: evidence
claim_role: constraint
claim: "The 1D explicit-FTCS heat-equation stability bound r <= 1/2 does not carry over to the 2D heat equation; the stable timestep shrinks as dimension increases."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-numerical-pde
    locator: heat1d
    excerpt_sha256: "5b2de5d556f9ceaf4da27e423672925b38c77035128363881cd89683f561cfe7"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "An implementation returning 0.5 is rejected as the 1D limit, not the 2D square-grid limit."
implemented_by:
  - path: demo/heat/code/stability.py
    symbol: max_stable_diffusion_number_2d
    relation: constrains
---
This finding prevents an agent from importing the common 1D parabolic bound into the 2D task.
