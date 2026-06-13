# Requirements: Knowledge-Core (FINDINGS-SPEC v0.2 + Validator + Router + Gate)

_Feature ID: `knowledge-core` · Created: 2026-06-13 · Concept doc: `specs/knowledge-core/concept.md`_

## Summary

Knowledge-core is the buildable spine of caramel: a **FINDINGS-SPEC v0.2 schema**, a
**three-tier validator** (deterministic checks / JTMS graph propagation / local-or-BYOK
semantic judges), a **per-slice dependency-closure router**, and a **mechanical cite-or-flag
gate**. It turns verified, atomic domain claims into exactly the context a coder needs at
write-time — grounding **code** with generative claims (catches the domain-semantic silent
residual) and grounding **tests** with invariant/constraint claims (catches the numerical
sub-class). It is a headless Python library + thin CLI, files-and-git only, no database, and
runs end-to-end on a local Ollama model with zero paid dependency.

> **Scope discipline (concept §4, current-decisions §8):** this feature builds *only* the
> knowledge layer + routing + gate. It does **not** build the research engine (Stage-01
> driver over PaperQA2), the benchmark harness, the comprehension UI, the contradiction-
> detection engine, or any numerical-validation engine. Those are separate features. The
> numerical sub-class is handled here **only** as a claim kind (`claim_role: invariant`),
> not as an engine (concept Q5).

## Design model this feature implements

The knowledge layer is a **GOFAI/neural hybrid** (conception-decisions, post-adjudication):
a *symbolic spine* (typed edges, truth-maintenance, status lifecycle, dependency-closure
routing — all deterministic) with a *neural front-end* (LLM extraction + entailment-based
faithfulness, run as **proposers** that humans adjudicate). Four validation surfaces, each
mapped to a tier and a v1 disposition (verification-mechanism §3-4):

| Surface | What it checks | Tier | v1 disposition |
|---|---|---|---|
| passage → claim | does the cited source *entail* the claim (not just contain the quote)? | deterministic hash floor + Tier-3 NLI proposer | **schema-now + judge-now (proposer); human on `partial`** |
| claim → claim (synthesis) | does the synthesized claim *follow* from its parents? | Tier-3 derivation-entailment proposer | **schema-now + judge-later (proposer)** |
| claim → code (honor) | does the code *honor* the cited claim (not just link it)? | Tier-3 LLM mini-eval | **schema-now (optional field) + review-assist only, no hard gate** |
| invariant → test (non-vacuity) | does the invariant test *fail on a violating mutant* (not pass trivially)? | Tier-1 mutation check / disclosed rationale fallback | **validator-now where feasible; rationale-only = review-required** |

### Difficult-source / human-check boundary

Knowledge-core does not claim to perfectly parse every source format. Complex Excel files,
merged-cell tables, multi-sheet formula chains, nested PDF tables, scans/OCR, diagrams, and
badly exported standards can carry meaning in layout or formulas that an AI parser may miss.

For v1, the core consumes locally stored excerpts, locators, hashes, and optional extraction
metadata. When source extraction is marked difficult, low-confidence, or locator-ambiguous,
the validator/router must surface a human-check-required/review-required condition rather
than silently treating the evidence as clean. Parser/extraction confidence is separate from
claim confidence: a claim can be logically well-formed while its source extraction still needs
human review.

## User stories

### US-01: Validate a finding against FINDINGS-SPEC v0.2 (Tier-1 deterministic)

**As a** pipeline gate / domain-researcher
**I want** a finding's frontmatter validated against the v0.2 schema by a deterministic checker
**So that** malformed, non-atomic, unverifiable, or unsupported claims cannot enter the routable knowledge set

