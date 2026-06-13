---
id: F-verif-noent
type: finding
kind: evidence
claim_role: generative
claim: "Explicit Euler is stable for the heat equation only when r = alpha*dt/dx^2 <= 1/2."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-13"
supported_by:
  - id: S-001
    locator: "§4.1"
---

E-01.3 fixture: a finding claims `status: verified` but its single supporting source carries no
`entailment.verdict`. `validate` must reject it with `missing_entailment_verdict` — a verified
evidence finding is not eligible until every cited source has an entailment verdict.
