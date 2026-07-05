# Handoff — P5-S03 → P5-S04

_Phase P5 · 2026-07-05 · Rigor: max_

## Delivered
Gap-loop fixpoint driver. New `src/caramel/gaploop.py`: `run_gap_loop(findings_dir, sources_dir,
manifest_path, *, budget, task_scope=None, resolver=None) -> GapLoopResult`. Reloads manifest +
corpus every iteration, unions Tier-1-`validate`-failing verified findings into `dirty`
(`_gate_blocked` — a bad draft can never be progress), routes, emits `gap_spec`, and terminates at
`fixpoint` (no open gaps) or `budget_exhausted` (gaps remain at the cap, or a between-iteration
stalemate). `write_loop_state` (git-versionable JSON) + `write_ask_expert_queue` (verbatim gap
questions). CLI `caramel gaps run --slice --findings-dir [--sources-dir] --out [--budget]`
(exit 0 fixpoint / 1 unresolved).

**162/162 green** (154 + 8). Deterministic, offline (socket trap held over the whole loop).
Reviews PASS. The `resolver` is the only side-effect boundary — default no-op; S05 passes itself as
the resolver from the protocol layer.

## For P5-S04 (ask_expert capture — standard)
- The queue file `run_gap_loop` writes (`ask-expert-queue.json`, `{slice, queue:[{kind, question,
  resolution_options}]}`) is the S04 input. S04 renders each `question` as a plain-language prompt
  to the user.
- The **answer** is captured once as (a) a Source of tier `expert_attestation`
  (`ReliabilityTier.expert_attestation`, already in the S01 schema — record who/when in
  `citation`/`retrieved_at`) + (b) a draft claim citing it, `claim_role: procedure` when the gap is
  an assembly/ordering rule (F-ga21-047 is the template — see
  `demo/prose_showdown_pilot/gaalas_21_v3/findings/`). The claim passes the normal gate and
  re-routes on the next `gaps run` pass.
- **Provenance check (the eval):** the routed claim's evidence must resolve to the expert-attestation
  Source, not bare model text. `expert_attestation` caps confidence at `medium` (S01) — correct: an
  attestation is not primary documentation.
- One command or a documented protocol step; **no new infrastructure** beyond S01's schema + S03's
  queue. Likely shape: `caramel gaps answer --queue <q.json> --index N --answer "…" --out
  knowledge/…` writing the Source + draft claim files, then the operator re-runs `gaps run`.
- Keep it offline/deterministic (writing files from a supplied answer string is not an LLM call).

## Carried advisories
- (S03) stalemate labels `budget_exhausted`; a `stalled` reason could be added later.
  **RESOLVED (D-phase W0, 07-05):** added `TERMINATION_STALLED` — the between-iteration stalemate
  now reports `stalled` ("no in-process progress possible; gaps remain — escalate to ask_expert")
  and only a real budget-cap hit reports `budget_exhausted`. See `E-P5-03.8`.
- (S01) reliability cap scoped to direct sources.

## Next: P5-S04 — ask_expert capture path (standard).
