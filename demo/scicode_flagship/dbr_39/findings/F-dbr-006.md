---
id: F-dbr-006
type: finding
kind: evidence
claim_role: generative
claim: "For a quarter-wave stack, the physical thickness d of a layer with refractive index n at the design wavelength lambda_b is set to `d = lambda_b / (4 * n)`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p1
    excerpt_sha256: "1199fcf817a994c97ccfd7b59d62171b89b286d1e1d60f127e72540fc610cdb7"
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
Extracted task-blind from S-002 by the frozen EXTRACT-PROMPT pass.

Scope stated by the source: quarter-wave layer in a distributed Bragg reflector
