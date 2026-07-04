# Step Spec: P3-S03 — slice bindings (scope quarantine), coverage honesty, procedure claims

_Phase P3 · Rigor: high · 2026-07-04 · Origin: v4 Prose Showdown pilot findings (demo/prose_showdown_pilot/gaalas_21/experiment/results.md)_

## Why (pilot evidence)

The gaalas_21 counted run proved three gaps with real runs:
1. A packet of individually-verified claims misled when a true-but-wrong-scope claim was routed
   beside the right one; subjects cited routed claims and still assembled wrong code. Citation of a
   verified claim is NOT warrant unless the claim is bound to the slice (out-of-scope citation would
   have PASSED today's gate).
2. Nothing records whether the routed set fully determines the implementation; subjects silently
   invented the missing assembly step despite packet instructions ("surface an assumption").
3. Declarative claim roles cannot express ordered assembly (the thing that separated the winning
   expert background from every failing arm).

## Outcome

- Slice manifests may carry `bindings:` (per finding: `applies` | `adjacent` + reason + proposer)
  and `coverage: complete|incomplete|unassessed` (+ `coverage_note`). Bindings adjudicate
  claim-to-slice applicability; `adjacent` findings are quarantined by `route` (surfaced in a new
  `adjacent` list, never in generative/invariant). Manifests without bindings route exactly as
  before and are marked `binding_status: unadjudicated`.
- `caramel gate cite-or-flag` blocks a citing relation to a quarantined (`adjacent`) finding with
  status `out_of_scope`, and — when the slice declares `coverage: incomplete` — blocks any symbol
  that cites without also flagging an assumption (`coverage_assumption_missing`).
- `claim_role: procedure` exists: a finding whose `steps:` (ordered, each step optionally citing
  finding ids) express assembly order. Steps' cited ids join the routing closure; procedures route
  in the generative set. Level-1: procedure requires non-empty steps with strictly ascending order.

## Eval

- E-08.1 `test_route_quarantines_adjacent_binding` — verified finding bound `adjacent` lands in
  `result.adjacent`, not generative/invariant; reason preserved.
- E-08.2 `test_route_without_bindings_unchanged` — no-bindings manifest: identical routed sets to
  pre-slice behavior; `binding_status == "unadjudicated"`.
- E-08.3 `test_citegate_blocks_out_of_scope_citation` — implements-link to an adjacent-bound
  verified finding -> symbol status `out_of_scope`, gate fails.
- E-08.4 `test_citegate_coverage_incomplete_requires_assumption` — coverage incomplete + cited-only
  symbol -> `coverage_assumption_missing`, fail; cited+assumption -> flagged-pass.
- E-08.5 `test_procedure_claim_requires_steps` — procedure without steps rejected; non-ascending
  order rejected.
- E-08.6 `test_procedure_steps_join_closure` — routing a procedure seed pulls step-cited findings
  into the closure; procedure routes as generative.
- E-08.7 determinism — all new outputs sorted; byte-identical for identical inputs.

## Design

- `model.py`: `ClaimRole.procedure`; `ProcedureStep{order:int, text:str, cites:list[str]}`;
  `Finding.steps: list[ProcedureStep]`; Level-1 rule (procedure ⇒ steps non-empty, ascending);
  `BindingKind{applies,adjacent}`, `SliceBinding{id, binding, reason, proposed_by}`,
  `CoverageEnum{complete,incomplete,unassessed}`, `SliceManifest{slice, seeds, bindings, coverage,
  coverage_note}`.
- `route.py`: `load_manifest -> SliceManifest` (decisive change, all callers updated — no dual
  API); `RouteResult += adjacent: list[str], binding_status: str, coverage: str, coverage_note`;
  closure follows `step_cites` edges; quarantine applied after closure/dirty logic (dirty wins over
  adjacent for reporting).
- `citegate.py`: `check_cite_or_flag(symbols, findings, dirty, adjacent=frozenset(),
  coverage="unassessed")`; citing relation to adjacent finding -> `out_of_scope` (blocking);
  coverage-incomplete rule per E-08.4; verdict file carries the two new statuses.
- `cli.py`: route/gate commands surface adjacent + coverage; gate exit codes unchanged semantics
  (fail on any blocking status).

## Scope guards

- Bindings are DECLARED adjudications (human- or selector-proposed, recorded in the manifest).
  This slice implements enforcement only — no semantic scanner, no LLM in the deterministic path
  (Tier-1 stays offline/zero-LLM). The selector that proposes bindings lives outside core (demo
  layer for now; product ingestion later).
- No new node types (ontology cap respected: procedure is a claim_role on `finding`, not a type).
- Old manifests remain valid; absence of bindings/coverage is explicit `unadjudicated`/`unassessed`,
  never silently "complete".
