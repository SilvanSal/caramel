# Step Spec: Slice S06

_Feature: knowledge-core · Slice: S06 · Created: 2026-06-13 · Rigor: max_

## User-visible outcome

(1) `caramel validate <path>` on a `claim_role: invariant`/`constraint` finding that has neither a
`non_vacuity_check` result nor a non-empty `non_vacuity_rationale` fails with
`invariant_non_vacuity_missing`; a rationale-only invariant **passes** validation but is annotated
with a `review_required` warning (it cannot count as mechanically non-vacuous). (2) A new command
`caramel gate verify <path>` runs the full 7-item `verified`-eligibility checklist (atomic ∧
verifiable ∧ all-`support` entailment ∧ `confidence_basis` populated ∧ no confirmed contradiction ∧
synthesis⇒derivation support ∧ confidence matches derived) and returns a machine-readable list of
failing items — the verdict is computed by code, never by a prompt.

## Eval criteria this step satisfies

- **E-01.7** — `claim_role: invariant` without `non_vacuity_check` or `non_vacuity_rationale` not `verified`-eligible | unit | `test_invariant_requires_non_vacuity_or_rationale` | RF-021
- **E-01.11** — rationale-only invariant fallback surfaced as `review_required`, not counted as mechanically non-vacuous | unit | `test_rationale_only_non_vacuity_is_review_required` |
- **E-02.1** — `verified`-eligible iff atomic ∧ verifiable ∧ all `support` ∧ basis populated ∧ no confirmed-contradiction ∧ (synthesis⇒derivation support) | integration | `test_verified_eligibility_full_checklist` | drives the gate over a fixture corpus
- **E-02.3** — `gate verify <id>` returns failing checklist items, computed not prompted | unit | `test_gate_verify_returns_failing_items` | mechanical-gate proof
- **G-05** — `F-tobramycin-v2` with `non_vacuity_check` absent AND `non_vacuity_rationale` empty → `validate` fail, error `invariant_non_vacuity_missing` | golden | `test_g05_invariant_non_vacuity_missing` | RF-021

## Rigor

`max` — the `gate verify` verdict is an enforcement/correctness path: a bug silently promotes a
finding to `verified` that should not be, corrupting every downstream cite-or-flag check. Separate
RED/GREEN commits; maximally-adversarial Code + Security review. The gate must be **computed, not
prompted** (E-02.3) and **byte-deterministic**.

## Design — two parts

### Part A: non-vacuity (validate path; E-01.7, E-01.11, G-05)

`check_non_vacuity(finding) -> list[str]` (errors) + `non_vacuity_review(finding) -> list[str]`
(warnings), both in `structural.py`, wired into `validate`:

- claim_role ∈ {invariant, constraint} ∧ `non_vacuity_check` is None ∧ (`non_vacuity_rationale`
  None or blank) → **error** `invariant_non_vacuity_missing`.
- claim_role ∈ {invariant, constraint} ∧ `non_vacuity_check` is None ∧ `non_vacuity_rationale`
  non-blank → **warning** `review_required: ... rationale-only non-vacuity` (E-01.11; the rationale
  fallback is a disclosed weakness, never mechanical proof).
- A `non_vacuity_check` with a `result` present → satisfied, no error/warning.

### Part B: the gate (GateResult; E-02.1, E-02.3)

Replace the `gate.py` stub. `verify_eligibility(finding, sources_dir) -> GateResult` composes the
existing Tier-1 checks into named checklist items; `eligible = (failing_items == [])`. Items:

1. `not_atomic` — `check_atomicity(finding)` non-empty.
2. `not_verifiable` — `finding.verifiable` is False.
3. `entailment_not_all_support` — any `supported_by` entry lacks `entailment` or its verdict ≠
   `support` (evidence path; vacuously satisfied when there is no `supported_by`, e.g. synthesis).
4. `confidence_basis_missing` — `finding.confidence_basis` is None.
5. `confirmed_contradiction` — `confidence_basis.contradiction_scan == confirmed` OR any
   `contradicts[]` edge with `status == confirmed`.
6. `synthesis_derivation_unsupported` — `kind == synthesis` and (`derivation_entailment` is None or
   its verdict ≠ `support`).
