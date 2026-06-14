---
id: F-psd-detrend
type: finding
kind: evidence
claim_role: invariant
claim: "Reference periodogram subtracts the sample mean (constant detrend) before transforming."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: high
supported_by:
  - id: S-spectral-conventions
    locator: detrend
    excerpt_sha256: "51a694e90e4c9f8695286b2a9a734aacc6dd43feb43d2fe85b2a2461c6563082"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "An implementation that skips mean subtraction fails the detrend-sensitive (large-mean) case."
implemented_by:
  - path: demo/scicode_psd/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This finding pins the constant-detrend default.
