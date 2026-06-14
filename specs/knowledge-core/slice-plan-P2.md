# Slice Plan: knowledge-core P2 — JTMS Propagation + Dependency-Closure Router

_Feature ID: `knowledge-core` · Phase P2 · Created: 2026-06-14_

> Vertical slices only. Scope: P2 (US-03 closure router, US-05 JTMS propagation). Deterministic,
> offline, NetworkX. No LLM. Builds on the P1 schema/validator/gate (all real). 3 slices (M).

## Substrate note

P1's `build_graph(finding)` is a 1-node skeleton. P2 needs a **multi-finding corpus graph** with
typed justification edges. The first slice builds that substrate and delivers the router on top of
it; later slices deepen it with propagation. Edge types from the model: `supported_by` (→source),
`derived_from` (→finding), `implemented_by`/`implements`, `constrains` (→ref), `contradicts`
(→finding), `supersedes` (→finding).

---

## Slices

### P2-S01: Corpus graph + dependency-closure router

- **User-visible outcome:** `caramel route --slice <manifest>` loads a corpus of findings, builds
  the typed justification graph, and returns the **transitive closure** over
  `derived_from`/`supported_by`/`constrains` from the manifest's seed ids — split into a
  **generative** set and an **invariant/constraint** set, with non-`verified`/`dirty` findings
  excluded from the routed sets and surfaced in a `flagged` list (never silently dropped). Output is
  byte-identical for identical inputs.
- **Eval:** E-03.1, E-03.2, E-03.3, E-03.4
- **Rigor:** standard — deterministic graph traversal over validated schema; the determinism
  guarantee (E-03.4) is the one correctness-critical property (sort outputs).
- **Deps:** P1. **Risk:** the manifest contract (seed ids + affected node types) must be honored
  without changing P1 artifacts (intake Q10=B). Define a minimal manifest shape in this slice.

### P2-S02: JTMS dirty propagation + cycle + synthesis floor

- **User-visible outcome:** `caramel propagate <corpus>` deterministically marks every transitive
  dependent **dirty** when a justification is retracted — a `disputed`/`superseded` finding, a
  `source: integrity: red`, or a `confirmed` `contradicts` edge — so that **no `verified` finding
  survives a retracted justification** and `route` then excludes the dirtied findings. Also:
  `confidence(synthesis) ≤ min(parent confidences)` is enforced, and a cycle in
  `derived_from`/`supersedes` fails validation (`dependency_cycle`).
- **Eval:** E-05.1, E-05.2, E-05.3, E-05.4, E-05.5, E-05.6
- **Rigor:** max — propagation/retraction is the JTMS correctness path; a missed dependent leaves a
  `verified` finding standing on retracted evidence. Adversarial review.
- **Deps:** P1, P2-S01.

### P2-S03: golden corpus + performance budget + R-01

- **User-visible outcome:** the P2 golden cases (G-04 non-vacuity routing/invariant set, G-06 JTMS
  retraction dirties synthesis, G-07 confirmed-contradiction gate-block, G-09 dual-set routing,
  G-12 flagged exclusion, G-13 stale-evidence not routable) pass as integration tests; `route` and
  `propagate` over a synthetic 1000-finding corpus each complete in < 1 s with zero network/LLM; and
  the P1 golden cases (G-01/02/03/05/08) remain deterministically unchanged (R-01).
- **Eval:** G-04, G-06, G-07, G-09, G-12, G-13, perf budget, R-01
- **Rigor:** standard — integration glue + fixtures + assertions; no new logic.
- **Deps:** P1, P2-S01, P2-S02.

---

## Coverage check

| Eval | Slice | Eval | Slice |
|---|---|---|---|
| E-03.1 | P2-S01 | E-05.2 | P2-S02 |
| E-03.2 | P2-S01 | E-05.3 | P2-S02 |
| E-03.3 | P2-S01 | E-05.4 | P2-S02 |
| E-03.4 | P2-S01 | E-05.5 | P2-S02 |
| E-05.1 | P2-S02 | E-05.6 | P2-S02 |
| G-04/06/07/09/12/13 | P2-S03 | perf + R-01 | P2-S03 |

No P2 criterion uncovered. (G-08 et al. stay P1; G-10/11 are P3; P4 judges out.)

## Risks

- **Manifest shape underspecified.** P2-S01 must define the minimal slice-manifest (seed ids +
  affected node types) — keep it a small markdown/YAML/JSON contract; do not modify P1 artifacts.
- **dirty as derived state, not stored.** Per non-negotiable #1 (state in files) and the design,
  `dirty` is computed at route/propagate time from status/integrity/contradiction facts, not a
  mutated field — keep it a derived in-memory marker so a fresh run reproduces it.
- **Determinism:** all set outputs must be sorted; traversal order must not affect results.

## Links
- Design: `specs/knowledge-core/design.md` §"Tier 2"
- Eval: `specs/knowledge-core/eval-spec.md` E-03.x, E-05.x, golden G-04/06/07/09/12/13
- Phase plan: `specs/knowledge-core/phase-plan.md` §P2
