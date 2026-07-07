---
id: F-supg-001
type: finding
kind: evidence
claim_role: generative
claim: "The rising branch of the P1 shape function on element `[x_{i-1}, x_i]` is defined as `omega^1(x) = (x - x_{i-1}) / h_{i-1}` for `x_{i-1} <= x <= x_i`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p1
    excerpt_sha256: "cae9930f4f88b652e3d53da5093470f206bc7b418db457befd2f1bdc437ca393"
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

Scope stated by the source: Piecewise-linear (P1) basis function associated with node i, on the left adjacent element `[x_{i-1}, x_i]` of a 1D mesh.