7. `confidence_mismatch` — `check_confidence(finding)` non-empty.
8. `structurally_invalid` — `check_structural` / `check_excerpt_hashes` / `check_non_vacuity`
   non-empty (a finding that fails Tier-1 validation can never be eligible; keep these as a single
   roll-up item so `GateResult.failing_items` stays distinct from `ValidationResult.errors`).

**Carried decisions resolved here:**
- `draft`↔`disputed` normalization (S03 carry): handled as **gate ineligibility**, not a new hard
  error — a finding with a non-`support`/`contradict` verdict fails item 3 (or 5), so it is simply
  not verified-eligible. No status mutation.
- `None`-aggregate → `medium` (S02 carry): an evidence finding with no support verdicts fails item
  3; a populated-but-`None`-aggregate basis is allowed to derive `medium` but cannot pass the gate
  without support entailment. No change to S02 needed.

CLI: add a `gate` sub-app with `verify <path>` → prints `eligible`/`ineligible` + failing items,
exit 0/1. (id→file resolution over a corpus is S07; v1 takes a path.)

## Sub-tasks (TDD pairs)

### T1 (RED→GREEN) — non-vacuity (E-01.7, E-01.11, G-05)

- [ ] **T1 RED:** `tests/test_structural.py`: `test_invariant_requires_non_vacuity_or_rationale`
  (invariant with neither → `invariant_non_vacuity_missing`; with a `non_vacuity_check.result` →
  none; non-invariant → none) and `test_rationale_only_non_vacuity_is_review_required`
  (rationale-only invariant → no error but a `review_required` warning). Plus a G-05 fixture
  `tests/fixtures/F-tobramycin-v2.md` and `tests/test_validate.py::test_g05_invariant_non_vacuity_missing`.
- [ ] **T1 GREEN:** `check_non_vacuity` + `non_vacuity_review` in `structural.py`; wire both into
  `validate` (error + warning lanes).

### T2 (RED→GREEN) — the eligibility gate (E-02.1, E-02.3)

- [ ] **T2 RED:** `tests/test_gate.py`: `test_gate_verify_returns_failing_items` (a finding failing
  several items returns exactly those named items; computed) and
  `test_verified_eligibility_full_checklist` (a fully-clean finding → `eligible=True, failing_items
  == []`; flip each input and assert the corresponding item appears).
- [ ] **T2 GREEN:** implement `verify_eligibility(finding, sources_dir) -> GateResult` in `gate.py`
  composing the existing checks; keep the old `gate()` stub name working or replace its callsite.

### T3 (RED→GREEN) — CLI `gate verify`

- [ ] **T3 RED:** a CLI test (or `test_validate.py`) invoking `gate verify` on a clean vs failing
  fixture asserts exit 0/1 and the failing-item output.
- [ ] **T3 GREEN:** add the `gate` Typer sub-app + `verify <path>` to `cli.py`; wire to
  `verify_eligibility`.

## Files this step will touch

- `src/caramel/structural.py` (modify) — `check_non_vacuity`, `non_vacuity_review`
- `src/caramel/gate.py` (replace stub) — `verify_eligibility`, `GateResult`
- `src/caramel/validate.py` (modify) — wire non-vacuity error + warning
- `src/caramel/cli.py` (modify) — `gate verify` sub-command
- `tests/test_structural.py`, `tests/test_gate.py` (new), `tests/test_validate.py` (modify)
- `tests/fixtures/F-tobramycin-v2.md` (new) — G-05

## Scope guards (do NOT implement here)

- No Tier-2 routing / JTMS (P2), no Tier-3 judges (P3/P4). The gate only **reads** existing
  deterministic signals; it does not call an LLM (E-02.3 — computed, not prompted).
- No id→file corpus resolution or performance harness (S07). `gate verify` takes a path in v1.
- Do not mutate finding status/frontmatter — the gate reports eligibility, it does not rewrite.

## Definition of done

- Named tests pass; full suite green. `gate verify` is deterministic and prompt-free.
- `caramel validate` on the G-05 fixture exits non-zero with `invariant_non_vacuity_missing`;
  `caramel gate verify` on a clean finding prints eligible + exit 0, on a failing one lists items +
  exit 1.
- `GateResult.failing_items` stays distinct from `ValidationResult.errors`. ASCII strings.
- `test-run.md` + `touched-files.txt` written.
