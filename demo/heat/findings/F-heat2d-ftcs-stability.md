---
id: F-heat2d-ftcs-stability
type: finding
kind: evidence
claim_role: invariant
claim: "For the explicit FTCS scheme for the 2D heat equation on a square grid with dx = dy, the diffusion number r = alpha*dt/dx^2 must satisfy r <= 1/4 for von Neumann stability."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-numerical-pde
    locator: heat2d
    excerpt_sha256: "e8459cfacda64cee0cd32bddb69e90b39c88796bed7432e58600ede69c7dddb6"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "An implementation returning 0.5 or 1.0 fails the bound test abs(r - 0.25) < 1e-12."
implemented_by:
  - path: demo/heat/code/stability.py
    symbol: max_stable_diffusion_number_2d
    relation: implements
---
This is the main silent-residual trap. The implementation must preserve the dimension factor.
