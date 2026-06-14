---
id: F-meels-no-normalization
type: finding
kind: evidence
claim_role: constraint
claim: "Private MEELS benchmark does not normalize or rescale positive loss values."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-private-meels
    locator: clipping
    excerpt_sha256: "e8960bfd00df82c5f2e90463f7c1fc30601b224bd0e66bbfe62306b1d1b1eeb8"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate normalizing the output fails absolute-value scorer comparisons."
implemented_by:
  - path: demo/meels_private/experiment/score.py
    symbol: reference_loss
    relation: constrains
---
This finding blocks a common display-oriented normalization step.