**Acceptance criteria:**
- [ ] `caramel validate <path>` exits non-zero with a machine-readable error list when any Tier-1 rule fails; exits zero only when all pass.
- [ ] `kind: evidence` ⇒ non-empty `supported_by[]`, each entry carrying `locator` and (per RF-016) an `entailment.verdict`; missing either fails validation.
- [ ] `excerpt_sha256` is **required** when the source is HTML/arXiv-parseable (per RF-005/Implication 10) and **optional** for paywalled-PDF sources; absence on a PDF source is recorded, not fatal. Hashes are recomputed from locally stored source excerpt/full-text material; Tier-1 validation never fetches the web.
- [ ] A claim containing a bare conjunction or >1 independently-checkable predicate (per RF-017 heuristics) is flagged `split-required` and fails `verified` eligibility.
- [ ] `verifiable: false` ⇒ the finding cannot be `kind: evidence`; validator routes it to `assumption`/`convention`/`decision` (see design D-routing) and fails if it is `evidence`.
- [ ] `claim_role: invariant|constraint` ⇒ a `non_vacuity_check` result **or** a non-empty `non_vacuity_rationale` is required; absence fails `verified` eligibility.
- [ ] If a mechanical `non_vacuity_check` is feasible, it is required. A rationale-only invariant is permitted only as an explicit fallback, is surfaced as `review_required`, and cannot be counted as mechanically non-vacuous proof evidence.
- [ ] A finding whose cited local source material is marked extraction-difficult, low-confidence, or locator-ambiguous surfaces a human-check-required/review-required condition; this does not block unrelated deterministic validation, but it must be visible to gates and audit reports.
- [ ] Hard ontology caps enforced: only the 6 node types, 6 edge types, 5 provenance kinds; an unknown type/edge/kind fails validation.

### US-02: Bind `status: verified` to the v0.2 checklist (gate semantics)

