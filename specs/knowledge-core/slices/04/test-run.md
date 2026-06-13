# Test Run — Slice S04

_Feature: knowledge-core · Slice: S04 · 2026-06-13 · Rigor: standard_

## Command

```
.venv/Scripts/python.exe -m pytest -q
```

## Result

```
33 passed in 1.15s
```

16 (S01) + 9 (S02) + 6 (S03) + **2 new for S04**.

## S04 named tests (eval-spec mapping)

| Eval ID | Test | File | Status |
|---|---|---|---|
| E-01.5 | `test_atomicity_rejects_conjunction_claim` | `tests/test_atomicity.py` | ✅ pass |
| G-03 | `test_g03_conjunction_claim_split_required` | `tests/test_validate.py` | ✅ pass |

The E-01.5 test also pins the four conservative-boundary **negatives** (qualifier phrase, noun
list, single predicate, `and`-substring-in-word) so they do NOT false-positive.

## End-to-end (user-visible outcome)

```
$ caramel validate tests/fixtures/F-ising-bad-atom.md
[caramel] validate F-ising-bad-atom.md | id=F-ising-bad-atom status=StatusEnum.draft | graph_nodes=1 | tier1=fail | gate=eligible | verdict=FAIL
  - split-required: claim of F-ising-bad-atom bundles two independent predicates with a bare conjunction; split into atomic findings
exit=1
```

## TDD ledger

| Pair | RED | GREEN |
|---|---|---|
| `is_atomic` + `check_atomicity` (E-01.5) | `72c73c7` | `58ec4b6` |
| Wire into `validate` + G-03 e2e (G-03) | `a8e92ad` | `11d73ee` |

## Notes

- Heuristic is conjunction-only and conservative (both sides of a top-level `and`/`;` must carry a
  relational operator). Non-conjunction multi-predicate detection is deferred to the Tier-3
  atomicity judge (P4), per the step-spec scope guard.
- No source metadata touched (difficult-source extraction remains deferred to S05). Error strings
  ASCII-only.
