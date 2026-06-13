# Constitution: Caramel (Jacquard v2)

_Created: 2026-06-12 · Last updated: 2026-06-12_
_Active feature slug: TBD — set at Stage 03 (Conception)_

## Project identity

Caramel is the codename for building **Jacquard v2** — an AI coding pipeline that builds
**hard domain software** (clinical scoring, signal processing, financial regulation,
scientific computing) without hallucinating the domain. Its single mechanism: a
**knowledge layer of atomic, verified domain claims that acts as a context compiler** —
at the moment any slice of code is generated, the coder receives exactly the verified
claims that slice depends on and must either cite a claim or surface a visible assumption.
The users are developers and teams building correctness-critical domain software;
regulated domains (medical, compliance, scientific computing) are the **beachhead, not
the pitch**. It is **NOT** a general-purpose codegen tool, **NOT** for throwaway scripts
or CRUD apps, and **NOT** an audit/traceability product (provenance is a byproduct).

## Pipeline invariants (carried from playbook — do not edit)

1. Research before code: no Write/Edit on application code before stages 01–05 artifacts are committed.
2. Fresh context per stage: every stage runs in a new subagent with a narrow read-list.
3. Sub-agent nesting cap: depth ≤ 1. A pipeline-stage subagent may spawn at most one level of further subagents, and only a read-only `Explore` for lookups. No `stage-agent → spawn → spawn` chains.
4. Sub-agent return = final artifact path + one-paragraph delta, not a running commentary.
5. Commit between stages, auto-advance. The orchestrator auto-chains stages — no manual `/clear` or continue needed except at human gates.

## Human profile

- **Pipeline operator:** `developer`
- **Operator technical profile:** `developer` — comfortable with git, terminals, code review, and technical vocabulary; may drive some tooling directly.
- **Domain expert available?** `yes-inline` — the operator authored the Jacquard v1 pipeline and the v2 design blueprint; Stages 01 and 03 run interactively.
- **Expert's domain:** Designed and built Jacquard v1; authored the Jacquard v2 ("caramel") design blueprint (rev. 3, core-first).
- **Expert's availability pattern:** Available inline, interactive.

## Non-negotiables (project-specific)

Each adds to the pipeline invariants above and may not weaken them. Drawn from the
blueprint §5 (Core principles) and §1 (the design test).

1. **State lives in files, never in context.** Markdown on disk, git-versioned, agent- and human-readable; any context window can be cleared with zero loss. — _auditable via: project state fully reconstructable from files alone after a context wipe._
2. **Cite-or-flag.** The coder cites a verified finding or mints a visible assumption; no silent domain invention. — _auditable via: every domain-critical code unit links to a finding (`implemented_by`) or a flagged `assumption`._
3. **Gates are mechanical.** A stage advances because a validator passed (tests green, schema valid, citations complete, reviewer verdict present) — not because a prompt said so. — _auditable via: each gate has a deterministic check that can fail._
4. **No long-lived orchestrator.** Fresh thin coordinator per phase; coordinators route and never edit files; handoff files are the only carry-over. — _auditable via: no coordinator commit touches application code._
5. **Build-time payoff test.** Every feature must make the next slice of domain code more correct, or cheaper for a human to verify, *at build time*. Ship-time-only payoffs (audit, provenance, traceability) are byproducts — kept only if nearly free, never drivers of schema, roadmap, or pitch. — _auditable via: each accepted feature traces to a build-time correctness/verifiability gain._
6. **Correctness is measured, not assumed.** The knowledge-layer thesis is taken as an accepted premise (prior evidence: Jacquard v1, IfcOracle), so Phase 0 does **not** gate Phase 1 — _decision at Stage 00.5, see intake-qa Q7_. The 3-arm ablation (vanilla / prose-dump / atomic-findings) is still built and run as a **benchmark** that quantifies the knowledge layer's correctness delta, captured as published evidence rather than a blocking gate. — _auditable via: the ablation benchmark and its result exist in `specs/` before v2 is positioned on the correctness claim._
7. **Stages are reusable units, not a hardcoded chain.** This is what makes the Mode B warm loop possible. — _auditable via: each stage is invocable standalone with clean inputs/outputs._
8. **Free for every user.** caramel the software is free and open-source: no license, subscription, or hosted-service fee, and **no paid dependency may be required to run the core.** Inference runs on the user's own LLM credentials (**BYOK**); the LLM backend is abstracted so a **local-model path (Ollama/llama.cpp)** can be added later for true $0 inference without a rewrite (designed-for in v1, shipped later). Every paid external service (FutureHouse hosted API, OpenAlex above free volume, Kosmos) must be **strictly optional, off by default**, and reachable only when a user opts in with **their own API key or eligibility** (e.g. FutureHouse's free academic tier). — _auditable via: a fresh user with only a free/local LLM and no paid API keys can run the full pipeline end to end._

