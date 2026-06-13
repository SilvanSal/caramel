# Shipped: "verified" now has to be earned by the evidence

_2026-06-13 · slice S03 · follows "confidence is earned, not claimed" (S02)_

## What you can now do

The validator now checks the link between a finding's **status** and what its **evidence
actually says**. Two new rejections:

- A finding can't be marked **verified** if any of its cited sources hasn't been checked for
  whether it *supports* the claim (no entailment verdict yet). You get
  `missing_entailment_verdict`.
- A finding can't be marked **verified** if its evidence is only partial, neutral, or actually
  contradicts the claim. The validator tells you what the status *should* be instead
  (`status_not_justified` — e.g. "entailment implies 'disputed'"). Partial/neutral evidence
  keeps a finding a draft; a contradiction makes it disputed.

The earlier evidence/assumption/unverifiable rules (an evidence finding must cite sources, an
assumption can't cite sources, an unverifiable claim can't be evidence) were already enforced —
they're now also locked down by tests under their official names.

## Why it matters

"Verified" is the label everything downstream trusts. S02 made sure confidence is computed, not
self-reported; S03 makes sure the *verified* status itself can't outrun the evidence. Together
they close the two ways a finding could lie about how trustworthy it is.

## One thing we deliberately deferred

You flagged a real gap: hard-to-extract sources (messy Excel, scanned PDFs, ambiguous table
locators) need a "human-check-required" signal so we never treat shaky extraction as clean
evidence. That requirement is now written into the spec, but we **deliberately did not build it
into S03** — it belongs with the source-handling work (S05). I've left a flag so the plan picks
it up before that slice starts.

## Where we are

3 of 7 P1 pieces done. Next: S04 — flagging non-atomic claims (a claim that secretly bundles two
statements gets `split-required`). All 31 tests pass.

_Full detail: `specs/knowledge-core/slices/03/handoff.md`._
