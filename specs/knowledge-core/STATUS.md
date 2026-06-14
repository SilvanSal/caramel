# STATUS — knowledge-core (P1–P3 MVP core complete)

_Derived view, regenerated 2026-06-14. Do not edit by hand — regenerated from slice-plans +
latest handoffs._

## Where we are right now

**The P1–P3 deterministic MVP core is complete.** All five commands work end-to-end, offline, with
no LLM in the loop, and **105/105 tests pass**:

- `caramel validate <finding>` — Tier-1 schema/confidence/entailment/atomicity/hash/non-vacuity.
- `caramel gate verify <finding>` — the `verified`-eligibility checklist (computed, not prompted).
- `caramel route --slice <manifest>` — dependency-closure routing (generative / invariant / flagged).
- `caramel propagate` — JTMS dirty propagation (no `verified` survives a retracted justification).
- `caramel gate cite-or-flag --manifest <m>` — block uncited/dirty domain-critical code + verdict file.

## Phases

| Phase | Capability | State |
|---|---|---|
| **P1** | schema + Tier-1 validator + `verified` gate (7 slices) | ✅ complete |
| **P2** | closure router + JTMS staleness (3 slices) | ✅ complete |
| **P3** | cite-or-flag gate (2 slices) | ✅ complete |
| **P4** | Tier-3 semantic judges (BYOK/Ollama proposers) | ⬜ optional/later |

## Health

- Tests: **105/105 green** (P1 75 + P2 19 + P3 11). Every eval criterion for US-01..US-06 satisfied.
- Deterministic + offline: `validate` < 2 s / 1000; `route`/`propagate` < 1 s / 1000; zero
  network/LLM (no-socket assertions). All golden cases G-01..G-13 locked (R-01).
- Reviews: all slices PASS (P1: 7, P2: 3, P3: 2); 0 block verdicts.

## Next (per TODO.md / MVP-VIABILITY.md)

1. **MVP-VIABILITY proof** — criterion #1 ("deterministic core is trustworthy") is now satisfiable
   from a clean checkout (tests/goldens/perf/no-network all green). Criteria #2–#4 (one hard-domain
   trap end-to-end, same-agent before/after, baseline comparison) require the **demo corpus**.
2. **Five-minute demo corpus** (TODO §4): one trap, 3–5 local source excerpts, 3–8 atomic findings,
   wrong vs corrected implementation, an invariant that fails on the wrong version, one difficult
   source escalated to `review_required`.
3. P4 (Tier-3 BYOK judges) remains optional — the deterministic core stands without it.

Carried (non-blocking): reciprocal-contradiction one-sided dirtying; `compute_dirty` O(n²) fixpoint;
cite-or-flag blocked>flagged precedence; prose conjunctions → P4; G-04 expert bound TBD.
