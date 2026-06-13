# Step Spec: Slice S02

_Feature: knowledge-core · Slice: S02 · Created: 2026-06-13_

## User-visible outcome

After running `caramel validate <path>`, any finding whose stored `confidence` value
disagrees with the value derived from its `confidence_basis` object (by the documented rule:
`contested` if confirmed contradiction, `low` if neutral/contradict entailment or red
integrity, `high` if support + green + count ≥ K_high + none_found, `medium` otherwise) is
rejected with error code `confidence_not_derivable` — and a finding with a correctly-derived
`confidence` passes this check.

## Eval criteria this step satisfies

Copied verbatim from `eval-spec.md`:

- **E-04.1** — `confidence` is a pure function of `confidence_basis` per the documented rule | unit test | `test_confidence_derivation_rule` | RF-018
- **E-04.2** — `high` requires `evidence_count ≥ K_high` ∧ `support` ∧ `none_found` | unit test | `test_high_confidence_requires_evidence_count_and_support` |
- **E-04.3** — `aggregate_entailment: neutral` → `draft`, no fabricated confidence (abstention) | unit test | `test_neutral_entailment_abstains` | RF-004/018
- **E-04.4** — Multiple source entailment verdicts fold deterministically into `aggregate_entailment` (`contradict` > `neutral` > `partial` > `support`) | unit test | `test_aggregate_entailment_folds_supported_by_verdicts` | avoids ambiguous multi-source confidence
- **E-02.4** — Finding whose stored `confidence` ≠ derived value fails validation | unit test | `test_stored_confidence_must_match_derived` | RF-018
- **G-08** — `F-syn` with `derived_from: [F-a, F-b]`, `parent_confidence_floor: medium`, but stored `confidence: high` → `validate` **fail**, error = `confidence_not_derivable` | golden case (integration) | `test_g08_synthesis_high_not_licensed_fails` | RF-018 derivation rule

## Rigor

`max` — this is a correctness/enforcement path: every downstream `verified`-eligibility verdict
depends on confidence being **derived, not self-reported**; a bug here silently corrupts the
gate's trust signal. The `aggregate_entailment` fold (E-04.4) is a deterministic multi-source
rule that must be byte-reproducible. **Separate RED then GREEN commits per TDD pair;
maximally-adversarial Code + Security review.**

## Operator decision (confirmed)

- **K_high = 2** — confirmed by operator 2026-06-13. Single-source `support` → `medium`, not
  `high`; `high` requires ≥ 2 distinct supporting sources (plus green integrity, `support`
  aggregate, `none_found`). Must live as a **named config constant** (`config.K_HIGH`), tunable
  without touching validation logic (slice-plan §"Known risk").

## Design rule (verbatim from design.md §"Confidence derivation rule")

```
contested  if contradiction_scan == confirmed
low        if aggregate_entailment in {neutral, contradict} OR source_integrity == red
high       if aggregate_entailment == support AND source_integrity == green
              AND evidence_count >= K_high AND contradiction_scan == none_found
              AND (kind != synthesis OR parent_confidence_floor == high)
medium      otherwise
```

The ladder is evaluated **top-to-bottom, first-match-wins**: `contested` dominates (a confirmed
contradiction outranks everything); then the `low` floor; then the `high` gate; else `medium`.

`aggregate_entailment` fold priority (E-04.4): `contradict` > `neutral` > `partial` > `support`.

## Sub-tasks (TDD pairs)

### T1 (RED) — `aggregate_entailment` deterministic fold (E-04.4)

