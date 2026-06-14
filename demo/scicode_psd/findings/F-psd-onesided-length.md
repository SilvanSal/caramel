---
id: F-psd-onesided-length
type: finding
kind: evidence
claim_role: constraint
claim: "One-sided output length is floor(N/2)+1 (DFT bins 0..floor(N/2))."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: high
supported_by:
  - id: S-spectral-conventions
    locator: length
    excerpt_sha256: "4d1337eba5e0da6bcf942a752e5e54bc1a09fc639146a28d6f990865d10a4146"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "Returning the full N-length two-sided array fails the output-length check."
implemented_by:
  - path: demo/scicode_psd/experiment/score.py
    symbol: reference_psd
    relation: constrains
---
This finding pins the one-sided output length.
