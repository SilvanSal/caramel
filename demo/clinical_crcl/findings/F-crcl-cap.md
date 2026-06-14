---
id: F-crcl-cap
type: finding
kind: evidence
claim_role: constraint
claim: "Meridian reported CrCl is capped at 120 mL/min; any computed value above 120 is reported as 120."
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
  result: "A candidate without the 120 mL/min cap fails the high-clearance young-patient case."
implemented_by:
  - path: demo/clinical_crcl/experiment/score.py
    symbol: reference_crcl
    relation: implements
---
This finding pins the upper clearance cap.
