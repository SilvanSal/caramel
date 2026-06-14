---
id: F-psd-window-hann
type: finding
kind: evidence
claim_role: invariant
claim: "Helios applies a periodic Hann window of length N to the input: w[n] = 0.5 - 0.5*cos(2*pi*n/N) for n = 0..N-1."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-helios-psd
    locator: window
    excerpt_sha256: "d10ca6ff87761560304db5142fec97dbebfb5b767e39d3c5a8a787eb1c1f23ce"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate using a symmetric Hann (2*pi*n/(N-1)) or no window fails the scorer."
implemented_by:
  - path: demo/psd_private/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This finding pins the exact (periodic) Hann window.
