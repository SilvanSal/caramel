---
id: F-crcl-scr-floor
type: finding
kind: evidence
claim_role: invariant
claim: "Meridian floors serum creatinine at 0.8 mg/dL: any SCr below 0.8 is raised to 0.8 before the Cockcroft-Gault calculation."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-meridian-crcl
    locator: creatinine
    excerpt_sha256: "652c0e52a804d16743bf80427b7324f56cc5ce229bd5709ad2417dbf91b69088"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate without the 0.8 mg/dL creatinine floor overestimates clearance for the low-SCr elderly case."
implemented_by:
  - path: demo/clinical_crcl/experiment/score.py
    symbol: reference_crcl
    relation: implements
---
This finding pins the serum-creatinine floor.
