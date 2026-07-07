---
id: F-dbr-008
type: finding
kind: evidence
claim_role: constraint
claim: "For the Bragg wavelength (`lambda_in = lambda_b`), the phase shift phi of a quarter-wave layer equals `pi/2`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p3
    excerpt_sha256: "79b0f3797866570dba33e9dc375f7506ee81bc369265447ce77c681f74086aa6"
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

Scope stated by the source: quarter-wave layer at the Bragg wavelength