## Integration context

- **Upstream data sources:** Domain literature (academic papers, standards, client requirements) supplied as input materials; the free **Semantic Scholar / arXiv** APIs as the default, works-for-everyone discovery path; the **FutureHouse API** for life-science/chemistry discovery as an **opt-in accelerator** — caramel prompts the user for their own FutureHouse key or academic eligibility (free tier) and only enables it if supplied; an LLM provider for generation and agentic research — **Claude (Agent SDK) by default, but the backend is abstracted (BYOK)** so a user can supply their own key or point at a local Ollama/llama.cpp model.
- **Downstream consumers:** The generated target project's code, tests, and specs; plain-language milestone reports for the operator; (deferred) the comprehension-first interface that reads the knowledge layer.
- **Data formats / types:** Markdown with thin typed YAML frontmatter (**FINDINGS-SPEC v0.1** — the contract); git history; `graph/graph.json` (deferred — Appendix A, only if the graph engine is ever unlocked).
- **Existing systems it must coexist with:** Composable *outward* — the knowledge layer and research stage must work standalone as skills inside Superpowers / Spec Kit / vanilla Claude Code. Runs on developer local machines alongside Claude Code.
- **Deployment environment:** Local developer environment / CLI. **No server in the core.**

## Tech-stack locks

Hard constraints are set by the blueprint's non-goals; language/runtime are deferred to Stage 02.

- Language: **Python** (committed at intake Q6 — testable library core + thin CLI wrapper; version/tooling pinned at Stage 02)
- Runtime: _TBD — Stage 02_
- Framework: _TBD — Stage 02_
- Database: **none — locked.** No graph database, no vector DB. Files + git + dependency-closure over frontmatter only.
- LLM provider: **Claude (Agent SDK)** — default backend; but the backend is **abstracted (LiteLLM-class / BYOK)** so users supply their own key or point at a local Ollama/llama.cpp model. No provider lock, no mandatory paid service (non-negotiable #8). Specific SDK/abstraction pinned at Stage 02.
- Deployment target: local CLI / developer machine.
- _Note:_ Graphify (MIT, NetworkX + Tree-sitter) is the named substrate to adopt **only if** the graph engine (Appendix A) is ever unlocked — never rebuilt. Deferred, not a core lock.

## Compliance / legal constraints

- No regulatory regime binds **caramel itself** — it stores only project files locally and sends nothing externally except chosen LLM/research API calls. Regulated-domain support (HIPAA, GDPR, compliance) is a **use case the tool serves**, not a constraint on the tool's own build.
- **License:** Apache-2.0 (inherited from Jacquard v1). Any added dependency must be license-compatible with Apache-2.0.

## Non-goals

Explicit anti-features (blueprint §13). Stage 04 will not design for these.

- **No silent regeneration of implementation code from knowledge.** Knowledge changes regenerate tests/specs and emit classified, human-approved proposals; architectural-class changes always escalate to a human design gate.
- **No audit-driven design.** Pins/audit/belief-history are byproducts; never justify a schema or roadmap choice by them.
- **No graph database, no vector DB, no server** in the core.
- **No ontology maximalism.** Fixed small node/edge sets (6 node types, 6 edge types, 5 provenance kinds), versioned, usage-driven evolution. No OWL/RDF/SHACL.
- **No line-level provenance.** Function/module granularity marks the domain-critical boundary.
- **No monolithic pipeline.** Stages are reusable units (this is what makes Mode B possible).
- **No improvised mid-build blocking prompts.** Interaction is at declared checkpoints and phase boundaries.
- **No competing on orchestration.** Superpowers/GSD/Spec Kit won that; caramel wins on the verified knowledge layer they can't retrofit.

## Revision history

| Date | Change | Reason |
|---|---|---|
| 2026-06-12 | Initial | Stage 00 |
| 2026-06-12 | Phase 0 demoted from hard gate to deferred benchmark; language set to Python; intake Q&A resolved | Stage 00.5 intake decisions |
| 2026-06-13 | Added non-negotiable #8 (free for every user: free+OSS, BYOK, local-model-later, paid services opt-in only); FutureHouse reframed as opt-in accelerator; LLM backend abstracted/BYOK | Stage 01 close — build-vs-integrate + free-for-everyone constraint |
