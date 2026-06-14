# Shipped: Phase P1 is complete — the deterministic core works end-to-end

_2026-06-14 · slice S07 · completes Phase P1 · follows "the verified gate, made by code" (S06)_

## What you can now do

You have a working command-line tool that checks hard-domain findings against the FINDINGS-SPEC,
with **no AI in the loop** — every verdict is deterministic, offline, and repeatable:

- `caramel validate <finding>` — checks a finding is well-formed: full schema, confidence that's
  derived (not self-claimed), evidence that actually supports it, atomic claims, a verified
  evidence fingerprint, and a non-vacuous bound. Exits cleanly or lists exactly what's wrong.
- `caramel gate verify <finding>` — runs the 7-point "is this ready to be trusted as verified?"
  checklist and lists any blockers.
- Both take `--sources-dir` to point at your source library.

## Locked in as proof

Five worked examples are now permanent tests, so the behavior can't silently regress:

- the **Ising critical temperature** (clean, passes, verified-eligible),
- the same with a **tampered evidence fingerprint** (caught),
- a claim that **bundles two facts** (flagged to split),
- a **drug-volume bound with no failure check** (rejected as vacuous),
- a **combined finding that over-claims its confidence** (rejected).

And a speed check: the validator chews through **1000 findings in well under 2 seconds, touching
the network zero times.**

## What this means

The whole Tier-1 promise of caramel — "catch the silent domain error, deterministically, on cheap
local compute" — is real and runnable today. This is the foundation the smarter layers build on.

## Where we go next

Phase P1 is done (7 of 7 pieces). The natural next phase is **P2: the routing layer** — pulling the
right verified findings into a coding task by following the dependency graph, and automatically
retiring anything whose evidence goes stale. That's a fresh planning round whenever you're ready.

First, I'll do a quick build retrospective and offer you an optional (anonymous) note about how the
build went — your call entirely.

_Full detail: `specs/knowledge-core/slices/07/handoff.md`._
