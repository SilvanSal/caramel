# Constitution: Caramel (Jacquard v2)

_Created: 2026-06-12 · Last updated: 2026-06-12_
_Active feature slug: `knowledge-core` — set at Stage 03 (Conception), 2026-06-13_

> Current operator decisions live in `specs/current-decisions.md`. If this constitution or
> older research artifacts conflict with that file, `specs/current-decisions.md` wins until
> the next formal constitution revision.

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

**Two value pillars:** (1) **catch the silent residual** — domain errors that compile,
run, and pass generic tests but are wrong (e.g. a 3× CFL error, a 10× clinical volume);
(2) **cost-democratization** — the knowledge layer lets a *cheaper/smaller model* reach
frontier-grade domain correctness, so correctness is not gated behind frontier-API spend
(most users are on ~$25/mo subscriptions). Pillar (2) is what makes the thesis **durable
as base models improve**: caramel does not bet against scaling, it bets that affordable
access to frontier-grade *domain correctness* lags raw frontier capability.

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
5. **Payoff test (revised 2026-07-04).** Every feature must make the next slice of domain work more correct, cheaper to verify, or more reviewable. **Audit trails are a first-class value pillar** — which claim, clause, source, or assumption backed each decision is part of what the product sells, no longer a byproduct. — _auditable via: each accepted feature traces to a correctness, verifiability, or reviewability gain._
6. **Correctness is measured, not assumed — eventually (revised 2026-07-04).** Rigorous benchmark measurement is deferred, not deleted: real-world projects working end-to-end come first; scientific benchmarking returns later as validation, never as a precondition to build. Until measured results exist, public claims stay correspondingly modest. — _auditable via: correctness/cost-democratization claims either trace to measured results or are explicitly labelled unvalidated._
7. **Stages are reusable units, not a hardcoded chain.** This is what makes the Mode B warm loop possible. — _auditable via: each stage is invocable standalone with clean inputs/outputs._
8. **~~Free for every user~~ — SUSPENDED 2026-07-04.** Caramel is **closed source, startup-first** (operator decision, `specs/current-decisions.md` §0). Open-sourcing later remains possible; the reverse is not. What survives as engineering practice: the LLM backend stays abstracted (LiteLLM-class, BYOK-capable, local-model path feasible) and no paid external service becomes a hard core dependency — but these are architecture choices now, not an OSS commitment. — _auditable via: no provider hardcoding; paid services remain optional at the code level._

## Integration context

- **Upstream data sources:** Domain literature (academic papers, standards, client requirements) supplied as input materials; the free **Semantic Scholar / arXiv** APIs as the default, works-for-everyone discovery path; the **FutureHouse API** for life-science/chemistry discovery as an **opt-in accelerator** — caramel prompts the user for their own FutureHouse key or academic eligibility (free tier) and only enables it if supplied; an LLM provider for generation and agentic research — **Claude (Agent SDK) by default, with a v1 local-model path (Ollama/llama.cpp)**; the backend is abstracted (BYOK) so cloud-key and local are both first-class. **Inputs are not limited to academic papers** — industry spec reports, standards (ISO/IEEE), regulatory texts, and client requirement docs are first-class source materials (the discovery layer is academic-specific; ingestion/typing/routing is source-agnostic).
- **Downstream consumers:** The generated target project's code, tests, and specs; plain-language milestone reports for the operator; (deferred) the comprehension-first interface that reads the knowledge layer.
- **Data formats / types:** Markdown with thin typed YAML frontmatter (**FINDINGS-SPEC v0.1 under revision** — baseline schema pending the v0.2 validation pass); git history; `graph/graph.json` (deferred — Appendix A, only if the graph engine is ever unlocked).
- **Existing systems it must coexist with:** Composable *outward* — the knowledge layer and research stage must work standalone as skills inside Superpowers / Spec Kit / vanilla Claude Code. Runs on developer local machines alongside Claude Code.
- **Deployment environment:** Local developer environment / CLI. **No server in the core.**

## Tech-stack locks

Hard constraints are set by the blueprint's non-goals; language/runtime are deferred to Stage 02.

- Language: **Python** (committed at intake Q6 — testable library core + thin CLI wrapper; version/tooling pinned at Stage 02)
- Runtime: _TBD — Stage 02_
- Framework: _TBD — Stage 02_
- Database: **none — locked.** No graph database, no vector DB. Files + git + dependency-closure over frontmatter only.
- LLM provider: **Claude (Agent SDK)** — default backend; but the backend is **abstracted (LiteLLM-class / BYOK) with a v1 local-model path (Ollama/llama.cpp)** — both first-class from day one. No provider lock, no mandatory paid service (non-negotiable #8). Specific SDK/abstraction committed by the Architect at Stage 04.
- Deployment target: local CLI / developer machine.
- _Note:_ Graphify (MIT, NetworkX + Tree-sitter) is the named substrate to adopt **only if** the graph engine (Appendix A) is ever unlocked — never rebuilt. Deferred, not a core lock.

## Compliance / legal constraints

- No regulatory regime binds **caramel itself** — it stores only project files locally and sends nothing externally except chosen LLM/research API calls. Regulated-domain support (HIPAA, GDPR, compliance) is a **use case the tool serves**, not a constraint on the tool's own build.
- **License:** Apache-2.0 (inherited from Jacquard v1). Any added dependency must be license-compatible with Apache-2.0.

## Non-goals

Explicit anti-features (blueprint §13). Stage 04 will not design for these.

- **No silent regeneration of implementation code from knowledge.** Knowledge changes regenerate tests/specs and emit classified, human-approved proposals; architectural-class changes always escalate to a human design gate.
- ~~**No audit-driven design.**~~ **Revised 2026-07-04:** audit trails are a first-class value pillar (see non-negotiable #5). Belief-history/pin machinery still must not drive schema complexity on its own, but reviewable audit output is a legitimate design driver.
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
| 2026-06-13 | Added non-negotiable #8 (free for every user: free+OSS, BYOK, **v1 Ollama local path**, paid services opt-in only); FutureHouse reframed as opt-in accelerator; LLM backend abstracted/BYOK; **non-academic inputs (industry spec reports/standards/regulatory) made first-class** | Stage 01 close — build-vs-integrate + free-for-everyone + Ollama-now + industry-flexibility |
| 2026-06-13 | Passed Opus 4.8 concept/moat critique (PASS-WITH-CONDITIONS); added **cost-democratization** as 2nd value pillar; Phase-0 ablation reinstated as a cheap SciCode-native pre-Phase-1 step; `verified` decided tiered (auto default + **optional** expert tier) | Critic gate — conditions resolved |
| 2026-06-13 | Current operator decisions moved to `specs/current-decisions.md`; manual Phase-0 ablation no longer blocks implementation; FINDINGS-SPEC v0.1 marked under revision pending v0.2 validation research | Context harmonization before knowledge-validation research |
| 2026-07-04 | #8 (free/OSS) suspended — closed source, startup-first; #5 revised — audit trails promoted to first-class value pillar; #6 revised — rigorous benchmarking deferred behind real-world projects; "no audit-driven design" non-goal revised accordingly | Operator decisions 2026-07-04 (`specs/current-decisions.md` §0) |
