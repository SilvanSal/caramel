---
id: F-scope-temporal
type: finding
kind: evidence
claim_role: invariant
claim: "On the current SAM E70/S70/V70/V71 datasheet (silicon revision B), register FOO is at offset 0x0C with reset value 0x00000000."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-05"
confidence: medium
scope:
  device_family: "SAM E70/S70/V70/V71"
  silicon_revisions: ["B"]
  condition: "Current-datasheet register definition; revision A renames this register."
valid_from: "2026-01-01"
valid_to: "2027-01-01"
supported_by:
  - id: S-vendor
    locator: p1
    excerpt_sha256: "602dcf30a473e3c428b34cb8eb08792f84cff5e2e9d1902b54eaab1d2e8b8c96"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_rationale: "A wrong offset would misconfigure FOO; the bound can fail."
---
Scope + temporal validity fixture (P5-S01). Field shape mirrors F-same70-029.
