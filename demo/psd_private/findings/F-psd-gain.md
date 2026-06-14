---
id: F-psd-gain
type: finding
kind: evidence
claim_role: invariant
claim: "Helios applies a fixed private calibration gain G = 1.37 to the final density; no other normalization is applied."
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
  result: "A candidate with no gain (or gain 1.0) fails every case; the gain is unknowable without this finding."
implemented_by:
  - path: demo/psd_private/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This is the B2-resistant local fact: an unguessable private calibration gain.
