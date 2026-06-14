---
id: F-psd-onesided-factor
type: finding
kind: evidence
claim_role: constraint
claim: "One-sided PSD doubles every bin except DC (k=0) and, for even N, the Nyquist bin (k=N/2)."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: high
supported_by:
  - id: S-spectral-conventions
    locator: onesided
    excerpt_sha256: "19c3883c871c4e123dbb8b9f181177ee1a701af8cc493943c231249108ed7c4b"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "Doubling all bins (including DC/Nyquist) or doubling none fails the even-N cases."
implemented_by:
  - path: demo/scicode_psd/experiment/score.py
    symbol: reference_psd
    relation: constrains
---
This finding pins the one-sided power-folding factor and its endpoint exceptions.
