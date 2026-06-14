# Shipped: the "is this verified?" decision, made by code

_2026-06-14 · slice S06 · follows "proof that cited evidence is real" (S05)_

## What you can now do

Run `caramel gate verify <finding>` and get a mechanical yes/no on whether a finding is eligible to
be marked **verified** — plus, if no, the exact list of what's blocking it. The check runs a
7-point checklist and **no AI is involved**: it's pure, repeatable code, so the same finding always
gets the same verdict.

A finding is verified-eligible only if all of these hold:

- the claim is a single atomic statement,
- it's verifiable,
- every cited source actually *supports* it (no neutral/partial/contradicting evidence),
- it carries a confidence basis,
- nothing contradicts it (no confirmed contradiction),
- if it's a combined finding, its derivation is supported,
- and its stored confidence matches what the evidence licenses.

If any fail, you get back the specific failing items (e.g. `confidence_basis_missing`,
`confirmed_contradiction`) — no guessing.

## Plus: the "is it even well-formed?" rule for bounds

There's also a new validation rule for invariant/bound findings (like "drug volume V2 < 50 L"): a
bound is worthless if it can never actually fail. So an invariant must either carry a real check
(it failed on a deliberately-wrong example) or an explicit written rationale. With neither, it's
rejected (`invariant_non_vacuity_missing`). A rationale-only bound is allowed but flagged
`review_required` — it's honest about being weaker than a mechanical check.

## A subtlety we fixed

While testing, we found `caramel validate` was wrongly failing on perfectly valid *draft* findings
just because they weren't *verified* yet. Those are two different questions. Now `validate` answers
"is this well-formed?" and `gate verify` answers "is this ready to be trusted as verified?" — and a
valid draft passes validation cleanly.

## Where we are

6 of 7 P1 pieces done — **all the logic is built.** The last piece (S07) is wiring and proof: the
command-line tools, a set of worked golden examples (the Ising temperature, the tobramycin bound,
etc.) locked in as tests, and a speed check (validate 1000 findings in under 2 seconds, with no
network). All 61 tests pass.

_Full detail: `specs/knowledge-core/slices/06/handoff.md`._
