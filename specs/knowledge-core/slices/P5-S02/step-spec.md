# Step Spec: P5-S02 — scope-aware routing + packet applicability

_Phase P5 · Rigor: standard · 2026-07-05_

## Outcome
`route`/`packet`/`caramel route`/`caramel packet` accept an optional **task scope** — device
family, silicon revision, as-of date. A verified finding whose `scope`/validity **excludes** the
task is mechanically quarantined into a new `scope_excluded` set with a rendered reason
("scope silicon_revisions ['A']; task targets rev 'B'"); the packet renders an OUT-OF-SCOPE
section and tags each in-scope claim that carries a scope with an applicability line. A finding
**without** `scope`/validity routes exactly as today — a no-scope corpus renders a **byte-identical**
packet to pre-S02 (regression lock). Deterministic, offline.

## Exclusion rule (`scope.py::scope_exclusion_reason`, pure)
Given a `TaskScope(device_family?, silicon_revision?, as_of?)` and a finding, return the first
matching exclusion reason or `None`. An empty task scope never excludes; a finding with no
`scope` and no validity is never excluded (no applicability claim ⇒ no silent over-restriction):
1. **device** — task + finding both name a `device_family` and they differ ⇒ excluded.
2. **revision** — task names a `silicon_revision`, finding's `scope.silicon_revisions` is
   non-empty, does not contain `"all"`, and does not contain the task revision ⇒ excluded.
3. **temporal** — task names `as_of` and it falls outside `[valid_from, valid_to)` ⇒ excluded.
   ISO `YYYY-MM-DD` dates, lexical compare; `valid_to` is exclusive.

## Eval
- E-P5-02.1 `test_rev_a_finding_excluded_under_rev_b_task` — rev-A finding quarantined; reason names both.
- E-P5-02.2 `test_rev_b_and_all_and_undated_route_under_rev_b_task` — rev-B, `"all"`, and no-scope route.
- E-P5-02.3 `test_temporal_validity_excludes_out_of_window` — as-of before `valid_from` / on/after `valid_to`.
- E-P5-02.4 `test_device_family_mismatch_excluded`.
- E-P5-02.5 `test_no_task_scope_is_byte_identical_to_pre_s02` — regression lock.
- E-P5-02.6 `test_packet_renders_out_of_scope_section_and_applicability`.
- E-P5-02.7 `test_scope_routing_deterministic`.
- R-01: full existing suite green (route/packet contracts unchanged when no scope given).

## Design — files
- `src/caramel/scope.py` (new): `TaskScope` dataclass (`is_empty`), `scope_exclusion_reason`.
- `src/caramel/route.py`: `route(..., task_scope=None)`; `RouteResult` gains `scope_excluded:
  list[str]`, `scope_reasons: dict[str,str]`, `task_scope: TaskScope | None`. Scope exclusion is
  checked after dirty/adjacent (a dirty or adjacent finding keeps its existing classification).
- `src/caramel/packet.py`: OUT-OF-SCOPE section (rendered iff `scope_excluded`); per-claim
  `applies:` line for in-scope claims carrying a scope (rendered iff a task scope was applied).
- `src/caramel/cli.py`: `--device`, `--revision`, `--as-of` options on `route` + `packet`.
- `tests/test_scope_routing.py`, fixtures under `tests/fixtures/scope_corpus/`.

## Scope guards / deferrals
No gate change (scope quarantine is a routing + packet concern; citegate blocking on scope stays
out of S02). **Deferred (do NOT write `demo/mcu_errata/`):** the plan's live retrofit of `scope:`
onto the original 28 SAME70 findings is a demo-corpus write blocked by the concurrent GRAG-v2
agent — build the capability + fixtures here, defer the live retrofit alongside D1/D2.
