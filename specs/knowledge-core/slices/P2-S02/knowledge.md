# Knowledge: P2-S02 — JTMS dirty propagation

_Phase P2 · max · 2026-06-14_

## Build on
- `model.py`: `Finding.status` (StatusEnum), `derived_from: list[str]`, `supported_by[].id`,
  `contradicts[].status` (ContradictionStatus.confirmed), `kind` (synthesis), `confidence`
  (ConfidenceLevel), `supersedes`. `Source.integrity` (SourceIntegrity.red).
- `route.build_corpus_graph`, `route.route` (P2-S01) — extend `route` with a `dirty` set.
- `excerpt._load_source` shows the source-loading pattern; `propagate.load_sources` mirrors it.
- `networkx` for cycle detection (`nx.simple_cycles` on a DiGraph of derived_from+supersedes).

## Semantics (design §Tier-2 dirty propagation)
- **Retraction roots:** status ∈ {disputed, superseded}; supported_by a `red` source; a `confirmed`
  contradicts edge.
- **Propagation:** dirty flows from a retracted finding to everything that depends on it via
  `derived_from` (fixpoint). Edge dir is dependant→dependency, so a finding is dirty if any of its
  `derived_from` ids is dirty.
- **No verified survives** (E-05.6): a verified finding whose justification is retracted becomes
  dirty and is excluded from `route` (→ flagged).
- Confidence order for the synthesis floor (E-05.4): `contested < low < medium < high`.
- Cycle (E-05.5): any cycle over `derived_from`/`supersedes` ⇒ `dependency_cycle`.

## Gotchas
- `dirty` is **derived** each run, never written back to a file (non-negotiable #1).
- Fixpoint loop must terminate (finite corpus; only-add). Sort all outputs (determinism).
- A `derived_from` id not in the corpus is treated as not-dirty (absent ⇒ can't retract), but flag
  separately if needed — for P2-S02 keep it simple: missing parents don't dirty.
- Offline, ASCII.

## See also
design.md §Tier-2; eval E-05.x; `slices/P2-S01/handoff.md` (dirty hook).
