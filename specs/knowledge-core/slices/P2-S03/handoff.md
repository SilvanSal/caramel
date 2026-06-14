# Handoff — P2-S03 → end-of-phase (P2 COMPLETE)

_Stage 09 · 2026-06-14 · Phase P2 · standard_

## Delivered
P2 golden corpus (G-04/06/07/09/12/13) + route/propagate <1 s/1000 perf + R-01 lock. Wired the
`compute_dirty(sources_dir=)` broken-evidence hook (G-13: stale evidence not routable) and made the
`route` CLI compute+apply the dirty set (+`--sources-dir`). **94/94 green.**

## Phase P2 — COMPLETE
- P2-S01 closure router (E-03.1-4) · P2-S02 JTMS propagation (E-05.1-6) · P2-S03 golden + perf + R-01.
- `caramel route --slice <manifest>` and `caramel propagate` work end-to-end; deterministic, offline.
- Every P2 eval criterion green; P1 (R-01) unchanged.

## For P3 (cite-or-flag, US-06)
- `caramel gate cite-or-flag <diff-or-paths>`: block where a declared domain-critical symbol has
  neither an `implemented_by` link to a `verified` finding nor a flagged assumption (E-06.1).
- An `implements`/`implemented_by` edge to a **dirty/disputed** finding is gate-blocking (E-06.2) —
  reuse `compute_dirty` from P2 to know if the implementing finding is dirty.
- `honor_verdict` is review-assist only, never a hard block (E-06.3). Deterministic verdict file
  (E-06.4). Domain-critical symbols come only from manifest/annotation/touched-refs (E-06.5) — no
  hidden semantic scanner. Golden G-10 (uncited block), G-11 (honor_verdict surfaced, no block).
- `Finding.implemented_by[]` (path/symbol/relation/honor_verdict) already typed (S01).

## Advisories carried
- E-05.3 reciprocal contradiction now handled in golden via mutual edges; `compute_dirty` still only
  dirties the *declaring* finding for a one-sided edge — fine, documented.
- `compute_dirty` O(n^2) fixpoint — worklist optimization if a deep corpus ever stresses <1 s.

## Next: P3 — cite-or-flag gate (new slice plan).
