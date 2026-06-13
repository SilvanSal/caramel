---
id: F-ising-bad-atom
type: finding
kind: evidence
claim_role: invariant
claim: "the critical temperature is kT_c/J ≈ 2.269 and the magnetization exponent β = 1/8"
verifiable: true
status: draft
namespace: build
created_at_graph: "2026-06-13"
supported_by:
  - id: S-onsager
    locator: "Onsager 1944, §4"
    entailment:
      verdict: support
---

G-03 golden case: this claim bundles two independent Ising-model predicates (the critical
temperature *and* the magnetization exponent) with a bare top-level `and`. `validate` must flag
`split-required` — each predicate should be its own atomic finding.
