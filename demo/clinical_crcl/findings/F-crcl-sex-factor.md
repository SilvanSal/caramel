---
id: F-crcl-sex-factor
type: finding
kind: evidence
claim_role: invariant
claim: "Meridian Cockcroft-Gault sex_factor is 0.85 for female patients and 1.0 for male patients."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-meridian-crcl
    locator: formula
    excerpt_sha256: "5cf9b4a579345f4c9bc39d40641244bf31bd910dc5e72dd688dc8c3f67bc3bde"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate omitting the 0.85 female multiplier overestimates female clearance and fails the scorer."
implemented_by:
  - path: demo/clinical_crcl/experiment/score.py
    symbol: reference_crcl
    relation: implements
---
This finding pins the sex multiplier.
