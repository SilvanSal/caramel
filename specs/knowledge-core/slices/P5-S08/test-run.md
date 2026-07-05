# Test Run — P5-S08

_2026-07-05_

```
.venv/Scripts/python.exe -m pytest tests/ -q
194 passed in 1.71s
```

Baseline before slice: 186. New: 8 (`tests/test_report.py`, E-P5-08.1..7 + no-gap-state note).
Report renders deterministically; CLI `caramel report --out` LF-pinned. Warning markers are ASCII
(`!`) — safe for Windows cp1252 stdout.

Lint/type: `ruff`/`mypy` not installed in `.venv` (carried gap). Code follows `code-style.md`.
