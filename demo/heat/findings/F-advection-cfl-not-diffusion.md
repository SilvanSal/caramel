---
id: F-advection-cfl-not-diffusion
type: finding
kind: evidence
claim_role: constraint
claim: "The advection CFL condition C = u*dt/dx <= 1 is a hyperbolic-equation result and must not be used as the parabolic FTCS heat-equation stability limit."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-numerical-pde
    locator: advection
    excerpt_sha256: "e3eb65c7a5d89cff78d99ecc2073e49269e586de86b2d3aeb3ef0a3895f51436"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "An implementation returning 1.0 is rejected as the advection Courant default, not the heat-equation diffusion-number bound."
implemented_by:
  - path: demo/heat/code/stability.py
    symbol: max_stable_diffusion_number_2d
    relation: constrains
---
This finding catches the hyperbolic-CFL default that sounds plausible but is the wrong equation class.
