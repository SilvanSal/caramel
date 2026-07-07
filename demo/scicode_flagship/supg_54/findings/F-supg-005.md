---
id: F-supg-005
type: finding
kind: evidence
claim_role: invariant
claim: "The P1 basis function associated with node i is zero outside the support `[x_{i-1}, x_{i+1}]`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p3
    excerpt_sha256: "0d643c2c7df2ca7246e193c888f1751ff70a532e9369aa64458ddafb3b2a4a71"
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

Scope stated by the source: Piecewise-linear (P1) basis function associated with node i on a 1D mesh.
