# Jacquard v2 — Design Blueprint (rev. 3, core-first)

> **How to read this doc.** Part I is the absolute core — the thesis, the knowledge ontology, the two pipeline modes, and the one experiment that decides whether any of it is real. Part II is the interface, which is the product vision but is *build-contingent on Part I proving out*. Part III is honest costs, positioning, and the kill conditions. The **Appendix** holds everything heavier (graph engine, full inference rules, audit, full automation) — each item tagged with the evidence that would unlock it. Nothing in the Appendix is built until the core earns it.
>
> **Current-decision note:** this blueprint is the design source, but `specs/current-decisions.md` is the canonical override for operator decisions made after this revision.

-----

# PART I — THE ABSOLUTE CORE

## 1. The thesis, stated plainly

Jacquard (https://github.com/SilvanSal/jacquard) builds **hard domain software** — software in domains the model only half-knows (clinical scoring, signal processing, financial regulation, scientific computing), where a confidently wrong threshold, equation variant, or constraint produces code that compiles, passes shallow tests, and is silently incorrect.

The single mechanism behind everything: a **knowledge layer of atomic, verified domain claims that acts as a context compiler.** At the moment any slice of code is generated, the coder receives exactly the verified claims that slice depends on — not an 80-page research dump, not a prompt-based read-list it might ignore — and must either **cite a claim or surface a visible assumption**. Confabulation becomes structurally detectable instead of buried.

Everything else in this document — research engine, gates, interface, the two pipeline modes — exists to serve that mechanism. Provenance, audit, and traceability are *byproducts*, never the pitch.

**One-line pitch:** *“Agents that build hard domain software without hallucinating the domain — every slice generated against exactly the verified knowledge it needs.”*

**Design test, applied to every feature in this doc:** does it make the next slice of domain code more correct, or cheaper for a human to verify, *at build time*? If a feature only pays off after shipping, it is byproduct exhaust — kept only if nearly free, never a driver of schema, roadmap, or pitch.

## 2. The knowledge ontology (the most important artifact in the project)

The knowledge layer is plain markdown files with thin typed frontmatter. **Frontmatter is the contract; the body is the human-readable report; the routable structure is an emergent property of the files, not a database you stand up.** Full schema lives in `FINDINGS-SPEC.md`; the essentials:

**A finding is one atomic claim per file.** Atomicity is what makes routing a mechanical set operation instead of a judgment call, and what makes the knowledge searchable enough for the interface’s localization to work. The frontmatter that earns its place at build time:

- **`kind`** — `evidence` (backed by sources, with claim-level locators) · `synthesis` (derived from other findings, genealogy recorded) · `decision` (a human choice at a gate) · `assumption` (no evidence yet, explicitly flagged) · `convention` (engineering judgment, no domain claim). This is what lets emergent insight be *captured* (as synthesis with parents) rather than excluded or faked as a citation.
- **`status`** — `draft → verified → disputed → superseded`. One hard gate rule: **nothing builds on a `disputed` claim.**
- **typed dependency edges** — `supported_by`, `derived_from`, `contradicts`, `implements`/`implemented_by`, `supersedes`, and `constrains` make routing a dependency-closure computation. v0.2 must make directionality explicit: `implemented_by` is finding → artifact/code, while `implements` is artifact/code → finding.
- **`supported_by`** — for evidence: source + locator + excerpt hash, so a claim↔source faithfulness check is possible.
- **`implemented_by`** — filled by the coder; the code↔claim link that makes “does this implementation honor the claim it cites?” a checkable review question.

**Hard caps to prevent the ontology rabbit hole:** a small fixed set of node and edge kinds, a versioned spec, evolution only through real usage. No OWL/RDF/SHACL, no maximalism. The whole differentiator is that this format makes research output *mechanically routable and citable* — that, and nothing heavier, is the invention.

## 3. The research engine — the excellence bar

The knowledge layer is only as good as what fills it. “Research-grade” is not a vibe; it is these checkable capabilities, distilled from the current state of the art (Perplexity Deep Research’s agentic RAG loop; FutureHouse’s PaperQA2 / ContraCrow). The research stage is excellent only if it does all of them:

1. **Agentic iterative retrieval** — retrieve → read → reason about what’s missing → retrieve again. Never one-shot summarize.
1. **Full-text ingestion** with claim-level locators (§, table, equation) and excerpt hashes. Abstract-only is disqualifying for a load-bearing finding.
1. **Citation-graph traversal** — references backward, citing papers forward; a claim’s standing depends on its neighborhood.
1. **Citations assembled before synthesis** — evidence gathered and pinned first, generation constrained by it. Never bolted on after.
1. **Contradiction mining against existing knowledge** — every ingest is diffed against current beliefs, not just summarized.
1. **Source integrity assessment** — retraction/erratum checks, venue/recency weighting.
1. **Build-driven gap identification** — the open-assumptions queue defines what we *need* to know; research promotes load-bearing assumptions to evidence rather than maximizing coverage.
1. **Calibrated output** — confidence is honest, and “the literature doesn’t say” is a first-class recordable answer.
1. **Delegate where others are superhuman** — for literature-heavy life-science/chemistry domains, call the FutureHouse API for discovery rather than reimplementing paper search; Jacquard owns ingestion, typing, and integration.

## 4. Two pipeline modes (the key architectural insight)

The pipeline is **not a monolithic linear script.** It is a set of **reusable, independently-invocable stages** (research, spec, design, slice-plan, execute, review, …) that compose into two modes. Reusability of the stages is what makes the second mode possible at all.

### Mode A — Cold build (the whole thing, from scratch)

The original Jacquard ambition: run the full stage sequence start to finish to build a hard-domain system from nothing. Research → spec/eval → design → slice-plan → execute (waves) → review → integrate. This is the heavyweight path; it earns its ceremony only for genuinely hard domain work.

### Mode B — Warm loop (partial, for real-time change)

Most real activity is *not* a cold build — it’s change against an existing project. Mode B **enters the pipeline partway, loops through only the affected stages, and exits at a gate.** It reuses the exact same stage units as Mode A; only the entry point and the subset differ. Two entry points:

- **Complaint-driven (the universal case):** human reports an issue → **localize** to the affected node neighborhood → update the underlying reports → re-slice only what’s affected → execute → review → exit. This is how ordinary maintenance actually happens.
- **Ingest-driven:** a new paper/standard/client requirement arrives → **impact triage** classifies the delta and routes it → loop through the affected stages → review → exit.

The design consequence is concrete: **build stages as reusable skills with clean inputs/outputs, never as a hardcoded chain.** Mode A is “invoke all of them in order”; Mode B is “invoke the closure of affected ones.” The warm loop is the everyday product; the cold build is the impressive demo and the regulated-greenfield case.

### In-phase loops (the human-in-the-loop checkpoint)

Original Jacquard had an interaction loop inside the coding phase, and that instinct is right — it is *not* the thing flagged as a Superpowers failure mode. The distinction must be designed in explicitly:

- **Legitimate:** a *defined* checkpoint within a phase where the agent presents state and the human steers, at a known point in the loop. This is structured collaboration.
- **The failure mode to avoid:** *arbitrary, unsolicited* blocking prompts that stall an otherwise autonomous run waiting on input the agent should have batched.

The rule of thumb: **interaction points are declared, not improvised** — the human knows when a checkpoint is coming, and everything between checkpoints runs unattended. *(Exactly which phases get in-phase checkpoints, and how they’re declared and surfaced, is deferred — it needs its own design pass.)*

## 5. Core principles (the non-negotiables)

1. **State lives in files, never in context.** Markdown on disk, git-versioned, agent- and human-readable; any context window can be cleared with zero loss. (Proven by GSD.)
1. **Gates are mechanical.** A stage advances because a validator passed — tests green, schema valid, reviewer verdict present, citations complete — not because a prompt said so.
1. **No long-lived orchestrator.** Fresh thin coordinator per phase; coordinators route and never edit files; handoff files are the only carry-over. (Solves context rot structurally.)
1. **Cite-or-flag.** The coder cites a verified finding or mints a visible assumption. No silent domain invention.
1. **Stages are reusable units, not a chain.** (See §4 — this is what enables Mode B.)
1. **Declared interaction, not improvised blocking.** (See §4.)
1. **Composable outward.** The knowledge layer and research stage work standalone as skills inside Superpowers / Spec Kit / vanilla Claude Code — adoption flows *from* those ecosystems, not against them.

## 6. Benchmarking — the experiment that steers the thesis

The old manual Phase-0 ablation no longer blocks all implementation. Build the thin core needed to run automated SciCode-style benchmarks, then measure whether the knowledge layer earns its cost. The comparison still matters, but it is an evidence and steering loop rather than a manual pre-build gate:

- **(a)** vanilla Claude Code + CLAUDE.md
- **(b)** pipeline with research delivered as a prose dump in context
- **(c)** pipeline with hand-curated atomic findings (a human faking the context compiler’s output)

**Primary metric: correctness of the generated domain code.** If **(c) ≤ (b)**, atomic findings may not earn their distillation tax and the product/positioning should be reconsidered. If **(c) > (b) > (a)**, the context-compiler thesis has direct evidence. The result informs build priority and claims; it is not an automatic stop/go gate.

A second mini-eval runs alongside: **localization quality** (§Part II) — can a vague complaint be mapped to the right node neighborhood reliably enough to trust? Both evals use hand-authored findings; neither needs a line of the product built.

-----

# PART II — THE INTERFACE (build-contingent on Part I)

## 7. Comprehension-first interface — the gate-quality multiplier

**The pain (real and validated):** multi-day agentic builds in a terminal — scrollback archaeology, oversight fatigue, no sense of state. **Why it’s load-bearing, not cosmetic:** the correctness model rests on human gates, and gates silently fail when the human can’t comprehend fast enough and rubber-stamps. The interface exists to make approval *informed*.

**Governing rule:** UI interactions write to **knowledge and decisions, never to code.** Annotate, dispute, verify, approve — curation inputs that flow into the pipeline; code changes only through proposals, waves, and review. The interface is the researcher’s *editable* surface (knowledge) plus a *read* window into the generated surface (code).

**Four functions:**

1. **Orientation** — glanceable board of phases, slices in flight, gates awaiting the human, blockers. (Commodity; table stakes.)
1. **Comprehension (the differentiated core)** — every finding node opens its underlying report: claim, rationale, source excerpts, dependents, implementing code. Render *local neighborhoods*, never a global hairball.
1. **Grounded inquiry** — an “ask” affordance on any node spawns a read-only Q&A agent loaded with exactly that node’s dependency closure (“why this threshold?”, “what breaks if this assumption is wrong?”). Mutation-free; the researcher’s native mode.
1. **Async decision queue** — gate approvals, adjudications, agent questions, answerable in five-minute sessions from anywhere.

## 8. Conversational navigation (chat as steering wheel, canvas as shared screen)

The agent drives the view as the conversation moves — like a colleague sharing their screen. This is the interface for the Mode B warm loop, and it’s the part the build-from-the-couch workflow depends on.

**The close-up (tri-pane neighborhood view), e.g. “we need a new data schema for use case X”:**

1. *Local map* — the schema node, its constraining findings, adjacent affected artifacts. Local only.
1. *Reports pane* — those findings as readable prose (explain-in-place).
1. *Artifact pane* — the current artifact rendered for humans (schema → annotated ERD; API → surface view; algorithm → spec/pseudocode), each element tied to the finding that justifies it. Launch with 2–3 renderers; prose fallback otherwise — no universal-visualization promise.

Conversation is anchored to whatever’s on canvas: “the new use case needs per-tenant versioning” produces a **knowledge-diff preview** — findings touched, assumption contradicted, decision minted, artifacts dirtied — *before code is discussed*. The session ends with updated report drafts + a prose-heavy proposal in `changes/`; the human reviewed reasoning, not diffs.

**Phone (talk and decide) vs desktop (inspect and approve):** on phone, voice/chat first, canvas collapses to a dealt card stack (claim, one-line rationale, status chip; tap → report; approve/dispute), map becomes a breadcrumb, session ends “proposal drafted, waiting at gate”; desktop resumes with full visuals. Steering a hard-domain codebase from anywhere, grounded in the project’s verified knowledge, is the concrete ergonomic edge over terminal-bound work.

**Keystone risk: localization quality.** Mapping a vague complaint to the right neighborhood is make-or-break; mitigations are structural (atomic findings are highly searchable; the agent confirms before zooming; correction is one utterance). It gets its own mini-eval in Phase 0.

-----

# PART III — DELIVERY

## 9. Per-project layout (core subset)

```
project/
├── .jacquard/STATE.md          # phase, blockers, decisions (CLI-managed)
├── specs/                      # current truth
├── changes/                    # active proposals (warm-loop change requests)
├── knowledge/
│   ├── findings/F-*.md         # atomic claim-per-file, typed frontmatter
│   ├── sources/S-*.md          # source records + excerpt hashes
│   ├── decisions/D-*.md        # gate Q&A extractions
│   ├── wiki/                   # LLM-native domain notes (atomic, interlinked)
│   ├── error-registry.md
│   └── hallucination-traps.md
└── handoffs/
```

*(Graph artifacts, pins, and audit outputs appear only if the Appendix items are unlocked.)*

## 10. Roadmap

- **Phase 0 — Thin core + benchmark harness (1–2 wks).** Build enough FINDINGS-SPEC validation/routing/gating to run automated SciCode-style benchmark comparisons; use results to steer claims and priority.
- **Phase 1 — Core (2–3 wks):** FINDINGS-SPEC v0.1-under-revision moving toward v0.2; the thin CLI (`state`, `gate`, `route` via dependency closure); Level-1 structural validation; reusable stage skeletons; the framework’s own test suite.
- **Phase 2 — Two-mode pipeline (3–4 wks):** stages as reusable skills; Mode A cold build end-to-end; Mode B warm loop (complaint + ingest entry, re-slice closure); declared in-phase checkpoints. Re-run the ablation on the real pipeline; publish the delta.
- **Phase 3 — Interface MVP (4–6 wks):** comprehension views + async decision queue + conversational navigation with 2–3 artifact renderers; Agent SDK backend. Headline release.
- **Phase 4 — Ecosystem:** standalone research/knowledge skill pack; FINDINGS-SPEC evangelism; FutureHouse integration for life-science domains.

## 11. Costs & risks (the honest ledger)

- **Distillation friction.** Research prose must become atomic findings before it’s routable. Automated benchmark arms (b) vs (c) measure whether it pays.
- **Annotation overhead.** Maintaining `implemented_by` and frontmatter costs tokens/attention. Mitigation: function/module granularity; plumbing unannotated.
- **Knowledge-management displacement.** Agents could spend context curating instead of building, or game gates with sloppy citations. Mitigation: hard caps, mechanical gates, distillation handled by a dedicated stage, not the coder.
- **Localization fragility.** The warm loop and interface both rest on mapping vague input to the right neighborhood. Its own eval; conservative confirm-before-acting UX.
- **Positioning drift.** The pull toward an “audit/traceability product” recurs because it demos well. The design test and the byproduct demotions exist to resist it.

## 12. Positioning & market

Build-first is the product; regulated domains (medical, compliance, scientific computing) are the **beachhead, not the pitch** — sharpest pain, hard requirement, budget, so they adopt an unproven tool first, and the audit byproducts satisfy them for free. The headline everywhere stays the Jacquard soul: *agents that build hard things without hallucinating the domain.*

## 13. Explicit non-goals

- **No silent regeneration of implementation code from knowledge.** Knowledge changes regenerate tests/specs and emit classified, human-approved proposals; architectural-class changes always escalate to a human design gate.
- **No audit-driven design.** Pins/audit/belief-history are byproducts; never justify a schema or roadmap choice by them.
- **No graph database, no vector DB, no server** in the core. Files + git + dependency-closure over frontmatter cover it.
- **No ontology maximalism.** Fixed small node/edge sets, versioned, usage-driven evolution. No OWL/RDF/SHACL.
- **No line-level provenance.** Function/module granularity; the annotation marks the domain-critical boundary.
- **No monolithic pipeline.** Stages are reusable units (this is what makes Mode B possible).
- **No improvised mid-build blocking prompts.** Interaction is at declared checkpoints and phase boundaries.
- **No competing on orchestration.** Superpowers/GSD/Spec Kit won that; Jacquard wins on the verified knowledge layer they can’t retrofit.

-----

# APPENDIX — CONTINGENT EXTENSIONS

Each item is **off by default**, justified only as a byproduct or a later bet, and tagged with the evidence that unlocks it. None is built during Phases 0–3 unless its condition is met. They are recorded here so the ideas aren’t lost and so the core stays clean.

**A. Graph engine as infrastructure (Graphify substrate, graph.json, interactive global graph).**
*Unlock if:* the interface’s local-neighborhood views prove insufficient and users demand cross-project structural views. *Why deferred:* the core needs only dependency-closure over frontmatter (~tens of lines), not a maintained graph layer. Graphify (MIT, NetworkX + Tree-sitter) is the substrate to adopt *if* this is ever unlocked — never rebuild graph extraction.

**B. Level-2 propagation rule engine + Level-3 LLM judges.**
*Unlock if:* projects grow large enough that manual dirty-tracking and contradiction-spotting break down. *Contents:* the dozen “ESLint-for-knowledge” traversals (synthesis-confidence bound, disputed-propagation, assumption-promotion flags, contradiction adjudication) and the judge agents that *propose* edges for human adjudication. *Why deferred:* unproven that the bookkeeping pays for itself before real scale.

**C. Impact-triage automation (full five-way classifier).**
*Unlock if:* Mode B’s warm loop proves valuable manually and the classification step is the bottleneck. *Contents:* the diff-analysis agent that classifies a delta as none / spec-test / implementation / architectural / conflict and auto-routes. *Critical caution:* this is the highest-risk component — a confident misclassification routes around the human gate that would have caught it. v1 must bias every uncertain call to *escalate to human*; earn autonomy only with proven calibration. Architectural and conflict classes never auto-route.

**D. Knowledge-state pinning + audit queries.**
*Unlock if:* a regulated customer requires it. *Contents:* per-slice knowledge-graph commit hashes enabling “epistemic state at release v1.2” and “load-bearing assumptions with no evidence.” Nearly free (git hashes), but pure byproduct — must never drive design.

**E. “Knowledge as source, code as projection” as a headline product.**
*Unlock if:* real users demonstrably live in the curation loop and want it to be the main surface. *Contents:* the daily/weekly ingest → integrate → adjudicate → approve cadence as the primary workflow, with tests as the bridge (claims project faithfully onto tests/specs, loosely onto implementation). *Why appendix, not core:* the strong “code that updates as knowledge evolves” claim is mostly false outside regulated/active-build cases; kept as direction, not v1 promise.

**F. Ecosystem / community knowledge.**
*Unlock if:* adoption reaches the point of shared domains. *Contents:* community trap/finding registries, shared FINDINGS-SPEC domain packs.

## important add-ons:
- research other excellent pipelines for excellent 
