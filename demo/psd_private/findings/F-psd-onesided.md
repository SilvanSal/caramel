---
id: F-psd-onesided
type: finding
kind: evidence
claim_role: constraint
claim: "Helios PSD is one-sided: every bin is doubled except the DC bin (index 0) and, when N is even, the Nyquist bin (last); those two are not doubled."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-helios-psd
    locator: scaling
    excerpt_sha256: "6aa9f13dccb0cb24904005479d29a7ba0d581128de3b79dd1f5ea2f06b2f78eb"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate that doubles all bins (including DC/Nyquist) or doubles none fails the scorer."
implemented_by:
  - path: demo/psd_private/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This finding pins the one-sided factor-of-2 rule and its DC/Nyquist exceptions.
