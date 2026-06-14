# Code Review — Slice S06

_Reviewer: Code-Reviewer · 2026-06-14 · Rigor: max (maximally adversarial)_

**Scope:** `gate.py` (real gate), `structural.py` (non-vacuity), `validate.py` (wire), `cli.py`
(`gate verify` + exit-semantics fix), tests + G-05 fixture.

## Verdict: **PASS** (2 advisory warns; 1 design fix made in-slice)

## Correctness — the gate

- `verify_eligibility` composes the **existing offline checks** into named items in a fixed order;
  `eligible = (failing_items == [])`. Deterministic (asserted). **Computed, not prompted** — no
  LLM, no network. E-02.1/E-02.3. ✅
- Item logic checked against design.md's checklist:
  - item 3 `entailment_not_all_support` is correctly **vacuous for synthesis** (empty
    `supported_by`); synthesis support is covered by item 6. ✅
  - item 5 fires on either a `confirmed` contradiction scan or a `confirmed` `contradicts` edge;
    `rejected`/`draft` edges do not trip it. ✅
  - item 6 requires `derivation_entailment.verdict == support` for `kind: synthesis`. ✅
  - the `structurally_invalid` roll-up folds `check_structural`/`check_non_vacuity`/
    `check_atomicity`/`check_excerpt_hashes`/`check_confidence`, keeping `failing_items` distinct
    from `ValidationResult.errors` (design.md S06 risk) without duplicating the specific codes. ✅
- **Carried decisions resolved correctly:** `draft`↔`disputed` and `None`-aggregate become gate
  ineligibility (items 3/5), not new hard errors and no status mutation — matches the plan. ✅

## Correctness — non-vacuity

- `check_non_vacuity` fires only for `invariant`/`constraint`; counts a `non_vacuity_check` only if
  it has a `result`, and a `non_vacuity_rationale` only if non-blank (`.strip()`). Rationale-only →
  no error but a `review_required` warning via `non_vacuity_review` (E-01.11). G-05 green. ✅

## Design fix made in-slice (good catch)

- `validate` previously exited non-zero on gate **ineligibility**, conflating "structurally
  invalid" with "not yet verified-eligible" — a valid **draft** would fail `caramel validate`.
  Fixed: `validate` exit code keys off Tier-1 validity (`result.ok`) only; gate ineligibility is
  reported as info and is exit-affecting only in `gate verify`. Pinned by
  `test_validate_passes_for_valid_draft_even_if_gate_ineligible`. ✅

## Warns (advisory — not blocking)

1. **Roll-up recomputes.** The `structurally_invalid` roll-up re-runs `check_atomicity` and
   `check_confidence` (already computed for items 1 and 7) and `check_excerpt_hashes` (file I/O).
   Correct but redundant; fold into a single pass when **S07** measures the <2 s/1000 budget
   (same family as S05's double-load advisory).
2. **Status not gated.** Eligibility intentionally ignores current `status` (eligibility ≠ current
   state). A `retired`/`convention` finding is not specially excluded; conventions pass item 3
   vacuously. Acceptable for P1 (the gate targets evidence/synthesis); revisit if conventions ever
   route through `verified`.

## Scope discipline

- No Tier-2 routing, no Tier-3 judges, no id→corpus resolution or perf harness (S07). The gate only
  reads existing deterministic signals; it does not mutate status/frontmatter. ✅

## TDD integrity

Two genuine RED→GREEN pairs (`b341df6`→`f531cfe`, `01e7d3b`→`d032f4a`) + a CLI smoke commit that
also fixed the exit-semantics bug it exposed. RED-2 failed on the missing `verify_eligibility`
symbol; the non-vacuity RED failed on the missing functions. ✅
