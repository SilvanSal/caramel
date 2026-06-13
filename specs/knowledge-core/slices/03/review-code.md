# Code Review — Slice S03

_Reviewer: Code-Reviewer · 2026-06-13 · Rigor: standard_

**Scope reviewed:** the S03 diff — `src/caramel/structural.py` (new), `src/caramel/validate.py`
(wire), `tests/test_structural.py`, the `test_validate.py` addition, and the fixture.

## Verdict: **PASS** (1 advisory warn, none blocking)

## Correctness

- `infer_status` matches E-02.2: `contradict`→`disputed`; else `partial`/`neutral`→`draft`; else
  unchanged. Pure, non-mutating, order-independent (`any()` over the verdict list). ✅
- `check_structural` E-01.3 is correctly scoped to `kind: evidence` ∧ `status: verified`, keying
  the "missing verdict" case off `sb.entailment is None` (correct — `Entailment.verdict` is
  schema-required when `entailment` is present, so a present-but-verdictless entry is
  impossible). A draft evidence finding is exempt. ✅
- E-02.2 over-claim: a `verified` finding whose `infer_status` ≠ `verified` yields
  `status_not_justified`. Reachable, non-dead (a `verified` status is constructable). ✅
- **No duplication of S01's Level-1 rules.** E-01.2/.6/.9 are confirmed under canonical names via
  construction-`ValidationError` assertions, not re-implemented in the validator (a violating
  finding can't be constructed, so a re-check would be dead). Correct reconciliation. ✅
- Wiring: `validate()` aggregates `check_structural` alongside `check_confidence` over the same
  node loop; full suite 31/31 confirms no S01/S02 regression. ✅

## Scope discipline

- **Difficult-source extraction metadata correctly NOT implemented** (deferred to S05 per
  operator instruction; logged in `knowledge.md`). S03 touches zero source metadata. ✅
- No gate (`gate verify`) logic — S03 emits signals S06 will aggregate; it does not build the
  checklist. ✅
- Error strings are ASCII (Windows-console-safe) — good call for a CLI domain scientists run. ✅

## Warn (advisory — not blocking)

1. **Non-`verified` status corrections are not surfaced.** `infer_status` will report `disputed`
   for a `draft` finding carrying a `contradict` verdict, but `check_structural` only enforces the
   dangerous *upward* over-claim (declaring `verified`). A `draft`-with-`contradict` finding that
   arguably "should be `disputed`" is not flagged. This is a defensible S03 boundary (the
   dangerous case is the over-claim), but the `draft`↔`disputed` normalization should be decided
   by the **S06 gate / status management**. Flag for S06; no eval criterion requires it in P1.

## TDD integrity

Two genuine RED→GREEN pairs (`fcb5234`→`c6e81f2`, `973bf1d`→`886791e`); the canonical
confirmations + e2e fixture land in one GREEN commit (`73bb2b9`) since that behavior already
ships from S01 — correctly *not* dressed up with a fake RED. ✅
