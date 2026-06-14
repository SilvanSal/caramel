---
id: F-crcl-ibw-devine
type: finding
kind: evidence
claim_role: invariant
claim: "Meridian ideal body weight uses Devine in kg: 50 + 2.3*(height_in - 60) for male, 45.5 + 2.3*(height_in - 60) for female."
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
  result: "A candidate using a different IBW formula shifts every weight-selection branch and fails the scorer."
implemented_by:
  - path: demo/clinical_crcl/experiment/score.py
    symbol: reference_crcl
    relation: implements
---
This finding pins the ideal-body-weight formula the selection rule depends on.
