# Knowledge: P2-S01 — corpus graph + closure router

_Phase P2 · Rigor: standard · 2026-06-14_

## Build on (P1, all real)

- `model.py::Finding` — `id`, `status` (`StatusEnum`: draft/verified/disputed/superseded/retired),
  `claim_role` (generative/invariant/constraint), `kind`, edge fields: `derived_from: list[str]`,
  `supported_by: list[SupportedBy]` (→source id), `constrains: list[str]`, `contradicts:
  list[ContradictsEdge]`, `supersedes: str|None`, `implemented_by: list[ImplementedBy]`.
- `networkx` (MultiDiGraph) is the graph lib. `frontmatter` (SafeLoader) for loading files.
- Construct test findings as `kind="convention"` to avoid Level-1 supported_by/derived_from
  obligations (conventions have no cross-field constraints); synthesis needs non-empty derived_from.

## Semantics (design §Tier-2, US-03)

- **Closure:** from seed finding ids, follow out-edges (`derived_from`/`supported_by`/`constrains`)
  transitively; collect reachable **finding** nodes (sources/refs are leaves).
- **Routable:** `status == verified` and not dirty. P2-S01 treats non-`verified` as the only
  exclusion (transitive `dirty` is P2-S02). Routable findings split by `claim_role`: generative →
  `generative`; invariant/constraint → `invariant`. Non-routable → `flagged` (never dropped).
- **Determinism (E-03.4):** sort every output list; traversal order must not change the result.

## Gotchas

- Edge direction: `F-syn derived_from F-gen` ⇒ edge `F-syn → F-gen` (dependant → dependency).
  Closure follows out-edges from seeds.
- A `derived_from`/`contradicts`/`supersedes` target id that isn't in the corpus still gets a
  placeholder node (typed `missing`) so traversal doesn't KeyError; it is not a routable finding.
- Offline only; ASCII. `dirty` is **derived**, never a stored/mutated field (non-negotiable #1).

## Tests

`tests/test_route.py` — in-memory corpus (verified generative, verified invariant, draft,
synthesis-of-both); assert closure, generative/invariant split, draft flagged, determinism over
shuffled input. CLI test loads a manifest + findings dir.

## See also
- `specs/knowledge-core/design.md` §"Tier 2"; eval E-03.x; `slice-plan-P2.md` P2-S01.
