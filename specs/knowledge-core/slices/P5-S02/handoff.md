# Handoff — P5-S02 → P5-S03

_Phase P5 · 2026-07-05 · Rigor: standard_

## Delivered
Scope-aware routing + packet applicability. New `src/caramel/scope.py`: `TaskScope`
(device_family/silicon_revision/as_of, `is_empty`) + `scope_exclusion_reason(finding, task)` —
pure first-match-wins (device → revision → temporal `[valid_from, valid_to)`). `route(...,
task_scope=None)` quarantines excluded verified findings into `RouteResult.scope_excluded` +
`scope_reasons` (checked **after** dirty/adjacent). `render_packet` renders an OUT-OF-SCOPE section
and a per-claim `applies:` line — both gated so a **no-scope corpus is byte-identical to pre-S02**.
CLI `--device/--revision/--as-of` on `route` + `packet`.

**154/154 green** (144 + 10). Deterministic, offline. Reviews PASS.

## Deferred (not done — do NOT write demo/mcu_errata/)
- **Live `scope:` retrofit of the original 28 SAME70 findings.** This is a demo-corpus write,
  blocked by the concurrent GRAG-v2 re-screen agent. The routing capability + fixtures are done;
  the live retrofit rides with D1/D2 once that agent finishes. Mechanical, source-grounded, no
  claim-text changes when it happens.

## For P5-S03 (gap loop driver — max rigor)
- `caramel gaps run` drives route → `render_gap_spec` (`--gaps-out`, already in `packet.py`) →
  wait for resolution artifacts (claim/source `.md` files dropped by an external rung) → gate →
  re-route, to a fixpoint (no new claims AND no new gaps) or a budget cap.
- **Loop state is a git-versioned file** (constitution #1) — no DB, no in-memory-only state.
- Termination record must distinguish `fixpoint` from `budget_exhausted`; unresolved gaps land in
  an `ask_expert` queue file carrying the gap-spec `question` verbatim (feeds S04).
- **Core stays deterministic/offline:** the driver only *detects* new artifacts, gates them, and
  re-routes. The resolution rungs (re-read, ask_expert, research) are external processes that drop
  files — the driver never calls an LLM. Honesty rule: the record says "no new findings emerged",
  never "complete" (fixpoint ≠ coverage; `gap-filling.md §Loop termination`).
- **A resolution claim that fails the gate must NOT count as progress** — otherwise a bad draft
  loops forever. Test: (a) resolvable gap → fixpoint in 2 iters, (b) unresolvable → budget
  exhausted + queued, (c) gate-failing draft → no progress.
- Reuse: `route`, `compute_dirty`, `gap_spec`/`render_gap_spec`, `verify_eligibility`, `validate`.

## Carried advisory (from S01)
- Reliability cap is scoped to direct `supported_by`; synthesis transitive weakness via the
  synthesis floor + parent caps.

## Next: P5-S03 — gap loop driver (max).
