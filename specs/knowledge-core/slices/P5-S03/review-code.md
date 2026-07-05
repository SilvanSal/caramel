# Code Review — P5-S03

_Code-Reviewer · 2026-07-05 · max (adversarial)_

**PASS** (1 advisory). The loop cannot recreate the disease it was built to cure. Three
independent guards, each tested:

1. **Bounded.** The `while iteration < budget` cap is hard — `test_budget_cap_is_hard` drives a
   corpus that changes every iteration (defeating the stalemate short-circuit) and confirms
   termination at exactly `budget`. `budget < 1` raises.
2. **No self-satisfying progress.** `_gate_blocked` runs the same `validate` gate the rest of the
   core routes behind over every `verified`-status finding and unions failures into `dirty`, so a
   dropped bad draft (non-vacuous invariant, tampered hash, undecidable confidence) is flagged, not
   routed. `test_gate_failing_draft_*` assert `F-bad` never appears in any iteration's `routable`.
3. **Honest termination.** `fixpoint` requires zero open gaps; anything else with gaps remaining is
   `budget_exhausted`, and the unresolved gaps are written verbatim to the ask_expert queue. The
   record never says "complete".

State lives in files (constitution #1): the manifest **and** corpus are reloaded every iteration,
so an external rung's re-adjudicated manifest + resolving claim is picked up on the next pass
(`test_resolvable_gap_reaches_fixpoint`, 2 iterations). Loop-state JSON is `sort_keys`,
LF-pinned, byte-identical across runs.

**Advisory:** the stalemate short-circuit (`signature == prev_signature` ⇒ stop) labels a
converged-with-unresolved-gaps run `budget_exhausted` even when the numeric budget was not reached.
This is the honest available label of the two the plan names and is documented in-module; a future
`stalled` reason could be added if the distinction becomes operationally useful. Non-blocking.
