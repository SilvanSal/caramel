# Test Run — P5-S02

_2026-07-05_

```
.venv/Scripts/python.exe -m pytest tests/ -q
154 passed in 0.81s
```

Baseline before slice: 144. New: 10 (`tests/test_scope_routing.py`, E-P5-02.1..7 + boundary +
byte-identity + determinism). CLI smoke: `caramel route ... --revision B` exits 0.

Lint/type: `ruff`/`mypy` not installed in `.venv` (carried gap). Code follows `code-style.md`.
