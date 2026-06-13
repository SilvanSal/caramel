# Test Run — Slice S02

_Feature: knowledge-core · Slice: S02 · 2026-06-13 · Rigor: max_

## Command

```
.venv/Scripts/python.exe -m pytest -q
```

## Result

```
25 passed in 0.51s
```

16 carried from S01 (unchanged) + **9 new for S02**.

## S02 named tests (eval-spec mapping)

| Eval ID | Test | File | Status |
|---|---|---|---|
| E-04.4 | `test_aggregate_entailment_folds_supported_by_verdicts` | `tests/test_confidence.py` | ✅ pass |
| E-04.4 | `test_fold_is_order_independent` (non-negotiable #3) | `tests/test_confidence.py` | ✅ pass |
| E-04.1 | `test_confidence_derivation_rule` | `tests/test_confidence.py` | ✅ pass |
| E-04.2 | `test_high_confidence_requires_evidence_count_and_support` | `tests/test_confidence.py` | ✅ pass |
| E-04.3 | `test_neutral_entailment_abstains` | `tests/test_confidence.py` | ✅ pass |
| E-04.1/.2 | `test_synthesis_requires_high_parent_floor_for_high` | `tests/test_confidence.py` | ✅ pass |
| E-02.4 | `test_stored_confidence_must_match_derived` | `tests/test_validate.py` | ✅ pass |
| E-02.4 | `test_absent_basis_is_not_a_confidence_error` (scope guard) | `tests/test_validate.py` | ✅ pass |
| G-08 | `test_g08_synthesis_high_not_licensed_fails` | `tests/test_validate.py` | ✅ pass |

## End-to-end (user-visible outcome)

```
$ caramel validate tests/fixtures/F-syn-g08.md
[caramel] validate F-syn-g08.md | id=F-syn status=StatusEnum.draft | graph_nodes=1 | tier1=fail | gate=eligible | verdict=FAIL
  - confidence_not_derivable: stored 'high' != derived 'medium' for F-syn
exit=1
```

A correctly-derived finding (`tests/fixtures/F-valid-v02.md`, no stored confidence) passes.

## TDD ledger (max rigor — separate RED/GREEN commits)

| Pair | RED | GREEN |
|---|---|---|
| Fold (E-04.4) | `e8f6394` | `d3d9a80` |
| Derivation ladder (E-04.1/.2/.3) | `5cb195e` | `c725d1e` |
| Validator wiring (E-02.4, G-08) | `4738706` | `4c3f12c` |

## Notes

- `ruff` is not a project dependency (dev group is pytest-only), so no lint gate was run. Imports
  are hand-ordered stdlib → first-party.
- Cosmetic, pre-existing from S01 skeleton: the CLI prints `status=StatusEnum.draft` (enum repr)
  rather than `draft`. Out of S02 scope; flag for the S07 CLI-polish slice.
