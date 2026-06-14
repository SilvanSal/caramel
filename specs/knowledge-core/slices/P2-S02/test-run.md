# Test Run — P2-S02

_Phase P2 · 2026-06-14 · max_

```
.venv/Scripts/python.exe -m pytest -q
87 passed
```

81 (prior) + **6 new** (E-05.1–.6).

| Eval | Test | Status |
|---|---|---|
| E-05.1 | `test_retraction_dirties_transitive_dependents` | ✅ |
| E-05.2 | `test_red_integrity_dirties_supported_findings` | ✅ |
| E-05.3 | `test_confirmed_contradiction_blocks_gate` | ✅ |
| E-05.4 | `test_synthesis_confidence_floor` | ✅ |
| E-05.5 | `test_dependency_cycle_rejected` | ✅ |
| E-05.6 | `test_no_verified_survives_retracted_justification` | ✅ |

CLI: `caramel propagate --findings-dir DIR --sources-dir DIR` → dirty set + cycle/floor (exit 1 on violation).
TDD: `b34606e`→`8851f76` (compute_dirty/cycle/floor); `8851f76`→`15ad625` (route dirty + CLI).
