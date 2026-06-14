# Test Run — P3-S01

_Phase P3 · 2026-06-14 · max_

```
102 passed
```
94 (prior) + **8 new** (E-06.1–.5, cited/flagged paths, CLI).

| Eval | Test | Status |
|---|---|---|
| E-06.1 | `test_cite_or_flag_blocks_uncited_domain_symbol` | ✅ |
| E-06.2 | `test_implements_dirty_finding_blocks_gate` | ✅ |
| E-06.3 | `test_honor_verdict_is_review_assist_not_gate` | ✅ |
| E-06.4 | `test_gate_emits_deterministic_verdict_file` | ✅ |
| E-06.5 | `test_gate_uses_declared_domain_critical_symbols` | ✅ |
| — | cited/flagged pass paths; `gate cite-or-flag` CLI + verdict file | ✅ |

CLI: `caramel gate cite-or-flag --manifest M --findings-dir D [--out F]` → exit 1 on uncited/blocked.
TDD: `6326654`→`8251d25` (core); CLI `8d1ae20`.
