---
id: F-dbr-004
type: finding
kind: evidence
claim_role: generative
claim: "The phase thickness delta is defined as `delta = 2 * pi * n * d / lambda`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p3
    excerpt_sha256: "eaf060f2cd7d189e40bb66f5ed8a7e11665687496c72cc111ffecadcfc8ca3ae"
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

Scope stated by the source: phase thickness of a layer with refractive index n and physical thickness d
