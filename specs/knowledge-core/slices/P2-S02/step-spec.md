# Step Spec: P2-S02 — JTMS dirty propagation + cycle + synthesis floor

_Phase P2 · Rigor: max · 2026-06-14_

## User-visible outcome

`caramel propagate <findings-dir>` deterministically marks every transitive dependent **dirty**
when a justification is retracted — a `disputed`/`superseded` finding, a `source: integrity: red`,
or a `confirmed` `contradicts` edge — so **no `verified` finding survives a retracted
justification** and `route` then drops the dirtied findings into `flagged`. Also: a cycle in
`derived_from`/`supersedes` fails with `dependency_cycle`, and `confidence(synthesis)` must be
`≤ min(parent confidences)`.

## Eval

- **E-05.1** `test_retraction_dirties_transitive_dependents` — disputed/superseded dirties dependents.
- **E-05.2** `test_red_integrity_dirties_supported_findings` — red source dirties findings supported_by it.
- **E-05.3** `test_confirmed_contradiction_blocks_gate` — confirmed contradicts ⇒ dirty/blocked.
- **E-05.4** `test_synthesis_confidence_floor` — confidence(synthesis) ≤ min(parents).
- **E-05.5** `test_dependency_cycle_rejected` — cycle in derived_from/supersedes ⇒ `dependency_cycle`.
- **E-05.6** `test_no_verified_survives_retracted_justification` — route excludes dirtied verified findings.

## Design — `src/caramel/propagate.py`

- `load_sources(sources_dir) -> dict[str, Source]` — frontmatter-load `S-*.md`.
- `compute_dirty(findings, sources) -> set[str]`:
  - **direct retraction:** status ∈ {disputed, superseded}; any `supported_by` source has
    `integrity: red`; any `contradicts` edge `status: confirmed`.
  - **propagate (fixpoint):** any finding with a `derived_from` parent in `dirty` becomes dirty,
    iterated to a fixpoint (transitive; E-05.1/E-05.6). Derived, never a stored field.
- `detect_cycles(findings) -> list[str]` — build a DiGraph of `derived_from` + `supersedes` edges;
  return the ids in any cycle (E-05.5). Error code `dependency_cycle`.
- `check_synthesis_floor(findings) -> list[str]` — for each `kind: synthesis` finding with a stored
  `confidence`, require it ≤ `min` of its `derived_from` parents' confidence
  (`contested<low<medium<high`); else `synthesis_confidence_floor_violation` (E-05.4).
- Wire dirty into `route`: `route(graph, seeds, dirty=set())` — a finding in `dirty` → `flagged`.

CLI: `caramel propagate --findings-dir DIR [--sources-dir DIR]` → prints the dirty set + any cycle
/ floor violations; exit non-zero if cycles/violations found.

## Sub-tasks (TDD, max — separate RED/GREEN)

1. **compute_dirty** (E-05.1/.2/.3/.6) — in-memory corpus; direct + transitive.
2. **detect_cycles + check_synthesis_floor** (E-05.5/.4).
3. **route dirty integration** (E-05.6 via route) + `propagate` CLI.

## Files
`src/caramel/propagate.py` (new), `src/caramel/route.py` (dirty param), `src/caramel/cli.py`
(`propagate`), `tests/test_propagate.py` (new), `tests/test_route.py` (dirty case).

## Scope guards
No Tier-3, no LLM, offline, deterministic (sorted). `dirty` is computed, not stored (non-neg #1).
Golden cases + perf → P2-S03.
