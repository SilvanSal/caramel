# F0 — SciCode hard-tier flagship

Pre-registered three-arm test: vanilla vs task-blind current-Caramel packet vs SciCode expert
background, N=5, independent `test_data.h5` gold, + reasoning-bound controls. Run 2026-07-07.

**Result: honest null (reading (c)).** Packet 0/5 on all three headline problems; background 5/5 on
all three; controls no lift. Cause is convention-selection, not delivery — see the reports.

## Read in this order
- `PUBLIC-REPORT.md` — standalone outreach credential (skeptical-engineer audience).
- `RUNBOOK.md` — full internal log: study, substitutions, per-problem build, results, diagnosis.
- `../EXPERIMENT-INSIGHTS.md` §2026-07-07 — internal decision-relevant summary.
- `preflight/PREFLIGHT.md` — env + loader (137/137) + scorer-reproduction gate.

## Layout
- `infra/` — reusable pipeline: `harness.py` (gold/prompt/score, reuses `../scicode_screen`),
  `build_extract.py` (task-blind extraction), `build_findings.py` (deterministic findings+manifest),
  `build_apply.py` (apply-pass render), `validate_grounding.py` (+ `test_validate_grounding.py`, 9
  tests), `recall_backstop.py`, `run_counted.py` (freeze/run/collect).
- `<problem>/` — `sources/` (public corpus), `findings/` (extracted + `extraction-raw.yaml`),
  `sources_annotated/`, `manifests/`, `experiment/packet.md` (+ `*-apply-debug/recipe.json`,
  backstop records).
- `experiment/` — `predictions.json` (pre-registration), `freeze.lock`, `results.json`,
  `runs/<problem>/<arm>/run-<i>/` (raw per-run prompt, response, output.py, score).

## Reproduce
```
.venv/Scripts/python demo/scicode_flagship/preflight/rescore_check.py     # scorer reproduction
.venv/Scripts/python demo/scicode_flagship/infra/run_counted.py collect   # re-aggregate results
.venv/Scripts/python -m pytest demo/scicode_flagship/infra/test_validate_grounding.py
```
Rebuilding a packet or re-running arms needs `DEEPSEEK_API_KEY` in `.env` and re-hits the API.
