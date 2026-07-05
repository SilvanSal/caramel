# FINDINGS-SPEC v0.1

> **Status:** baseline schema under revision. This file remains the current concrete
> schema reference, but it is not a final implementation contract. The
> knowledge-validation research round must produce the FINDINGS-SPEC v0.2 delta before
> the Architect hardens validation semantics.
>
> **Current override:** `specs/current-decisions.md` wins if it conflicts with this
> draft.

## v0.3 delta (P5-S01, 2026-07-05) — source reliability + temporal scope

Implemented in `src/caramel/model.py` + `reliability.py`; design in
`specs/knowledge-core/gap-filling.md §Source reliability` / `§Temporal validity`. All fields
optional (backward-compatible with v0.1/v0.2 corpora).

- **`Source.reliability`** — `{tier, corroborated_by[], rationale}`. `tier` is a closed 7-value
  enum (most→least reliable): `primary_vendor`, `standard_body`, `peer_reviewed`,
  `reputable_secondary`, `expert_attestation`, `community`, `uncorroborated`.
- **Confidence cap (validator, `check_reliability`)** — a finding's stored `confidence` may not
  exceed the cap of its weakest directly-cited source (primary/standard/peer-reviewed → `high`;
  weaker → `medium`). Violation → `confidence_exceeds_source_reliability`. A lone
  `community`/`uncorroborated` source with no `corroborated_by` → `review_required` warning.
  "Derive, never self-report" extended from entailment to source quality.
- **`Finding.scope`** — `{device_family, silicon_revisions[], condition}` (piloted on
  F-same70-029..034). Consumed by scope-aware routing (P5-S02).
- **`Finding.valid_from` / `valid_to`** — temporal validity period; as-of-date routing axis
  (P5-S02). Distinct from `supersedes` (a replacement event).
- **`Finding.layout`** (P5-S06; worked-packing fixed P5-S09) — optional structured register layout
  `{register, offset, width, reset, fields:[{name, bits, reset?, target?}]}`. Packet rendering turns
  it into an explicit field table (widths derived from `bits`) instead of prose. A worked packing
  example is rendered **only** from per-field `target` (task-target) values and omitted when no field
  carries one; `reset` values appear only in the field table, never composed into a packed example
  (P5-S09/B-post B1: a reset decomposition anchored the subject on reset values and regressed T1 to
  0/5). Absent `layout` ⇒ prose as before.
- **`Finding.verification`** (P5-S07) — optional `{checked_by, independent}`. `caramel gate verify`
  surfaces a self-check (`independent: false`) as a non-blocking review note
  (`verification_self_checked_only`); eligibility is unchanged. Absent ⇒ no note.

The v0.3 fields (reliability, scope, valid_from/to, layout, verification) are all optional and
consumed by `caramel report` (P5-S08), which renders a deterministic per-slice audit report —
cites, tiers, scope, overrides, and every outstanding warning — from these artifacts, no LLM.

The contract between markdown and the knowledge graph. Frontmatter declares typed nodes and edges; Graphify + Jacquard’s typing pass compile it into `graph/graph.json`. **Get this right and the graph, context routing, UI, and audit all work. Get it wrong and none of them do.**

Hard caps (anti-ontology-maximalism): **6 node types, 6 edge types, 5 provenance kinds.** Evolve only through the stage-10 critique loop with evidence. No OWL/RDF/SHACL.

-----

## Node types (6)

|type        |file location                                 |what it is                                       |
|------------|----------------------------------------------|-------------------------------------------------|
|`finding`   |`knowledge/findings/F-*.md`                   |a domain claim the build may depend on           |
|`source`    |`knowledge/sources/S-*.md`                    |a paper, standard, API doc, dataset              |
|`decision`  |`knowledge/decisions/D-*.md`                  |a choice made by the user at a gate              |
|`assumption`|`knowledge/findings/F-*.md` (kind: assumption)|a belief with no evidence yet, explicitly flagged|
|`artifact`  |code/spec files (annotated, not authored here)|implementation that carries domain meaning       |
|`trap`      |`knowledge/hallucination-traps.md` entries    |a known wrong-pattern to avoid                   |

## Edge types (6)

`supported_by` · `derived_from` · `contradicts` · `implements` · `supersedes` · `constrains`

Directionality note for v0.2:

- `implemented_by`: finding -> artifact/code reference; stored on finding frontmatter.
- `implements`: artifact/code reference -> finding; reverse relation used by code annotations, gates, or graph views.
- `constrains`: finding -> artifact/test/spec reference; especially for invariant/constraint claims that ground tests.
- `supported_by`: finding -> source.
- `derived_from`, `contradicts`, and `supersedes`: finding -> finding.

