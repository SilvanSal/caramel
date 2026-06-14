# Test Run — Slice S07

_Feature: knowledge-core · Slice: S07 · 2026-06-14 · Rigor: standard_

## Command

```
.venv/Scripts/python.exe -m pytest -q
```

## Result

```
75 passed in 0.75s
```

61 (S01–S06) + **14 new for S07** (golden corpus 10, perf 2, CLI exit-code/sources-dir 2).

## S07 named tests (eval-spec mapping)

| Eval ID | Test | File | Status |
|---|---|---|---|
| E-01.1 | `test_validate_exit_code_matches_rule_outcome` | `tests/test_cli.py` | ✅ pass |
| G-01 | `test_g01_hash_match_passes_and_is_eligible` | `tests/test_golden.py` | ✅ pass |
| G-02 | `test_g02_hash_mismatch_fails` | `tests/test_golden.py` | ✅ pass |
| G-03 | `test_g03_conjunction_split_required` | `tests/test_golden.py` | ✅ pass |
| G-05 | `test_g05_invariant_non_vacuity_missing` | `tests/test_golden.py` | ✅ pass |
| G-08 | `test_g08_confidence_not_derivable` | `tests/test_golden.py` | ✅ pass |
| R-01 | `test_golden_cases_stable_across_slices` (parametrized) | `tests/test_golden.py` | ✅ pass |
| perf | `test_validate_corpus_under_budget` (<2 s / 1000) | `tests/test_perf.py` | ✅ pass |
| no-net | `test_no_network_in_deterministic_path` (no socket) | `tests/test_perf.py` | ✅ pass |
| `--sources-dir` | `test_sources_dir_option_makes_g01_validate_and_gate_clean` | `tests/test_cli.py` | ✅ pass |

## Performance

`validate` over 1000 synthetic findings completes far under the 2 s budget (the whole 75-test suite
runs in ~0.75 s). The budget is met with large headroom, so the single-pass optimization (gate
roll-up recompute + S05 double source-load) was **not** required and is deferred post-P1.

## End-to-end (user-visible outcome)

```
$ caramel validate --sources-dir tests/fixtures/sources tests/fixtures/F-ising-tc.md
... | tier1=ok | gate=eligible | verdict=PASS    (exit 0)

$ caramel gate verify --sources-dir tests/fixtures/sources tests/fixtures/F-ising-tc.md
[caramel] gate verify F-ising-tc.md | id=F-ising-tc | eligible    (exit 0)
```

## TDD ledger

| Pair | RED | GREEN |
|---|---|---|
| `--sources-dir` + E-01.1 | `26e7c31` | `cc77b25` |
| golden corpus + R-01 | — (locks shipping behavior) | `b7be564` |
| perf + no-network budget | — (locks shipping behavior) | `8c2326f` |

## Notes

- **No new validator/gate logic** — S07 is integration glue + fixtures + assertions, composing
  S01–S06. The golden/perf tests lock already-shipping behavior, so they pass green without a
  meaningful RED.
- G-04, G-06..G-13 are P2/P3 (routing / JTMS / cite-or-flag) — out of P1, intentionally absent.
- This is the **final P1 slice**. Next: Stage 10 (Pipeline Critic) + telemetry, then the iteration
  loop.
