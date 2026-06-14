---
id: F-psd-normalization
type: finding
kind: evidence
claim_role: invariant
claim: "Reference PSD density divides squared magnitude by fs times window power: |X|^2 / (fs * sum(w^2))."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: high
supported_by:
  - id: S-spectral-conventions
    locator: density-normalization
    excerpt_sha256: "fa5049ad04ae1efaa795cd62ccab9946d183785ae38172003bcbd3ccf0f9482e"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "An implementation dividing by N or N^2 (a spectrum, not a density) fails every case."
implemented_by:
  - path: demo/scicode_psd/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This finding pins the density normalization (both fs and window power must appear).
