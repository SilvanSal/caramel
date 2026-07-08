---
id: F-dbr-001
type: finding
kind: evidence
claim_role: generative
claim: "The characteristic matrix M of a single homogeneous dielectric layer at normal incidence has the form `M = [ [ cos(delta), (i/eta) * sin(delta) ], [ i * eta * sin(delta), cos(delta) ] ]`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-001
    locator: p1
    excerpt_sha256: "fd50ba9510d28a75337c6549008ac921be54959f8dca1c91ea845315816b9575"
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

Scope stated by the source: single homogeneous dielectric layer at normal incidence
