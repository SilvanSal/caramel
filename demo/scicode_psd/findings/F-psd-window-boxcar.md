---
id: F-psd-window-boxcar
type: finding
kind: evidence
claim_role: invariant
claim: "Default reference window is boxcar (w[n]=1), so window power U = sum(w^2) = N."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: high
supported_by:
  - id: S-spectral-conventions
    locator: window-default
    excerpt_sha256: "283a2bec7b21fb50f9e35410529a0232897fc1cf0a011afbdef5ca90d06b47c2"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "Using sum(w)^2 = N^2 instead of sum(w^2) = N rescales every bin and fails."
implemented_by:
  - path: demo/scicode_psd/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This finding pins the default window and its power factor.
