# Shipped: one claim, one fact

_2026-06-13 · slice S04 · follows "verified is earned by the evidence" (S03)_

## What you can now do

The validator now catches claims that secretly say **two things at once**. If a claim bundles two
independent measured facts with an "and" — for example *"the critical temperature is kT_c/J ≈
2.269 **and** the magnetization exponent β = 1/8"* — it's flagged `split-required` and can't be
verified until you split it into two separate findings.

This matters because a single finding is supposed to be one independently-checkable statement. If
two facts ride in one claim, the evidence check, the hash, and the "verified" stamp all get
muddy — you can't tell which half the evidence actually supports.

## Deliberately careful, not clever

The check is intentionally narrow. It only triggers on a real top-level "and" joining two facts
that each carry a number/comparison. It does **not** trip on:

- a single fact with a side-note: *"kT_c/J = 2.269 with β = 1/8 as a consequence"* — one fact,
- a list of names: *"...for explicit Euler and leapfrog schemes"* — one fact,
- the letters "and" hiding inside a word like "st**and**ard".

The trade-off: a claim phrased purely in prose ("the temperature is X and the exponent is Y",
with no symbols) slips through for now — that case is handed to a smarter AI reviewer in a later
phase, rather than risking false alarms on legitimate single claims today.

## Where we are

4 of 7 P1 pieces done. Next is the big one: S05 — recomputing each piece of evidence's fingerprint
from the locally stored material, so we can prove a cited source actually exists and hasn't been
tampered with, **without ever touching the network**. That's also where your "difficult-source /
needs-human-check" requirement gets built in. All 33 tests pass.

_Full detail: `specs/knowledge-core/slices/04/handoff.md`._
