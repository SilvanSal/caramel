# Test Run — P2-S01

_Phase P2 · 2026-06-14 · Rigor: standard_

```
.venv/Scripts/python.exe -m pytest -q
81 passed
```

75 (P1) + **6 new** (E-03.1–.4 in-memory, from-disk load, CLI).

| Eval | Test | Status |
|---|---|---|
| E-03.1 | `test_route_returns_transitive_closure` | ✅ |
| E-03.2 | `test_route_excludes_unverified_and_dirty_surfaces_flagged` | ✅ |
| E-03.3 | `test_route_separates_generative_and_invariant_sets` | ✅ |
| E-03.4 | `test_route_output_is_deterministic` (shuffled corpus + seeds) | ✅ |
| — | `test_load_corpus_and_manifest_and_route`, `test_route_command` | ✅ |

End-to-end: `caramel route --slice <manifest> --findings-dir <dir>` → generative/invariant/flagged.

TDD: `beda801`→`dde6c96` (router); `6bb3acf`→`fdf062c` (disk+CLI). Transitive dirty propagation
deferred to P2-S02 (here non-`verified` ⇒ flagged, which satisfies E-03.2).