- [ ] **T1 (RED):** Write `tests/test_confidence.py::test_aggregate_entailment_folds_supported_by_verdicts`:
  - `fold_aggregate_entailment([support, support])` → `support`
  - `fold_aggregate_entailment([support, partial])` → `partial`
  - `fold_aggregate_entailment([partial, neutral])` → `neutral`
  - `fold_aggregate_entailment([neutral, contradict])` → `contradict`
  - `fold_aggregate_entailment([support, partial, neutral, contradict])` → `contradict` (any contradict wins)
  - `fold_aggregate_entailment([])` → `None` (no sources, nothing to fold)
  - Order-independence: a shuffled input yields the byte-identical verdict (non-negotiable #3).

  Run → expect FAIL (`fold_aggregate_entailment` not implemented).

### T2 (GREEN) — implement the fold (E-04.4)

- [ ] **T2 (GREEN):** Add `src/caramel/confidence.py::fold_aggregate_entailment(verdicts) -> EntailmentVerdict | None`.
  Priority order `contradict > neutral > partial > support`; empty → `None`. Pure, no I/O.

### T3 (RED) — derivation rule + K_high + abstention (E-04.1, E-04.2, E-04.3)

- [ ] **T3 (RED):** Add to `tests/test_confidence.py`:
  - `test_confidence_derivation_rule` (E-04.1): table of `(confidence_basis, kind) → expected ConfidenceLevel` covering each rung — confirmed-contradiction→`contested`; neutral→`low`; contradict→`low`; red integrity→`low`; full high-gate→`high`; single-source support→`medium`; partial→`medium`.
  - `test_high_confidence_requires_evidence_count_and_support` (E-04.2): `evidence_count = K_HIGH - 1` with otherwise-high basis → `medium` (not high); `evidence_count = K_HIGH` → `high`; flip aggregate to `partial` → `medium`; flip `contradiction_scan` to `draft` → `medium`.
  - `test_neutral_entailment_abstains` (E-04.3): neutral aggregate never yields `high`/`medium`; derives to the `low` floor (no fabricated up-grade), and is independent of a high `evidence_count`.

  Run → expect FAIL (`derive_confidence` not implemented).

### T4 (GREEN) — implement the derivation rule (E-04.1, E-04.2, E-04.3)

- [ ] **T4 (GREEN):** Add `src/caramel/config.py::K_HIGH = 2` (operator-confirmed) and
  `src/caramel/confidence.py::derive_confidence(basis, kind, *, k_high=K_HIGH) -> ConfidenceLevel`
  implementing the ladder verbatim, first-match-wins. Pure function of its inputs only.

### T5 (RED) — validator wiring: stored ≠ derived fails (E-02.4, G-08)

- [ ] **T5 (RED):** Write `tests/test_validate.py`:
  - `test_stored_confidence_must_match_derived` (E-02.4): build a `Finding` whose basis derives `medium` but stores `confidence: high`; `validate(build_graph(f))` → `ok=False`, an error containing code `confidence_not_derivable`. A finding whose stored `confidence` equals the derived value → `ok=True`.
  - `test_g08_synthesis_high_not_licensed_fails` (G-08): fixture `tests/fixtures/F-syn-g08.md` — `kind: synthesis`, `derived_from: [F-a, F-b]`, basis `parent_confidence_floor: medium`, stored `confidence: high`; loading + `validate` → `ok=False` with `confidence_not_derivable` (high not licensed because `parent_confidence_floor != high`).
  - A finding with no `confidence_basis` (legacy/draft) → no `confidence_not_derivable` error (the absence case is the S06 gate's concern, not S02).

  Run → expect FAIL (`validate` is the always-pass stub).

### T6 (GREEN) — wire `check_confidence` into `validate()` (E-02.4, G-08)

- [ ] **T6 (GREEN):** Add `src/caramel/confidence.py::check_confidence(finding) -> list[str]`:
  recompute `aggregate_entailment` from `supported_by[].entailment` when present (never trust a
  self-reported basis field — flag a mismatch under `confidence_not_derivable`); derive; if
  `finding.confidence is not None` and `!= derived`, return `["confidence_not_derivable: ..."]`.
  Change `src/caramel/graph.py::build_graph` to attach the typed `Finding` to its node so the
  validator has the model (not just `model_dump()`); change `src/caramel/validate.py::validate`
  to iterate nodes and aggregate `check_confidence` errors into `ValidationResult`.

## Files this step will touch

- `src/caramel/config.py` (new) — `K_HIGH`
- `src/caramel/confidence.py` (new) — `fold_aggregate_entailment`, `derive_confidence`, `check_confidence`
- `src/caramel/graph.py` (modify) — attach typed finding to node
- `src/caramel/validate.py` (modify) — wire the confidence check, real errors
- `tests/test_confidence.py` (new) — E-04.1–E-04.4
- `tests/test_validate.py` (new) — E-02.4, G-08
- `tests/fixtures/F-syn-g08.md` (new) — G-08 golden fixture

## Definition of done

- All 6 named tests above pass; full suite green (S01's 16 + S02's new tests).
- `K_HIGH` is a named constant; no magic `2` in `confidence.py` logic.
- `derive_confidence` and `fold_aggregate_entailment` are pure (no I/O, no globals beyond the
  injected `k_high`); identical inputs → identical outputs.
- `caramel validate tests/fixtures/F-syn-g08.md` exits non-zero and prints a
  `confidence_not_derivable` line.
- Separate RED and GREEN commits for each TDD pair; `test-run.md` + `touched-files.txt` written.
