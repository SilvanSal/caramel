# Step Spec: Slice P2-S01 — corpus graph + dependency-closure router

_Feature: knowledge-core · Phase P2 · Slice P2-S01 · Created: 2026-06-14 · Rigor: standard_

## User-visible outcome

`caramel route --slice <manifest>` loads a corpus of finding files, builds the typed justification
graph, and returns the transitive closure over `derived_from`/`supported_by`/`constrains` from the
manifest's seed ids — split into a **generative** set and an **invariant/constraint** set, with
non-`verified` findings excluded from the routed sets and surfaced in a `flagged` list (never
dropped). Identical inputs → byte-identical output.

## Eval criteria

- **E-03.1** `test_route_returns_transitive_closure` — closure over derived_from/supported_by/constrains from seeds.
- **E-03.2** `test_route_excludes_unverified_and_dirty_surfaces_flagged` — non-verified/dirty excluded, surfaced in flagged.
- **E-03.3** `test_route_separates_generative_and_invariant_sets` — generative vs invariant/constraint as distinct sets.
- **E-03.4** `test_route_output_is_deterministic` — identical inputs → byte-identical (sorted) output.

## Design

New module `src/caramel/route.py`:

- `load_corpus(findings_dir) -> dict[str, Finding]` — frontmatter-load every `*.md`, build `Finding`s, key by id. Local read only.
- `build_corpus_graph(findings) -> nx.MultiDiGraph` — node per finding (`type="finding"`, `finding=obj`) and per referenced source id (`type="source"`); typed edges: `derived_from` (finding→finding), `supported_by` (finding→source), `constrains` (finding→ref), `contradicts`, `supersedes`, `implements`. (Edges to ids not present as finding nodes still get a placeholder node typed by relation.)
- `route(graph, seeds) -> RouteResult` — reachable finding nodes from `seeds` over out-edges; each routable (`status == verified`, not dirty) finding → `generative` (claim_role generative) or `invariant` (invariant/constraint); non-routable → `flagged`. All three lists **sorted** (determinism). `RouteResult(generative, invariant, flagged)` dataclass.
- Manifest: a markdown file with frontmatter `seeds: [F-a, ...]` (+ optional `affected_node_types`). `load_manifest(path) -> list[str]`.

Note: full transitive **dirty** propagation is P2-S02. Here "dirty" is the immediate status check (non-`verified` ⇒ flagged), which already satisfies E-03.2; transitive retraction comes next slice.

CLI: `caramel route --slice <manifest> [--findings-dir DIR] [--sources-dir DIR]` → prints the three sorted sets; exit 0.

## Sub-tasks (TDD)

1. **T1 (RED→GREEN)** `tests/test_route.py`: build a small in-memory corpus (verified generative, verified invariant, a draft, a synthesis derived_from a verified parent); assert `route` returns the closure, splits generative/invariant, flags the draft, and is deterministic across shuffled inputs. → implement `build_corpus_graph` + `route` + `RouteResult`.
2. **T2 (RED→GREEN)** corpus + manifest loading from disk + the `route` CLI command (CliRunner test).

## Files

- `src/caramel/route.py` (new), `src/caramel/cli.py` (add `route`), `tests/test_route.py` (new),
  `tests/fixtures/manifests/` + a couple of finding fixtures if needed for the CLI test.

## Scope guards

- No transitive dirty propagation (P2-S02), no `propagate` command (P2-S02). No new validator
  logic. Offline, deterministic, sorted outputs. ASCII.

## Done

- E-03.1–.4 tests green; `caramel route --slice` works; full suite green; `test-run.md` +
  `touched-files.txt`.
