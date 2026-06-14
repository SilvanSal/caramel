# Handoff — Slice S07 → end-of-feature (Phase P1 complete)

_Stage 09 · 2026-06-14 · feature knowledge-core, Phase P1 · Rigor: standard_

## What S07 delivered

The final P1 integration slice — **no new validator/gate logic**, pure composition + locking:

- **`--sources-dir`** option on `caramel validate` and `caramel gate verify` (default
  `knowledge/sources`).
- **E-01.1** exit-code contract: `validate` exits non-zero with the machine-readable error list on
  any Tier-1 failure, zero when clean (and zero for a valid-but-not-yet-eligible draft).
- **Golden corpus** (`tests/test_golden.py`): G-01 (hash-match pass + eligible + medium), G-02
  (`excerpt_hash_mismatch`), G-03 (`split-required`), G-05 (`invariant_non_vacuity_missing`), G-08
  (`confidence_not_derivable`) as integration tests, plus **R-01** stability lock (parametrized,
  determinism asserted).
- **Performance/no-network budget** (`tests/test_perf.py`): 1000 findings validated well under 2 s;
  no-socket assertion over the Tier-1 path.

**75/75 tests pass.** `cli.py` is the only source file touched (the option); everything else is
tests + a fixture.

## Phase P1 — COMPLETE

All seven P1 slices are shipped and every P1 eval criterion is green:

| Slice | Capability | Eval |
|---|---|---|
| S01 | full FINDINGS-SPEC v0.2 schema + Level-1 rules | E-01.8, E-02.1(partial), E-02.4(partial) |
| S02 | deterministic confidence derivation | E-04.1–.4, E-02.4, G-08 |
| S03 | entailment-verdict eligibility + status inference | E-01.2/.3/.6/.9, E-02.2 |
| S04 | atomicity (`split-required`) | E-01.5, G-03 |
| S05 | excerpt_sha256 floor + difficult-source metadata | E-01.4, E-01.10, G-01, G-02, G-13 |
| S06 | non-vacuity + verified-eligibility gate | E-01.7, E-01.11, E-02.1, E-02.3, G-05 |
| S07 | CLI wiring + golden corpus + perf budget | E-01.1, R-01, performance budget |

The Tier-1 deterministic validator + the `verified`-eligibility gate are real, offline,
byte-reproducible, and prompt-free. `caramel validate` and `caramel gate verify` work end-to-end.

## What is intentionally NOT in P1 (for the next phase)

- **Tier-2 (P2):** JTMS closure routing + dirty propagation (US-03/US-05); golden cases G-06, G-07,
  G-09, G-12, G-13(routing half).
- **Tier-3 (P3/P4):** semantic judges (passage→claim, synthesis→derivation, contradiction,
  atomicity), cite-or-flag gate (US-06/US-07); G-10, G-11; prose-conjunction atomicity.
- **G-04** tobramycin live-mutant bound — needs expert confirmation of the V2 < 50 L threshold.

## Carried notes (post-P1 / next phase)

1. **Single-pass efficiency:** the gate's `structurally_invalid` roll-up recomputes
   atomicity/confidence/excerpt, and S05 double-loads each source. Budget is met today with large
   headroom; fold into one pass if a future corpus needs it.
2. **Timing test:** `test_validate_corpus_under_budget` uses a wall-clock bound; move to
   `pytest-benchmark` if it ever flakes.
3. **Gate status boundary:** eligibility ignores current `status`; conventions pass item 3
   vacuously. Fine for P1; revisit if conventions route through `verified`.
4. **Prose conjunctions** → Tier-3 atomicity judge (P4).
5. **G-04 bound** is TBD pending expert input (P2 routing tests).

## Next: Stage 10 (Pipeline Critic) + telemetry, then the iteration loop

This was the last slice of Phase P1, so the orchestrator now runs **Stage 10** (pipeline critique
→ `PIPELINE_IMPROVEMENT_CRITIQUE/...`) and the telemetry flow with the operator, then enters the
**iteration loop**. If the operator wants to build Phase P2 (Tier-2 routing), re-run the
Phase-Planner / Slice-Planner for that phase.

## Files touched (SHAs)

`26e7c31`→`cc77b25` (`--sources-dir`) · `b7be564` (golden + R-01) · `8c2326f` (perf) · docs. Full
list: `touched-files.txt`.
