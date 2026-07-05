# Step Spec: P5-S03 — gap loop driver (fixpoint, budget-capped)

_Phase P5 · Rigor: max · 2026-07-05_

## Outcome
`caramel gaps run` drives the fixpoint loop from `gap-filling.md §Loop shape`:

    reload manifest + corpus → gate → route → emit gap spec
      → if no gaps: FIXPOINT
      → else if iteration == budget & gaps remain: BUDGET_EXHAUSTED
      → else if corpus unchanged & gaps remain: STALLED (budget left, but no in-process progress
        possible → escalate to ask_expert)
      → else wait-for-resolution-artifacts (external rung drops claim/source/manifest files)
      → re-route

Deterministic and **offline**: the driver only reads files, gates, routes, and re-reads. The
resolution rungs (targeted re-read, ask_expert, research) are **external** — they drop
claim/source/manifest `.md` files between iterations; the driver never calls an LLM. The
per-iteration "wait" is a single injected `resolver` boundary (default no-op) — the same
inject-the-side-effect discipline as the LLM adapter — so the loop logic stays pure over the
filesystem it reads and is fully testable.

**Gate verifies, resolution proposes.** A finding declared `verified` that fails
`verify_eligibility` is added to the dirty set → flagged, never routed → it **cannot count as
progress** (no infinite loop on a bad draft). A coverage gap closes only when a human/rung
re-adjudicates the manifest (binds the new claim, marks coverage) — the driver never self-certifies
that a dropped claim closed a gap.

**Honesty rule:** the termination record says the loop reached a *fixpoint* ("no new findings
emerged") or *exhausted its budget* — never "complete". Fixpoint ≠ coverage (open-world).

## State (files only, constitution #1)
- `<out>/gap-loop-state.json` — git-versionable, deterministic (sorted keys): slice, per-iteration
  `{iteration, routable, gaps}`, termination `{reason, iterations_run}`, `unresolved_gaps`.
- `<out>/ask-expert-queue.json` — every unresolved gap's `{kind, question, resolution_options}`
  verbatim (feeds S04). Empty list on fixpoint.

## Eval
- E-P5-03.1 `test_resolvable_gap_reaches_fixpoint` — resolver drops a gate-passing claim +
  re-adjudicated manifest ⇒ FIXPOINT; queue empty.
- E-P5-03.2 `test_unresolvable_gap_stalls_and_queues` — no-op resolver ⇒ STALLED (corpus never
  changes, budget to spare); the gap's verbatim question lands in the ask_expert queue.
- E-P5-03.3 `test_gate_failing_draft_is_not_progress` — resolver drops a `verified`-status draft
  that fails the gate ⇒ the routable set never grew, gap still queued.
- E-P5-03.4 `test_budget_cap_is_hard` — resolver drops a fresh useless claim each iteration
  (corpus always changing) ⇒ terminates at exactly `budget` iterations, BUDGET_EXHAUSTED.
- E-P5-03.5 `test_no_gaps_is_immediate_fixpoint` — a complete slice ⇒ FIXPOINT at iteration 1.
- E-P5-03.6 `test_loop_state_deterministic_and_offline` — byte-identical state file across runs;
  no socket during the loop.
- E-P5-03.7 `test_cli_gaps_run_round_trip` — `caramel gaps run` writes both artifacts, exit code
  reflects fixpoint (0) vs unresolved (non-zero).
- E-P5-03.8 `test_stalled_is_distinct_from_budget_exhausted` — a large budget with no possible
  progress reports STALLED early (budget unspent), never BUDGET_EXHAUSTED.

## Design — files
- `src/caramel/gaploop.py` (new): `run_gap_loop(findings_dir, sources_dir, manifest_path, *,
  budget, task_scope=None, resolver=None) -> GapLoopResult`; `write_loop_state`,
  `write_ask_expert_queue`; constants `TERMINATION_FIXPOINT`, `TERMINATION_BUDGET_EXHAUSTED`,
  `TERMINATION_STALLED`.
  Reuses `load_corpus`/`load_manifest`/`build_corpus_graph`/`route`/`compute_dirty`/
  `verify_eligibility`/`gap_spec`. No new deps.
- `src/caramel/cli.py`: `caramel gaps run --slice --findings-dir [--sources-dir] --out [--budget]
  [--device/--revision/--as-of]`.
- `tests/test_gaploop.py`.

## Scope guards
No LLM, no network in core. `resolver` is the only injected side-effect and defaults to no-op
(CLI `gaps run` performs bounded passes; external rungs drop files between invocations). No gate
weakening. Budget default small; the cap is hard (E-P5-03.4).
