---
id: F-dft-006
type: finding
kind: evidence
claim_role: invariant
claim: "In Hartree atomic units, the constants are set to one: `hbar = 1`, `m = 1`, `e = 1`, and `4*pi*epsilon_0 = 1`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p1
    excerpt_sha256: "81e65e55bbf69bcfaff8555da7e76c9869b87415aa92e6f4b2411772fe15344b"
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

Scope stated by the source: Atomic-structure calculations
