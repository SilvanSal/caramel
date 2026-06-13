# Code Review — Slice S02

_Reviewer: Code-Reviewer · 2026-06-13 · Rigor: max (maximally adversarial)_

**Scope reviewed:** the S02 diff only — `src/caramel/confidence.py`, `src/caramel/config.py`,
`src/caramel/validate.py`, `src/caramel/graph.py`, and the two new test modules + fixture.
Verdict basis: correctness of the derivation against `design.md`, determinism, scope discipline.

## Verdict: **PASS** (2 advisory warns, none blocking)

## Correctness against the design rule

- Ladder in `derive_confidence` matches `design.md` §"Confidence derivation rule" exactly, and
  is evaluated **first-match-wins** (`contested` → `low` floor → `high` gate → `medium`). The
  `contested` short-circuit correctly dominates a green/support basis. ✅
- `high` gate enforces all five conjuncts including the synthesis carve-out
  (`kind != synthesis OR parent_confidence_floor == high`). Verified by
  `test_synthesis_requires_high_parent_floor_for_high` and G-08. ✅
- `K_HIGH` is a named constant injected as a keyword default — no magic `2` in the logic.
  Satisfies the slice-plan "Known risk" requirement (tunable without touching validation). ✅
- `fold_aggregate_entailment` is a `max` over a fixed priority map → **order-independent**
  (non-negotiable #3), not a left-fold. `test_fold_is_order_independent` guards this. ✅
- "Derive, never self-report" is applied twice: `check_confidence` recomputes
  `aggregate_entailment` from `supported_by[].entailment` and flags a disagreeing stored basis,
  then derives from the recomputed value. Good defensive depth for a max-rigor slice. ✅

## Warns (advisory — not blocking, carry forward)

1. **`aggregate_entailment is None` derives to `medium`.** When a finding carries a
   `confidence_basis` whose `aggregate_entailment` is `None` *and* has no `supported_by`
   entailments to fold, the ladder falls through to `medium`. The design rule does not name the
   `None` case; arguably absence of any entailment signal should abstain to `low` rather than
   grant `medium`. Not S02-blocking (no eval criterion exercises it, and entailment-presence is
   a **structural** check owned by S03). **Flag for S03** to decide whether a populated basis
   must carry a non-null aggregate, or whether S06's gate rejects `None`-aggregate findings from
   `verified` eligibility.
2. **`model_copy(update=...)` bypasses re-validation.** `check_confidence` swaps in the folded
   `aggregate_entailment` via `basis.model_copy(update=...)`, which does not re-run pydantic
   validators. Safe here because the injected value is a typed `EntailmentVerdict` member, but
   worth a one-line comment if this pattern spreads. Cosmetic.

## Scope discipline

- No status-transition logic (E-02.2 is S03), no atomicity (S04), no hash floor (S05), no
  `verified`-eligibility checklist (S06). `validate()` deepens only the confidence check; other
  Tier-1 checks remain explicitly stubbed. ✅
- `test_absent_basis_is_not_a_confidence_error` pins the scope boundary: a finding with no
  `confidence_basis` produces no `confidence_not_derivable`. ✅
- S01 carried-warns (fragile `_minimal_finding`, double pydantic import) were correctly **not**
  touched — they are sequenced for "when S03 next touches the test module." No scope creep. ✅

## TDD integrity

Three genuine RED→GREEN pairs, each RED commit shows the failing import/assertion before the
GREEN implementation (`e8f6394`→`d3d9a80`, `5cb195e`→`c725d1e`, `4738706`→`4c3f12c`). RED-C
failed on the two enforcement assertions (not a collection error), proving the stub's
always-pass behavior was the thing under test. ✅
