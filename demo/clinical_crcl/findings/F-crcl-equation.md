---
id: F-crcl-equation
type: finding
kind: evidence
claim_role: invariant
claim: "Meridian renal dosing uses Cockcroft-Gault CrCl = (140 - age) * dosing_weight_kg * sex_factor / (72 * SCr_mg_dL), not an eGFR equation."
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
  result: "A candidate using an eGFR equation (MDRD/CKD-EPI) instead of Cockcroft-Gault fails the Meridian scorer."
implemented_by:
  - path: demo/clinical_crcl/experiment/score.py
    symbol: reference_crcl
    relation: implements
---
This finding pins the estimating equation as Cockcroft-Gault.
