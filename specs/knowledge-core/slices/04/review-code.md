# Code Review — Slice S04

_Reviewer: Code-Reviewer · 2026-06-13 · Rigor: standard_

**Scope reviewed:** `src/caramel/atomicity.py` (new), `src/caramel/validate.py` (wire),
`tests/test_atomicity.py`, the `test_validate.py` G-03 addition, and the fixture.

## Verdict: **PASS** (1 advisory warn, none blocking)

## Correctness

- `is_atomic` matches the documented conservative heuristic: split on a bare top-level ` and `
  (space-guarded — `"standard"` is not split, asserted by `test ... "standard deviation"`) or `;`,
  then flag only when **two** segments independently carry a relational operator. ✅
- The four conservative-boundary negatives are pinned by the test and pass: qualifier phrase
  (`with β = 1/8 as a consequence`), noun list (`Euler and leapfrog schemes`), single predicate,
  and an `and`-substring-in-word. The G-03 symbolic conjunction is flagged. ✅
- `check_atomicity` emits `split-required` unconditionally on a non-atomic claim (status-
  independent — correct: a non-atomic claim is malformed at any status, unlike S03's
  `verified`-only `missing_entailment_verdict`). ✅
- Wiring: `validate()` aggregates `check_atomicity` with the S02/S03 checks; suite 33/33, no
  regression. Error string is ASCII and references the id, not the (Unicode) claim text. ✅
- Regexes compiled at module scope; both are linear (literal alternations + `\s+`) — **no ReDoS**.
  Pure, no I/O. ✅

## Warn (advisory — not blocking; this is the documented design boundary)

1. **Prose conjunctions escape the heuristic.** Because a "predicate" is detected by a symbolic
   relational operator, a two-predicate claim phrased *without* symbols — e.g. "the temperature
   **is** 2.269 and the exponent **is** 1/8" — is **not** flagged (neither side matches
   `_REL_OP`). This is an intentional false-negative: prose-phrased conjunctions are exactly what
   the **Tier-3 atomicity judge (P4)** is for, and widening the Tier-1 heuristic to catch them
   would risk false positives on legitimate single predicates. Documented in `knowledge.md`
   §"Out of scope" and the step-spec. Acceptable for P1; flag for the P4 judge.

## Scope discipline

- No source metadata, no `confidence_basis`, **no difficult-source extraction metadata** (deferred
  to S05). No gate logic (S06). Only the `claim` string is read. ✅
- Non-conjunction multi-predicate detection correctly deferred to Tier-3 (P4). ✅

## TDD integrity

Two genuine RED→GREEN pairs (`72c73c7`→`58ec4b6` unit; `a8e92ad`→`11d73ee` e2e wiring). RED-3
failed on `validate` returning `ok=True` (not a collection error), proving the wiring was the
thing under test. ✅
