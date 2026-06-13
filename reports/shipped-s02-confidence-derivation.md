# Shipped: confidence is now earned, not claimed

_2026-06-13 · slice S02 · follows "What I learned" (Stage 01) and the S01 schema work_

## What you can now do

Run the validator on a finding and it will **recompute that finding's confidence from its
evidence** — then reject the finding if the confidence written in the file doesn't match what the
evidence actually licenses. Before this, a finding could simply *declare* itself "high
confidence." Now it has to earn it.

Concretely, a finding is rejected with `confidence_not_derivable` when, for example, it claims
`high` confidence but only has a single supporting source, or a contradicting one, or (for a
combined "synthesis" finding) its parent findings aren't themselves high-confidence.

## The rule, in plain terms

- **Contested** — there's a confirmed contradiction. Overrides everything.
- **Low** — the evidence is neutral or contradicts, or the source's integrity is red.
- **High** — the evidence supports the claim, the source is clean, there are **at least two
  independent supporting sources**, and nothing contradicts it. (You confirmed this two-source
  threshold today — `K_high = 2`.)
- **Medium** — everything else, including a single clean supporting source.

The rule is deterministic and runs entirely offline — same inputs always give the same answer,
which is what lets us benchmark it reproducibly later.

## Why it matters

This is the trust signal the final "is this finding verified?" gate (a later piece) will stand
on. If confidence could be self-reported, the whole verified-knowledge guarantee would be hollow.

## Where we are

2 of 7 P1 pieces done. Next: the structural rules (S03) — checking that evidence findings
actually cite sources, that entailment verdicts are present, and similar. All 25 tests pass.

_Full detail: `specs/knowledge-core/slices/02/handoff.md`._
