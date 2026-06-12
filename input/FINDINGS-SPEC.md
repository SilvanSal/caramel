# FINDINGS-SPEC v0.1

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

## Provenance kinds (5)

`evidence` · `synthesis` · `decision` · `assumption` · `convention`

## Status lifecycle

`draft → verified → disputed → superseded` (or `retired`). Status drives propagation: `disputed`/`superseded` marks all transitive dependents **dirty**.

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

# --- edges (typed) ---
supported_by:                      # -> source nodes; required when kind == evidence
  - id: S-004
    locator: "§3.2, Table 2"
    excerpt_sha256: "9f2c…"        # hash of the quoted passage; faithfulness-checkable
derived_from: [F-009, F-012]       # -> findings; required when kind == synthesis
contradicts: []                    # -> findings; opens an adjudication item if both verified
constrains: []                     # -> artifacts this claim bounds
supersedes: null                   # -> a finding this one replaces

# --- provenance for non-evidence kinds ---
decision_ref: null                 # -> D-* ; required when kind == decision
assumption_risk: null              # free text; required when type == assumption

# --- lifecycle / audit ---
implemented_by: []                 # file:line ranges; filled by coder, gate-checked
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

## Semantic inference (Level-3, LLM judge agents — NOT hand-written rules)

Agents *propose*, rules *propagate*, humans *adjudicate*:

- contradiction detection across findings (ContraCrow pattern)
- claim ↔ source faithfulness (does the excerpt actually support the claim?)
- duplicate / near-duplicate finding detection
  Proposed edges enter the adjudication queue with `status: draft` until a human confirms.

-----

## Why this needs no graph DB

Structure = NetworkX over this frontmatter. Time = `git log knowledge/`. Semantics = LLM judges. A graph DB would add storage, transactions, and Cypher — none needed at 10²–10³ nodes — and would not help with the semantic layer, which is the only hard part.