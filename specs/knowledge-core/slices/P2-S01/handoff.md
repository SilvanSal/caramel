# Handoff — P2-S01 → P2-S02

_Stage 09 · 2026-06-14 · Phase P2 · Rigor: standard_

## Delivered

`caramel route --slice <manifest>` (US-03). New `src/caramel/route.py`:
`load_corpus`/`load_manifest`, `build_corpus_graph` (typed justification graph: derived_from /
supported_by / constrains / contradicts / supersedes / implements), `route(graph, seeds) ->
RouteResult(generative, invariant, flagged)` — transitive closure, claim_role split, non-`verified`
→ flagged, **sorted/deterministic**. CLI `route` command. **81/81 green** (E-03.1–.4).

## For P2-S02 (JTMS propagation — next, max rigor)

- **Wire dirty into routing.** `route.is_routable` currently = `status == verified`. P2-S02 builds
  the **dirty set** (transitive retraction); `route` must then exclude dirty findings into `flagged`
  too. Add a `dirty: set[str]` parameter (or compute it inside `route`) — keep it derived, not a
  stored field (non-negotiable #1).
- **Reuse the graph.** `build_corpus_graph` already has the typed edges propagation needs
  (`derived_from`/`supported_by`/`contradicts`/`supersedes`, + source nodes for integrity:red).
  Source `integrity` isn't in the graph yet — P2-S02 must load sources (reuse `excerpt._load_source`
  or a sources loader) to get `integrity: red`.
- **E-05 set:** disputed/superseded dirties dependents (E-05.1); red-integrity source dirties
  supported findings (E-05.2); confirmed `contradicts` gate-blocking (E-05.3); synthesis confidence
  ≤ min(parents) (E-05.4); cycle in derived_from/supersedes fails (E-05.5, `dependency_cycle`);
  **no verified survives a retracted justification** (E-05.6). New `src/caramel/propagate.py` +
  `caramel propagate` CLI.
- Edge direction is dependant→dependency; to dirty **dependents** of a retracted node, traverse
  **in-edges** (reverse) from the retracted node. `nx` has `g.in_edges(node)`.

## Notes
- Manifest = frontmatter `seeds: [...]` (+ optional `affected_node_types`). Minimal, no P1 artifacts
  changed (intake Q10=B honored).
- `route`/`propagate` perf budget (<1 s/1000) + golden cases G-04/06/07/09/12/13 + R-01 → **P2-S03**.

## Next: P2-S02 — JTMS dirty propagation + cycle + synthesis floor (max).
