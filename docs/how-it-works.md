# How Caramel works (P1–P3 deterministic core)

_Written 2026-06-14, after the P1–P3 MVP core landed (105/105 tests green). A map of what exists
today and how the pieces fit. Source of truth for behavior is the code + `specs/` + the golden
tests; this doc is the orientation layer._

## 1. The one-sentence idea

Caramel is a **warrant engine** for hard-domain code: a layer of small, individually-checked
"findings" (atomic domain claims, each tied to real local evidence) that a coding agent must
**cite or flag**, so a domain-wrong implementation that compiles, runs, and looks plausible is
either prevented, exposed, or made reviewable — deterministically, offline, with no LLM in the
critical path.

Everything is **files + git**: no database, no vector store. State lives on disk so any run is
reproducible and any context can be cleared with zero loss.

## 2. The two data objects (the whole vocabulary)

### Finding — `knowledge/findings/F-*.md`
A markdown file: YAML frontmatter (the claim + its metadata) over a free-text body. The frontmatter
is parsed into the `Finding` pydantic model (`src/caramel/model.py`). Key fields:

- **identity:** `id`, `type` (finding/source/decision/assumption/artifact/trap), `kind`
  (evidence / synthesis / decision / assumption / convention), `claim_role`
  (generative / invariant / constraint), `namespace` (build/product).
- **the claim:** `claim` (one atomic predicate), `verifiable` (bool), `status`
  (draft / verified / disputed / superseded / retired), `confidence` (high/medium/low/contested).
- **evidence:** `supported_by[]` — each entry is `{id (→ a source), locator, excerpt_sha256,
  entailment{verdict}}`. `confidence_basis{aggregate_entailment, source_integrity, evidence_count,
  contradiction_scan, parent_confidence_floor}`.
- **graph edges:** `derived_from[]` (→ findings), `constrains[]` (→ refs), `contradicts[]`
  (`{id, status}`), `supersedes`, `implemented_by[]` (`{path, symbol, relation, honor_verdict}`).
- **obligations:** `non_vacuity_check{result}` / `non_vacuity_rationale`, `assumption_risk`.

### Source — `knowledge/sources/S-*.md`
The evidence material. Frontmatter is the `Source` model (`id`, `citation`, `integrity`
green/yellow/red, `source_format` html/arxiv/pdf/excel/ocr/diagram, `extraction_confidence`,
`locator_ambiguity`, `human_checked`, …). The body holds **named passage blocks**:

```md
<!-- passage: p1 -->
the exact quoted source text
<!-- /passage -->
```

A finding's `supported_by[].locator` is the passage name; `excerpt_sha256` is the SHA-256 of that
passage's normalized text. That hash is the tamper/existence proof.

## 3. The module map (`src/caramel/`)

| Module | Responsibility |
|---|---|
| `model.py` | The `Finding`/`Source` pydantic v0.2 schema + enums + the five Level-1 cross-field rules (evidence⇒supported_by, synthesis⇒derived_from, decision⇒decision_ref, assumption rules, verifiable:false⇒not-evidence). |
| `config.py` | Tunable constants — `K_HIGH = 2` (sources needed for `high` confidence). |
| `confidence.py` | `fold_aggregate_entailment` (multi-source verdict fold), `derive_confidence` (the ladder), `check_confidence` (stored ≠ derived ⇒ `confidence_not_derivable`). |
| `structural.py` | `infer_status` + `check_structural` (entailment-verdict eligibility, status over-claim) and `check_non_vacuity` / `non_vacuity_review` (invariant bounds must be falsifiable). |
| `atomicity.py` | `is_atomic` / `check_atomicity` — bare-conjunction heuristic ⇒ `split-required`. |
| `excerpt.py` | passage extract/normalize/hash + `check_excerpt_hashes` (the offline hash floor) + `check_source_extraction` (difficult-source ⇒ `review_required`). |
| `graph.py` | `build_graph(finding)` — a 1-node graph for the single-finding `validate`/`gate` path. |
| `validate.py` | `validate(graph, sources_dir)` — aggregates all Tier-1 checks → `ValidationResult(ok, errors, warnings)`. |
| `gate.py` | `verify_eligibility(finding, sources_dir)` — the 7-item `verified`-eligibility checklist → `GateResult(eligible, failing_items)`. Computed, not prompted. |
| `route.py` | `load_corpus` / `build_corpus_graph` (typed multi-finding graph) / `route(graph, seeds, dirty)` → `RouteResult(generative, invariant, flagged)`. |
| `propagate.py` | `compute_dirty` (JTMS retraction propagation), `detect_cycles`, `check_synthesis_floor`, `load_sources`. |
| `citegate.py` | `check_cite_or_flag(symbols, findings, dirty)` → `CiteFlagResult` + `write_verdict_file`. |
| `cli.py` | Typer app: `validate`, `gate verify`, `gate cite-or-flag`, `route`, `propagate`, `version`. |

## 4. The three tiers (today: only Tier-1 and Tier-2 exist; Tier-3 = P4, optional)

- **Tier-1 — deterministic per-finding validation (P1).** Schema + confidence derivation +
  entailment/status + atomicity + the `excerpt_sha256` hash floor + non-vacuity. No graph traversal,
  no network.
