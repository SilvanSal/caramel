---
id: F-psd-window-norm
type: finding
kind: evidence
claim_role: invariant
claim: "Helios window power normalization is U = sum(w[n]^2), the sum of squared window values (not the squared sum, not N)."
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
  result: "A candidate normalizing by N or by sum(w)^2 fails the scorer on every windowed case."
implemented_by:
  - path: demo/psd_private/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This is the most common silent PSD bug: the window normalization choice.
