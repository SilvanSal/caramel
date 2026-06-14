---
id: F-crcl-weight-selection
type: finding
kind: evidence
claim_role: constraint
claim: "Meridian dosing weight: if TBW < IBW use TBW; if TBW > 1.25*IBW use adjusted = IBW + 0.4*(TBW - IBW); otherwise use IBW."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-meridian-crcl
    locator: weight
    excerpt_sha256: "acaa1ea33ef30fb4d2d24e8031b7f3584b40a36031282c39c0013b12931dd918"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate that plugs total body weight directly into Cockcroft-Gault fails the obese and normal-weight cases."
implemented_by:
  - path: demo/clinical_crcl/experiment/score.py
    symbol: reference_crcl
    relation: implements
---
This is the central local convention: the three-way dosing-weight selection rule.
