# Step Spec: Slice S04

_Feature: knowledge-core · Slice: S04 · Created: 2026-06-13_

## User-visible outcome

`caramel validate <path>` flags any `claim` string that bundles two independent predicates with a
bare top-level coordinating conjunction (error code `split-required`), blocking that finding from
`verified` eligibility — while a single-predicate claim with qualifiers (even one that mentions a
second quantity as a qualifier, e.g. "kT_c/J = 2.269 with β = 1/8 as a consequence") passes.

## Eval criteria this step satisfies

Copied verbatim from `eval-spec.md`:

- **E-01.5** — Bare conjunction / multi-predicate claim flagged `split-required` and not `verified`-eligible | unit test | `test_atomicity_rejects_conjunction_claim` | RF-017
- **G-03** — `F-ising-bad-atom`: claim "the critical temperature is kT_c/J ≈ 2.269 **and** the magnetization exponent β = 1/8" (two predicates) → `validate` flags `split-required`; not `verified`-eligible | golden case | `test_g03_conjunction_claim_split_required` | RF-017 atomicity

## Rigor

`standard` — a heuristic text check on the `claim` string; not a security or verdict-correctness
path. False positives hurt usability but not gate integrity (the gate still blocks; the user just
splits). Escalation to a Tier-3 atomicity judge is a future P4 concern. Single RED→GREEN per pair.

## The heuristic (conservative — define the boundary explicitly)

A claim is **non-atomic** (→ `split-required`) when it contains a **bare top-level coordinating
conjunction** (` and `, or a semicolon) that joins **two independent predicates**, where a segment
is an "independent predicate" iff it carries its own relational/equality operator
(`= ≈ < > <= >= ≤ ≥`). Both sides of the conjunction must independently carry such an operator.

This is deliberately narrow to avoid false positives (slice-plan S04 "Known risk"):

- ✅ flag: `"the critical temperature is kT_c/J ≈ 2.269 and the magnetization exponent β = 1/8"`
  — both sides have an operator (≈, =) → two predicates.
- ❌ do NOT flag: `"kT_c/J = 2.269 with β = 1/8 as a consequence"` — connector is `with`, not a
  top-level `and`; it is one predicate plus a qualifier.
- ❌ do NOT flag: `"The Courant number must be <= 1 for explicit Euler and leapfrog schemes."` —
  the `and` joins a noun list; only one side carries an operator.
- ❌ do NOT flag: `"The Courant number must be <= 1 for explicit Euler stability."` — single
  predicate.

**Out of scope (documented, not implemented):** detecting multiple top-level predicates that are
*not* joined by a coordinating conjunction (no `and`/`;`). That is harder and false-positive-prone;
it is deferred to the **Tier-3 atomicity judge (P4)**. S04 implements only the conjunction
heuristic.

## Sub-tasks (TDD pairs)

### T1 (RED) — `is_atomic` + `check_atomicity` (E-01.5)

- [ ] **T1 (RED):** `tests/test_atomicity.py::test_atomicity_rejects_conjunction_claim`:
  - `is_atomic("x = 1 and y = 2")` → `False`; the G-03 claim → `False`.
  - `is_atomic("The Courant number must be <= 1 for explicit Euler stability.")` → `True`.
  - `is_atomic("kT_c/J = 2.269 with β = 1/8 as a consequence")` → `True` (qualifier, not conjunction).
  - `is_atomic("The Courant number must be <= 1 for explicit Euler and leapfrog schemes.")` → `True`
    (noun list; only one side has an operator).
  - `check_atomicity(finding_with_conjunction_claim)` returns an error containing `split-required`;
    `check_atomicity(finding_with_atomic_claim)` returns `[]`.

  Run → expect FAIL (`caramel.atomicity` does not exist).

### T2 (GREEN) — implement the heuristic (E-01.5)

- [ ] **T2 (GREEN):** Add `src/caramel/atomicity.py::is_atomic(claim) -> bool` and
  `check_atomicity(finding) -> list[str]` (error code literal `split-required`). Pure, regex on
  the `claim` string only; no I/O.

### T3 (RED) — G-03 end-to-end via `validate` (G-03)

- [ ] **T3 (RED):** `tests/test_validate.py::test_g03_conjunction_claim_split_required`: load
  `tests/fixtures/F-ising-bad-atom.md` (a draft evidence finding with the two-predicate claim) →
  `validate(build_graph(f))` returns `ok=False` with an error starting `split-required`. (FAILS
  until `check_atomicity` is wired into `validate`.)

### T4 (GREEN) — wire `check_atomicity` into `validate()` (G-03)

- [ ] **T4 (GREEN):** Add `check_atomicity` to the per-node aggregation in
  `src/caramel/validate.py` alongside `check_confidence` and `check_structural`.

## Files this step will touch

- `src/caramel/atomicity.py` (new) — `is_atomic`, `check_atomicity`
- `src/caramel/validate.py` (modify) — wire `check_atomicity`
- `tests/test_atomicity.py` (new) — E-01.5
- `tests/test_validate.py` (modify) — G-03 e2e
- `tests/fixtures/F-ising-bad-atom.md` (new) — G-03 golden fixture

## Scope guards (do NOT implement here)

- No `confidence_basis` / source-metadata work. **No difficult-source extraction metadata**
  (deferred to S05 per operator instruction; the re-plan note is recorded in S03's handoff).
- No non-conjunction multi-predicate detection (Tier-3 judge, P4).
- No `verified`-eligibility checklist gate (S06) — S04 emits the `split-required` signal the gate
  will consume.

## Definition of done

- Named tests pass; full suite green (S01 16 + S02 9 + S03 6 + S04 new).
- `caramel validate tests/fixtures/F-ising-bad-atom.md` exits non-zero with `split-required`.
- The four ❌ negatives above do NOT flag (conservative boundary holds).
- `is_atomic` is pure (regex on the claim string; no I/O). Error strings ASCII-only.
- `test-run.md` + `touched-files.txt` written.