## Provenance kinds (5)

`evidence` · `synthesis` · `decision` · `assumption` · `convention`

## Status lifecycle

`draft → verified → disputed → superseded` (or `retired`). Status drives propagation: `disputed`/`superseded` marks all transitive dependents **dirty**.

Narrow definition: `verified` means the finding has passed the project's current
evidence/faithfulness gate and may be routed to cite-or-flag code generation. It does
**not** mean expert-certified truth, uncontestedness, or correctness against the world.
The v0.2 research may recommend stronger subfields or labels, but v0.1 keeps this
status vocabulary.

-----

## Finding schema

```yaml
---
id: F-017                          # stable, immutable
type: finding                      # finding | assumption
kind: synthesis                    # evidence | synthesis | decision | assumption | convention
claim: >                           # one declarative sentence, claim-per-file
  Sepsis-onset prediction degrades below AUROC 0.80 when the vitals
  window is under 6 hours.
status: verified                   # draft | verified | disputed | superseded | retired
confidence: high                   # high | medium | contested
                                   # INVARIANT: synthesis confidence <= min(parent confidence)
claim_role: generative             # generative | invariant | constraint (v0.2 candidate)

# --- edges (typed) ---
supported_by:                      # -> source nodes; required when kind == evidence
  - id: S-004
    locator: "§3.2, Table 2"
    excerpt_sha256: "9f2c…"        # hash of the quoted passage; faithfulness-checkable
derived_from: [F-009, F-012]       # -> findings; required when kind == synthesis
contradicts: []                    # -> findings; v0.2 target shape: {id, status, proposed_by}
constrains: []                     # -> artifacts this claim bounds
supersedes: null                   # -> a finding this one replaces

# --- provenance for non-evidence kinds ---
decision_ref: null                 # -> D-* ; required when kind == decision
assumption_risk: null              # free text; required when type == assumption

# --- lifecycle / audit ---
implemented_by: []                 # finding -> code refs; filled by coder, gate-checked
created_at_graph: "git:abc123"     # knowledge-state pin at creation
last_reviewed: "2026-06-10"
---

## Rationale
Human-readable reasoning. For synthesis, explain the inference from parents.

## Open questions
What would move this from `contested` to `high`.
```

## Source schema

```yaml
---
id: S-004
type: source
citation: "Smith et al. (2024), Nature Medicine 30(4)"
doi: "10.1038/s41591-024-xxxxx"
retrieved_at: "2026-06-09"
integrity: green                   # green | yellow | red (retraction/concern flag)
full_text_ingested: true           # claim-level locators require true
---
```

-----

## Required-field rules (Level-1 validation)

- `kind: evidence` ⇒ non-empty `supported_by` with locators.
- `kind: synthesis` ⇒ non-empty `derived_from`.
- `kind: decision` ⇒ `decision_ref` set.
- `type: assumption` ⇒ `assumption_risk` set; `supported_by` must be empty.
- Every `supported_by.id` resolves to a real `source`; every excerpt hash present.
- No cycles in `derived_from`/`supersedes`.

## Propagation rules (Level-2, deterministic NetworkX traversals)

1. synthesis `confidence` ≤ min(parent confidences) — else validation error.
1. status `disputed`/`superseded` ⇒ mark all transitive `derived_from`/`implements` dependents **dirty**.
1. an `artifact` with an `implements` edge to a `disputed` finding ⇒ **gate-blocking**.
1. an `assumption` with ≥ N `constrains`/`implements` edges ⇒ flag *promote-to-evidence*.
1. a `contradicts` edge between two `verified` findings ⇒ mandatory adjudication item.
1. a `source` flipping to `integrity: red` ⇒ dirty every finding `supported_by` it.

v0.2 target: contradiction edges are inline objects with
`{id, status: draft|confirmed|rejected, proposed_by}`. Automated contradiction detection
may propose edges, but confirmation remains human-adjudicated.

## Semantic inference (Level-3, LLM judge agents — NOT hand-written rules)

Agents *propose*, rules *propagate*, humans *adjudicate*:

- contradiction detection across findings (ContraCrow pattern)
- claim ↔ source faithfulness (does the excerpt actually support the claim?)
- duplicate / near-duplicate finding detection
  Proposed edges enter the adjudication queue with `status: draft` until a human confirms.

-----

## Why this needs no graph DB

Structure = NetworkX over this frontmatter. Time = `git log knowledge/`. Semantics = LLM judges. A graph DB would add storage, transactions, and Cypher — none needed at 10²–10³ nodes — and would not help with the semantic layer, which is the only hard part.
