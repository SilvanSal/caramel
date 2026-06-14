# Handoff — P2-S02 → P2-S03

_Stage 09 · 2026-06-14 · Phase P2 · max_

## Delivered

JTMS dirty propagation (US-05). New `src/caramel/propagate.py`: `load_sources`, `compute_dirty`
(retraction roots: disputed/superseded, red-integrity source, confirmed contradiction → transitive
over `derived_from` to a fixpoint), `detect_cycles` (`dependency_cycle` over derived_from/supersedes),
`check_synthesis_floor` (confidence(synthesis) ≤ min parents). `route(dirty=)` excludes dirtied
findings → flagged. `caramel propagate` CLI (exit 1 on cycle/floor). **87/87 green** (E-05.1–.6).

## For P2-S03 (golden corpus + perf + R-01 — final P2 slice, standard)

- **Golden cases:** G-04 (non-vacuity invariant routed to invariant set), G-06 (JTMS retraction
  dirties a synthesis → drops from route), G-07 (confirmed-contradiction gate-block + both flagged),
  G-09 (dual-set routing partition `{generative, invariant, flagged:[]}`), G-12 (dirty/non-verified
  excluded but present in flagged), G-13 (stale-evidence finding not routable — combine S05
  missing_local_evidence with routing exclusion). Build fixtures under `tests/fixtures/corpus/` or
  in-memory.
- **Perf:** `route` and `propagate` over 1000 synthetic findings each < 1 s; zero network/LLM
  (no-socket). `compute_dirty` is O(n²) worst-case — measure; if it stresses the budget, switch to a
  worklist that only re-scans dependents of newly-dirtied nodes.
- **R-01:** P1 golden cases (G-01/02/03/05/08) remain deterministically unchanged — extend
  `tests/test_golden.py` or assert in a P2 golden module.
- Reuse: `compute_dirty` + `build_corpus_graph` + `route(dirty=)`; `load_sources` for integrity.

## Advisories carried
- E-05.3 reciprocal contradiction dirtying (only the declaring finding is dirtied) — refine later.
- `compute_dirty` O(n²) fixpoint — worklist optimization if needed at scale.

## Next: P2-S03 — golden corpus + performance budget + R-01 (standard).
