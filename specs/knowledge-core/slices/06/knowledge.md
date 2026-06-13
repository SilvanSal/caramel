# Knowledge: Slice S06 — non-vacuity validators + verified-eligibility gate

_Feature: knowledge-core · Slice: S06 · Created: 2026-06-13 · Rigor: max_

> Step-Researcher output. This is the last logic slice: it **composes** the S02–S05 checks into a
> mechanical gate. Authoritative: design.md §"Tier 1" + sequence diagram (line ~181), eval E-02.1.

## What this slice delivers

1. **Non-vacuity** (validate path): an `invariant`/`constraint` claim must carry a
   `non_vacuity_check` result or a non-empty `non_vacuity_rationale`; neither →
   `invariant_non_vacuity_missing` error (E-01.7/G-05). Rationale-only → `review_required` warning,
   never counted as mechanical non-vacuity (E-01.11).
2. **The gate** (`gate verify`): the 7-item `verified`-eligibility checklist, computed by composing
   existing deterministic checks — **no prompt, no LLM** (E-02.1/E-02.3).

## The checklist (design.md sequence diagram, line ~181)

> atomic ∧ verifiable ∧ all-support entailment ∧ confidence_basis populated ∧ no confirmed
> contradiction ∧ (synthesis⇒derivation support) ∧ confidence matches derived

Compose the existing functions — do **not** re-implement their logic:

| Item | Source check (reuse) | Fails when |
|---|---|---|
| `not_atomic` | `atomicity.check_atomicity` | non-empty |
| `not_verifiable` | `finding.verifiable` | is False |
| `entailment_not_all_support` | `finding.supported_by` | any entry missing `entailment` or verdict ≠ `support` |
| `confidence_basis_missing` | `finding.confidence_basis` | is None |
| `confirmed_contradiction` | `confidence_basis.contradiction_scan`, `finding.contradicts` | scan==`confirmed` or any edge status==`confirmed` |
| `synthesis_derivation_unsupported` | `finding.kind`, `finding.derivation_entailment` | synthesis ∧ (derivation_entailment None or verdict ≠ support) |
| `confidence_mismatch` | `confidence.check_confidence` | non-empty |
| `structurally_invalid` | `structural.check_structural` + `excerpt.check_excerpt_hashes` + `check_non_vacuity` | any non-empty (roll-up) |

`eligible = (failing_items == [])`. Item 3 is **vacuously satisfied for synthesis** (no
`supported_by`); synthesis support is covered by item 6.

## ValidationResult vs GateResult (design.md S06 risk — keep precise)

- `ValidationResult.errors` = the finding is **structurally invalid** (schema/atomicity/hash/
  non-vacuity). `caramel validate`.
- `GateResult.failing_items` = the finding is **valid but not verified-eligible**. `caramel gate
  verify`. The `structurally_invalid` roll-up item links the two without conflating them: a finding
  with validate errors is reported ineligible, but its specific schema errors stay in
  `ValidationResult`, not duplicated into `failing_items`.

## Carried decisions — resolve here

- **`draft`↔`disputed` normalization** (S03 carry): do **not** add a hard error or mutate status. A
  `contradict` verdict fails gate item 3/5 → not verified-eligible. `infer_status` (S03) already
  reports the should-be status for callers that want it. Done — gate-ineligibility is the resolution.
- **`None`-aggregate → `medium`** (S02 carry): leave S02 as-is. An evidence finding with no support
  verdicts fails item 3, so a `None`-aggregate basis cannot pass the gate regardless. Document it.

## Existing code this builds on (all real after S01–S05)

- `model.py`: `Finding` has `claim_role`, `verifiable`, `supported_by[].entailment.verdict`,
  `confidence_basis` (with `contradiction_scan`), `contradicts[].status`, `kind`,
  `derivation_entailment.verdict`, `non_vacuity_check.result`, `non_vacuity_rationale`. All typed.
- `ClaimRole` = `generative | invariant | constraint`; `ContradictionStatus` = `draft | confirmed |
  rejected`; `EntailmentVerdict` includes `support`.
- `confidence.check_confidence`, `structural.check_structural`, `atomicity.check_atomicity`,
  `excerpt.check_excerpt_hashes` — all `(finding[, sources_dir]) -> list[str]`, pure/offline.
- `gate.py` is the stub `gate(graph, finding_id) -> GateResult(eligible, failing_items)`. The CLI
  calls it as the skeleton gate; S06 replaces it with `verify_eligibility(finding, sources_dir)` and
  updates the callsite (the skeleton `gate()` in `cli.validate_cmd` can call `verify_eligibility`).

## Gotchas

- **Computed, not prompted** (E-02.3): the gate must be pure Python over typed fields — no LLM, no
  network. Reuse the offline checks. Keep it deterministic (stable item ordering).
- **Non-vacuity blank check**: treat `non_vacuity_rationale` of `None` **or** empty/whitespace as
  absent. `non_vacuity_check` counts as present only if it has a `result` (a bare empty model is not
  a satisfied check — guard on `non_vacuity_check is not None and non_vacuity_check.result`).
- **CLI nesting**: add `gate = typer.Typer()` + `app.add_typer(gate, name="gate")` with a `verify`
  command, so `caramel gate verify <path>` works. The existing `validate`/`version` commands stay.
- The skeleton `gate()` callsite in `validate_cmd` (it prints `gate=eligible/ineligible`) should now
  reflect the real gate; pass the typed `finding` + `sources_dir`.
- ASCII strings; offline; no status mutation.

## Test corpus shape

- `tests/test_structural.py` — non-vacuity error + rationale-only warning (E-01.7, E-01.11).
- `tests/test_gate.py` — checklist: clean finding eligible; each flipped input surfaces its item
  (E-02.1, E-02.3).
- `tests/fixtures/F-tobramycin-v2.md` — invariant claim with no non_vacuity_check and empty
  rationale (G-05). A clean variant (with a passing `non_vacuity_check.result`) for the eligible
  case if useful.
- `tests/test_validate.py` — G-05 end-to-end via the validate pipe.

## See also

- `specs/knowledge-core/design.md` §"Tier 1" + sequence diagram; `eval-spec.md` E-01.7/.11, E-02.1/.3, G-05
- `specs/knowledge-core/slices/05/handoff.md` (S06 gotchas, ValidationResult/GateResult distinction)
- RF-2026-06-13-021 (non-vacuity; rationale fallback = review-required, not moat)
