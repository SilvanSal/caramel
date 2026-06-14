# Test Run — P2-S03

_Phase P2 · 2026-06-14 · standard_

```
94 passed
```
87 (prior) + **7 new** (6 P2 golden + route/propagate perf).

| Golden | Test | Status |
|---|---|---|
| G-04 | `test_g04_invariant_routes_to_invariant_set` | ✅ |
| G-06 | `test_g06_retraction_dirties_synthesis` | ✅ |
| G-07 | `test_g07_confirmed_contradiction_both_flagged` | ✅ |
| G-09 | `test_g09_dual_set_partition` | ✅ |
| G-12 | `test_g12_dirty_excluded_but_flagged` | ✅ |
| G-13 | `test_g13_broken_evidence_not_routable` | ✅ |
| perf | `test_route_and_propagate_under_budget` (<1 s/1000) | ✅ |
| R-01 | P1 G-01/02/03/05/08 unchanged (`test_golden.py`) | ✅ |

route + propagate over 1000 findings each well under 1 s; offline.
