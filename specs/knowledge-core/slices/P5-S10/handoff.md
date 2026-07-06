# Handoff — P5-S10 — source overrides + S08 report gaps

_2026-07-06 · Owner: Codex · Status: done_

## Summary
P5-S10 implements the ratified §10 source-override edge and closes the three recorded S08 report
renderer gaps in fixture-tested core code.

## What Changed
- Added `Finding.supersedes_source: list[SupersedesSource]`, where each entry requires `id`,
  `locator`, and `note`.
- Added source-override graph edges as `supersedes_source` source dependencies.
- Rendered per-claim `Overrides source` blocks in `caramel report`.
- Rendered per-claim verification records (`checked_by`, `independent`).
- Rendered manifest coverage and coverage_note.
- Added model/report regression tests for the new edge and renderer fields.

## Validation
```text
.venv\Scripts\python.exe -m pytest -q tests demo\mcu_errata\infra
207 passed in 11.13s
```

## Scope Notes
- `ClaimRole` is unchanged; no `override` role was added.
- `contradiction_scan` is unchanged.
- No live MCU report was re-rendered.
- `demo/mcu_errata/knowledge/**` was not edited by this slice.