**As a** mechanical gate (non-negotiable #3)
**I want** `verified` to be grantable only when a fixed, deterministic checklist passes
**So that** `verified` means "passed the project's evidence/faithfulness gate and is routable", never "model said so" or "world-true"

**Acceptance criteria:**
- [ ] A finding is `verified`-eligible **iff** ALL hold: atomic (US-01), `verifiable: true`, every `supported_by[].entailment.verdict == support`, a populated `confidence_basis` (US-04), no `contradicts` edge with `status: confirmed`, and (for `kind: synthesis`) `derivation_entailment.verdict == support`.
- [ ] Any `supported_by[].entailment.verdict` of `partial`/`neutral` keeps the finding `draft`; `contradict` routes it to `disputed`.
- [ ] The checklist is computed by code, not asserted by a prompt; `caramel gate verify <id>` returns the pass/fail decision plus the failing checklist items.
- [ ] No `confidence_basis` field is allowed to be a model self-reported number (US-04); the validator rejects a finding whose `confidence` is not derivable from its `confidence_basis`.

### US-03: Compute the per-slice routable claim set (dependency-closure router)

**As a** coder stage (cite-or-flag consumer)
**I want** exactly the verified claims a slice depends on, computed by closure over typed frontmatter edges
**So that** the coder receives the precise context to cite — not an 80-page dump, not a grep guess

**Acceptance criteria:**
- [ ] `caramel route --slice <manifest>` returns the transitive closure over `derived_from` / `supported_by` / `constrains` for the slice's declared seed claims/tags, computed as an in-memory graph over frontmatter (NetworkX-class), no database.
- [ ] Routing **excludes** any finding not `verified` and any finding marked `dirty` by Tier-2 propagation; excluded-but-relevant findings are surfaced in a separate `flagged` list, never silently dropped.
- [ ] Routing returns generative claims (for code grounding) and invariant/constraint claims (for test grounding) as **distinct sets** in the output (concept Q5 dual framing).
- [ ] Closure computation is deterministic and order-independent; the same inputs produce byte-identical output.
- [ ] The slice manifest is the machine-readable inputs/outputs/affected-node-types contract from intake Q10=B (reused, not redesigned here).

### US-04: Derive confidence from the evidence record, never self-report (calibration)

**As a** domain-researcher / gate
**I want** `confidence` to be a deterministic function of a structured `confidence_basis`
**So that** a confidently-wrong claim (low model entropy, incorrect) cannot be treated as safe (RF-018)

**Acceptance criteria:**
- [ ] `confidence_basis` carries: `aggregate_entailment`, `source_integrity`, `evidence_count`, `contradiction_scan`, `parent_confidence_floor` (synthesis only), `human_signoff`.
- [ ] `aggregate_entailment` is deterministically folded from all `supported_by[].entailment` verdicts; any `contradict` wins, then `neutral`, then `partial`, otherwise `support`.
- [ ] `confidence` ∈ {high, medium, low, contested} is computed from `confidence_basis` by a documented, deterministic rule; a finding whose stored `confidence` disagrees with the derived value fails validation.
- [ ] `high` requires `evidence_count ≥ K_high` (a config default, see design) and `aggregate_entailment == support` and `contradiction_scan == none_found`.
- [ ] Abstention is first-class: insufficient evidence (`entailment: neutral`) keeps the finding `draft` and never fabricates a confidence.

### US-05: JTMS propagation — no `verified` survives a retracted justification (Tier-2)

**As a** knowledge layer maintaining consistency
**I want** retractions to deterministically dirty all dependents whose justifications no longer hold
**So that** a superseded/disputed/red-integrity/confirmed-contradicted claim cannot leave stale `verified` dependents (RF-020)

**Acceptance criteria:**
- [ ] `supported_by` / `derived_from` / `implements` / `constrains` are treated as JTMS justifications; `caramel propagate` recomputes the dirty set.
- [ ] When a finding becomes `disputed`/`superseded`, or a source flips to `integrity: red`, or a `contradicts` edge becomes `confirmed`, every transitive dependent is marked `dirty` and loses routability until re-validated.
- [ ] `confidence(synthesis) ≤ min(parent confidences)` is enforced as an additional Tier-2 constraint.
- [ ] Propagation is deterministic NetworkX-class traversal, runs offline with no LLM call, and produces a reproducible dirty set.
- [ ] No cycles permitted in `derived_from` / `supersedes`; a cycle fails validation.

### US-06: Cite-or-flag gate over generated code (honor-check, review-assist)

**As a** code-review gate (non-negotiable #2)
**I want** every domain-critical code unit to link a `verified` finding (`implemented_by`) or a flagged `assumption`, with an optional honor verdict surfaced for review
**So that** silent domain invention is structurally detectable at build time

**Acceptance criteria:**
- [ ] `caramel gate cite-or-flag <diff-or-paths>` fails when a domain-critical symbol has neither an `implemented_by` link to a `verified` finding nor a flagged `assumption`.
- [ ] In v1, "domain-critical" is not inferred by a hidden semantic scanner. It is declared by the slice manifest, code annotations, or existing `implemented_by`/`constrains` references touched by the diff; broader auto-detection is deferred.
- [ ] `implemented_by[]` entries carry `{path, symbol, relation, honor_verdict}`; `honor_verdict` is **optional** and, when present, is **surfaced to the reviewer (review-assist)** — it does **not** hard-gate in v1 (RF-021: no formal verifier, indirect evidence only).
- [ ] An `implements` edge pointing at a `dirty`/`disputed` finding is gate-blocking.
- [ ] The gate emits a deterministic verdict file the reviewer (Stage 08) and orchestrator consume; the verdict is computed, not prompted.

### US-07: Semantic judges as proposers (Tier-3, local/BYOK, never auto-resolving)

**As a** faithfulness layer
**I want** passage→claim entailment, synthesis derivation-entailment, and contradiction detection run as **proposers** that write draft verdicts/edges
**So that** mechanical faithfulness is approximated cheaply while a human remains the only confirming authority

**Acceptance criteria:**
- [ ] The judge runs through the **abstracted LLM backend** (BYOK Claude default, Ollama local first-class); it must complete end-to-end against a local model with no paid key (non-negotiable #8).
- [ ] A passage→claim judge writes `entailment: {verdict, method, model, checked_at}` into `supported_by[]`; the verdict is a *proposal* the gate consumes but a human can override.
- [ ] A contradiction proposer writes `contradicts: [{id, status: draft, proposed_by}]`; only a human sets `status: confirmed|rejected` (RF-020); automated *detection* is otherwise deferred (concept D4).
- [ ] If no judge is configured/available, the system degrades gracefully: entailment verdicts are absent, those findings stay `draft`, and the deterministic floor (hash, atomicity, structure) still runs.

## Non-functional requirements

- **Performance:** the deterministic validator + router + propagation (Tier-1/Tier-2) must run **fully offline** (no network, no LLM) and complete on a 10²–10³-finding corpus in interactive time (target: validate-all + route-one-slice under a few seconds on a developer laptop; exact budget in eval-spec). Tier-3 judge latency/cost is bounded by corpus size × per-claim NLI calls and is **not** on the interactive path of the deterministic gate.
- **Free-for-every-user (non-negotiable #8):** a fresh user with only a local Ollama model and no paid API key must run validate → route → gate end-to-end. No paid dependency may be required. All LLM calls go through the abstracted (LiteLLM-class) backend; no provider is hardcoded.
- **State-in-files (non-negotiable #1):** all knowledge state is git-versioned markdown + YAML frontmatter; the in-memory graph is rebuilt from files on every run and is never the source of truth. A context wipe loses nothing.
- **No database (locked):** no graph DB, vector DB, RDF store, or server. NetworkX-class in-memory traversal over frontmatter only.
- **Determinism:** Tier-1 and Tier-2 outputs are byte-reproducible for identical inputs (required for mechanical gates, non-negotiable #3).
- **Markdown-over-RDF (Implication 12 / RF-010):** schema is thin typed YAML frontmatter; assertion / provenance / identity / contested-ness kept as separated facets borrowing nanopub semantics; **no OWL/RDF/SHACL**. Rationale recorded in design.
- **License:** Apache-2.0; every dependency license-compatible (NetworkX BSD-3, PyYAML MIT, etc.).
- **Composable outward:** the library core is importable and the CLI invocable standalone inside Superpowers / Spec Kit / vanilla Claude Code.
- **Competitive scope discipline:** do not expand v1 into wheat-style generic research-brief compilation, Kage-style general repo memory, or knowledge-distillery-style SQLite/vault curation. Borrow Kage's stale-evidence recheck discipline, but keep caramel's core surface to source-entailment-checked domain claims routed into code/test obligations.
- **Human-check honesty:** difficult source extraction, ambiguous locators, and subtle table/spreadsheet/PDF evidence must be surfaced as review-required rather than converted into fake certainty. This is a trust requirement, not a UX nicety.

## Explicit non-requirements

- **No research engine.** No PaperQA2 driver, no Semantic Scholar/arXiv retrieval, no citation traversal. Findings are an *input* to this feature; their production is a separate feature (Stage-01).
- **No universal document parser.** Knowledge-core does not solve arbitrary Excel/PDF/OCR/diagram understanding. It validates and routes recorded evidence plus extraction metadata; hard document parsing remains a separate ingestion feature and/or human-review workflow.
- **No automated contradiction-detection engine.** The schema carries the `contradicts` lifecycle and a Tier-3 *proposer* hook; the reliable detection engine (ContraCrow-class) is deferred (concept D4).
- **No numerical-validation engine.** The numerical sub-class is caught only via `claim_role: invariant` → coder-emitted domain tests (concept Q5). No CFL checker, no per-domain validators in the core. External numerical validators remain an optional complement, not a dependency.
- **No hard claim→code honor gate in v1.** `honor_verdict` is review-assist only; it is **not** a blocking check (RF-021 — no formal verifier for ordinary Python).
- **No comprehension/localization UI; no Mode-B warm loop.** Deferred behind the proven core (concept Q4, current-decisions §8). This feature only *honors* the Mode-B manifest contract (intake Q10=B) so later closure routing plugs in without a refactor.
- **No conformal/selective-prediction calibration layer in v1.** `confidence_basis` is the v1 mechanism; conformal calibration is an explicitly deferred later layer (RF-018).
- **No graph database / `graph/graph.json` product dependency.** Graphify stays an optional emit substrate only if the deferred graph engine is ever unlocked (current-decisions §1).
- **No line-level provenance.** Function/module granularity only (constitution non-goal).

## Links

- Constitution: `specs/constitution.md`
- Current decisions (canonical): `specs/current-decisions.md`
- Concept: `specs/knowledge-core/concept.md`
- Conception decisions: `specs/knowledge-core/conception-decisions.md`
- Verification mechanism (v0.2 delta source): `specs/research/verification-mechanism.md`
- Baseline schema: `input/FINDINGS-SPEC.md` (v0.1, hardened to v0.2 by this feature)
- Design: `specs/knowledge-core/design.md`
- Eval spec: `specs/knowledge-core/eval-spec.md`
