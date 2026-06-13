---
id: F-tobramycin-v2
type: finding
kind: evidence
claim_role: invariant
claim: "tobramycin peripheral volume V2 plausibility bound: V2 < 50 L (adult)."
verifiable: true
status: draft
namespace: build
created_at_graph: "2026-06-13"
supported_by:
  - id: S-pkgpt
    locator: p1
    entailment:
      verdict: support
---

G-05 golden case: a `claim_role: invariant` finding with NO `non_vacuity_check` and an empty
`non_vacuity_rationale`. `validate` must fail with `invariant_non_vacuity_missing` — an invariant
that is never exercised against a violating mutant cannot be trusted as a mechanical bound.