- **Tier-2 — the JTMS graph (P2).** Build the corpus into a typed justification graph; route the
  closure a coding slice depends on; propagate "dirty" when a justification is retracted.
- **Tier-3 — semantic judges (P4, not built).** Local/BYOK LLM proposers that *write draft*
  entailment verdicts; they never gate. The deterministic core stands without them.

## 5. The five commands and what each computes

### `caramel validate <finding>` — is this finding well-formed?
Parse → `Finding` → 1-node graph → `validate()`. Runs, per finding:
`check_confidence` + `check_structural` + `check_non_vacuity` + `check_atomicity` +
`check_excerpt_hashes` (errors) and `check_source_extraction` + `non_vacuity_review` (warnings).
Exit code keys off **Tier-1 validity only**; gate eligibility is reported but does not fail
`validate` (a valid *draft* exits 0). Error codes: `confidence_not_derivable`,
`missing_entailment_verdict`, `status_not_justified`, `split-required`, `excerpt_hash_mismatch`,
`missing_local_evidence`, `excerpt_hash_required`, `invariant_non_vacuity_missing`. Warnings:
`review_required`.

### `caramel gate verify <finding>` — is it ready to be trusted as `verified`?
`verify_eligibility` composes the Tier-1 checks into a checklist: `not_atomic`, `not_verifiable`,
`entailment_not_all_support`, `confidence_basis_missing`, `confirmed_contradiction`,
`synthesis_derivation_unsupported`, `confidence_mismatch`, `structurally_invalid`. Eligible iff the
list is empty. The verdict is pure code — no prompt, no model.

### `caramel route --slice <manifest>` — which verified claims does this task depend on?
Manifest declares seed finding ids. Load the corpus, build the typed graph, take the transitive
closure over `derived_from`/`supported_by`/`constrains`, split routable findings into a
**generative** set (guidance) and an **invariant/constraint** set (checks), and push everything not
verified-and-clean into **flagged** (never silently dropped). Output is sorted/deterministic.

### `caramel propagate` — what breaks when a justification is retracted?
`compute_dirty` finds retraction roots (status disputed/superseded, a red-integrity source, a
confirmed `contradicts` edge, or broken local evidence) and propagates "dirty" over `derived_from`
to a fixpoint. So **no `verified` finding survives a retracted justification** — `route` then
excludes the dirtied ones. Also reports `dependency_cycle` and synthesis confidence-floor
violations. `dirty` is recomputed each run, never written to a file.

### `caramel gate cite-or-flag --manifest <m>` — is the generated code honest?
The manifest declares the **domain-critical symbols** (path + symbol) a diff touches — no hidden
code scanner. Each symbol must either **cite** a verified, non-dirty finding (via that finding's
`implemented_by` link) or be **flagged** by an explicit assumption; otherwise it's **uncited** and
the gate fails. An `implements` link to a dirty/disputed finding is **blocked**. `honor_verdict` is
surfaced as a review note, never a hard block. A deterministic JSON verdict file is emitted for the
reviewer/orchestrator.

## 6. A worked lifecycle

1. **Author** a source `knowledge/sources/S-onsager.md` with a `<!-- passage: p1 -->` block, and a
   finding `F-ising-tc.md` citing it (`supported_by` with the matching `excerpt_sha256`, an
   `entailment.verdict: support`, a `confidence_basis`, a `non_vacuity_check`).
2. **`validate`** → passes (schema ok, hash matches, confidence `medium` is what the basis licenses,
   atomic, non-vacuous). Exit 0.
3. **`gate verify`** → eligible (all 7 checklist items pass). It *could* be promoted to `verified`.
4. **`route --slice`** a coding task seeded with `F-ising-tc` → it comes back in the invariant set;
   the agent now codes against a checked bound, not a guess.
5. Someone marks the Onsager source `integrity: red` (retraction). **`propagate`** → `F-ising-tc`
   goes dirty; the next `route` drops it into `flagged`. The agent is no longer handed stale truth.
6. The agent writes `compute_critical_temp()`. **`gate cite-or-flag`** with that symbol declared →
   if the code links the (now-dirty) finding it's **blocked**; if it links a clean verified finding
   it **passes** (with any `honor_verdict` surfaced for review); if it links nothing it's **uncited**
   and fails.

## 7. Invariants that hold everywhere
- **Deterministic:** identical inputs → byte-identical outputs (sorted everywhere). Locked by the
  golden cases (G-01..G-13) and R-01.
- **Offline:** zero network/LLM in Tier-1/Tier-2 — asserted by no-socket tests.
- **Fast:** `validate` < 2 s / 1000 findings; `route`/`propagate` < 1 s / 1000.
- **State in files:** every fact is a markdown file in git; nothing lives only in memory.
- **Mechanical gates:** a stage advances because a check passed, never because a prompt said so.

## 8. What is NOT built yet
- **P4 Tier-3 judges** — LLM entailment/contradiction *proposers* (BYOK/Ollama), graceful
  degradation. Optional; the deterministic core does not depend on them.
- **SciCode benchmark harness** — a *separate, later* feature (current-decisions §8). The demo/golden
  fixtures borrow SciCode-grounded content (e.g. the Ising T_c) but the automated benchmark run is
  not wired here.
- **The five-minute demo corpus** — the vivid single-trap before/after (TODO §4, MVP-VIABILITY #2–4).
