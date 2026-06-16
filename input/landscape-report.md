# The Agentic Pipeline Landscape - Reassessed from the Jacquard v2 Core

> 🗄 **SUPERSEDED (2026-06-16).** Consolidated into the canonical [competitor-landscape.md](../specs/strategy/competitor-landscape.md). Kept in `input/` because sealed Stage-03 artifacts reference it — do not move.

_Companion to the Jacquard v2 Blueprint (rev. 3). Figures and status as of mid-2026. Each entry: what it is, what it proved that we adopted, where it stops short of our thesis, and our relationship to it._

**Sharpened competitive thesis:** "KG + coding agent" is becoming obvious. Caramel's moat is not having a graph; it is the private warrant engine that decides what a coding agent may rely on, routes only eligible claims, and mechanically checks whether the diff honored them.

-----

## Superpowers (obra / Jesse Vincent)

**What it is:** The category leader in methodology enforcement for Claude Code: roughly 147k stars in the earlier Stage-01 scan, distributed via the official plugin marketplace. Skills auto-trigger as mandatory workflows (brainstorm -> plan -> TDD -> subagent dispatch -> review) rather than suggestions; works across Claude Code, Cursor, Codex, Gemini CLI and others.

**What it proved, and we adopted:** Skills as the delivery mechanism; auto-triggering as the answer to "the orchestrator forgot to read the stage file"; graceful degradation (small task -> small subset of skills), which informed the two-mode design.

**Where it stops short of the thesis:** It enforces process discipline, not knowledge correctness. Nothing in it knows whether the domain claim behind the code is true, contested, or hallucinated. Its known failure modes also shaped caramel by negation: community complaints of over-engineering everything, and interactive Q&A that blocks builds mid-flight. That is why caramel's checkpoints are declared, not improvised.

**Relationship:** Host ecosystem, not rival. The research/knowledge skill pack should run inside Superpowers. Honest threat assessment: Superpowers could add a research skill in a weekend; what it cannot cheaply retrofit is the findings ontology, routing closure, and comprehension interface built on them. Guard that gap with research depth, not orchestration features.

## GSD - Get Shit Done

**What it is:** Large context-engineering/spec workflow project; the best-engineered answer to context rot. Fresh orchestrator per phase, orchestrators never touch files, state persisted to disk as markdown, atomic commit per task, goal-backward verification ("what must be TRUE?"), and a framework test suite.

**What it proved, and we adopted:** Most pipeline mechanics are GSD patterns, openly borrowed: state-in-files, per-phase coordinators, atomic commits, goal-backward review, and framework-tests-itself. Its core maxim ("complexity lives in the file system, not the context window") is caramel principle #1.

**Where it stops short:** GSD manages context health; it has no notion of whether the content flowing through that healthy context is domain-correct. It optimizes the pipes; caramel verifies the water.

**Relationship:** Pattern source and possible host. No rivalry: different layer of the stack.

## GitHub Spec Kit

**What it is:** Vendor-backed mindshare giant for spec-driven development. At the 2026 GitHub scan it showed roughly 112k stars. Its README frames spec-driven development as specifications becoming executable rather than disposable scaffolding.

**What it proved, and we adopted:** Spec-first and eval-first framing; the constitution idea echoes in hard-capped, versioned FINDINGS-SPEC. Maximum portability as a distribution philosophy.

**Where it stops short:** A spec records what the team decided; it carries no machinery for whether the decision rests on verified domain knowledge. Specs written on hallucinated premises are faithfully implemented wrong. Caramel sits one layer beneath: findings justify specs.

**Relationship:** Compatible standard. The knowledge layer can feed Spec Kit specs; "Jacquard findings -> Spec Kit constitution" is a plausible integration story for users standardized on it.

## OpenSpec

**What it is:** Lightweight spec-driven development for AI coding assistants; still a strong brownfield/change-management reference. Its public repo showed roughly 54k stars in the 2026 GitHub scan. It uses a proposal -> apply -> archive pattern with specs as current truth and changes as delta proposals.

**What it proved, and we adopted:** Mode B warm-loop change management is close to OpenSpec's model: `changes/` proposals as the only path to code modification, matching the UI rule that writes go to knowledge and decisions, not code.

**Where it stops short:** Delta specs track what is changing, not why it is true. No claim-level provenance, entailment, contradiction handling, or cite-or-flag gate.

**Relationship:** Pattern source for the warm loop, with the knowledge layer underneath.

## BMAD-METHOD

**What it is:** Multi-role agent team across the SDLC (PM, architect, UX, dev, QA). The closest analogue to original Jacquard's shape.

**What it proved:** Multi-role agent teams can work at adoption scale. Original Jacquard's instinct was not wrong.

**Where it stops short / cautionary value:** Widely criticized as heavy; the ceremony tax is real. BMAD is the timeline where Jacquard kept its 11-stage monolith.

**Relationship:** Cautionary tale, occasionally a pattern source for role design.

## Tessl

**What it is:** Commercial spec/skill registry with published before/after benchmarks.

**What it proved, and we adopted:** Evidence as the adoption currency. The "publish the benchmark delta" stance is the Tessl norm applied to caramel itself.

**Relationship:** Norm-setter and possible future registry channel for domain finding packs.

## Adjacent, not competitors

**FutureHouse / PaperQA2:** Research-excellence reference: agentic literature retrieval, citation-graph traversal, and continuous contradiction detection. Source of the research bar and optional delegation target for life-science discovery.

**Graphify:** MIT-licensed markdown/code -> NetworkX knowledge-graph extraction (Tree-sitter ASTs + LLM concept extraction). Deferred to Appendix A: the core needs only dependency closure over frontmatter, but if global graph views are unlocked, Graphify is adopted, never rebuilt.

-----

## 2026 GitHub Scan: Spec, Memory, And Proof Projects

_Added 2026-06-13 from a free public GitHub search pass. Purpose: not a full teardown, but a positioning check before publishing caramel. Important finding: the field is crowded around spec-driven workflow, agent memory, and proof-of-done; it is still thin around source-entailment-checked domain claims routed into code/test generation._

### Spec-Driven Workflow Wave

**GitHub Spec Kit:** The mindshare giant. Threat: it owns the generic "spec-first AI coding" phrase. Gap: specs still do not validate whether their domain premises are true, contested, or invented.

**OpenSpec:** Strong lightweight brownfield/change workflow. Gap: no claim-level evidence, entailment, contradiction lifecycle, or cite-or-flag gate.

**GSD / get-shit-done:** Strong on state-in-files and context discipline. Gap: protects context health, not domain truth.

**Shotgun:** Codebase-aware spec generation and staged PR planning. It reads the codebase, researches, specifies, plans, tasks, and exports instructions for coding agents. Gap: strong "research before code" overlap, but no visible atomic domain-claim ontology or source-entailment gate.

**Other workflow kits:** `spec_driven_develop`, `spec-workflow-mcp`, `claude-code-spec-workflow`, `cc-sdd`, `pilot-shell`, `moai-adk`, `flow-next`, `smart-ralph`, `leanspec`, `mini-spec-kit`, `fab-kit`, `tracerkit`, and `specmint-core` all reinforce the same conclusion: spec-driven orchestration is becoming commodity. Do not compete there except through compatibility.

### Verified Memory / Code Graph Systems

**Kage:** Small but strategically important. It markets verified memory for coding agents: validates citations on write, withholds stale memory on recall, grounds memory to a code graph, and stores reviewable plain files. This is adjacent to caramel's trust model and worth a deeper read before public launch. Gap: memory is grounded to current code; caramel's differentiator is domain claims grounded to external sources, routed into code/test generation.

**MegaMemory, tokensave, rtfm, chizu, navegador, memex, agent-recall, plex, CodeStory:** Local knowledge graph, retrieval, and persistent memory systems for coding agents. Threat: they may become the substrate for routing/search. Gap: most index code/docs/memory, not verified domain claims with source entailment and contradiction lifecycle. Relationship: possible integration substrate, not primary competitor.

### Claim, Research, And Proof-Adjacent Small Projects

**wheat:** The closest philosophical neighbor found in the scan. It turns AI-assisted research into typed, evidence-graded claims, catches contradictions, flags weak evidence, checks coverage, and blocks brief compilation until issues are resolved. Threat: it already owns part of the "claims + conflicts + compilation" story. Gap: it validates decision/research briefs, not per-slice code generation against verified domain claims.

**Proof Loop:** Repo-local protocol for AI coding agents that freezes acceptance criteria, separates builder/verifier roles, records proof artifacts, and refuses "done" until every criterion has a fresh PASS verdict. Threat: strong proof discipline and a very legible small protocol. Gap: verifies task completion, not truth of the domain claims code depends on.

**proofrun, wicked-garden, musts, synrail, coding-agent-reliability:** "Proof not claims" / false-green / validation-loop projects. These strengthen the market signal that agent completion claims need mechanical evidence. Gap: they focus on done-claims and quality gates, not source-backed domain knowledge.

**scientific-grounding:** Tiny single-file style project that teaches agents scientific-method grounding. Good signal for demand, not yet a system-level threat.

**knowledge-distillery:** Tiny but name-adjacent: "verified knowledge to AI coding agents." Worth watching because the phrasing overlaps caramel's positioning, but no evidence yet that it has FINDINGS-SPEC-like claim routing or entailment.

**yalla:** Self-grounding autonomous coding pipeline with proof contract, project knowledge base, and eval harness. Worth a later skim as a small proof-contract pipeline, but not currently a domain-claim ontology competitor.

### Deep Read: Three Closest Projects

**wheat (`grainulation/wheat`):** Closest conceptual neighbor. It has typed claims, evidence tiers, conflict detection, weak-evidence warnings, coverage checks, and guard rails that can block stale/broken research output. This is real overlap with caramel's "claims before conclusions" story, especially around research briefs. It is less threatening to the core moat because its unit of output is a decision/research brief, not a code-generation contract. The visible model does not appear to ask whether a domain claim is entailed by a quoted source passage, whether that claim is implemented by a specific slice, or whether generated tests preserve that claim. Treat wheat as a positioning warning: caramel should not pitch itself as generic AI research organization. Pitch it as source-entailment-checked knowledge that constrains coding agents.

**Kage (`kage-core/Kage`):** Best operational reference for trust mechanics. Its write-time citation checks, recall-time stale evidence suppression, PR-time staleguard, plain repo files, and packet lifecycle are directly useful design patterns. The key distinction is grounding target: Kage verifies memory against the current codebase; caramel verifies domain knowledge against external evidence, then routes it into code/test obligations. Kage is therefore more adjacent substrate than direct competitor. It may become an integration point if caramel wants code-aware invalidation later. Constraint: GPL-3.0-only means learn from the public behavior and documentation, but do not copy code or embed it into an Apache/permissive caramel core.

**knowledge-distillery (`ether-moon/knowledge-distillery`):** Closest naming/positioning collision: "verified knowledge to AI coding agents." Architecture is meaningfully different: raw history archive, AI distillation pipeline, SQLite knowledge vault, and a `knowledge-gate` CLI that exposes only curated facts/anti-patterns. The most important divergence is epistemic: it intentionally avoids confidence scores and hedging, while caramel needs contested, partial, assumption, contradiction, and evidence-gap states. This makes it less aligned with the knowledge-code ontology, but it validates that the phrase "verified knowledge for agents" is becoming obvious. Watch it for messaging collision, not architecture adoption.

### Neo4j / GraphRAG Competitor Class

_Added 2026-06-13 after a focused scan of Neo4j GraphRAG, MCP, and recent GraphRAG research._

**What this competitor really is:** not "Neo4j the database" alone, but the emerging enterprise pattern: put documents/chunks/entities/relationships/embeddings into a graph database, expose it through GraphRAG retrievers and MCP tools, and let coding/research agents query it. Neo4j now has first-party GraphRAG for Python, vector retrievers, vector+Cypher retrievers, KG construction pipelines, an online LLM Knowledge Graph Builder, and official/Labs MCP servers that let agents inspect schema, run Cypher, write graph data, run graph algorithms, and use Neo4j as memory. Sources: [Neo4j GraphRAG Python](https://neo4j.com/docs/neo4j-graphrag-python/current/), [Neo4j GraphRAG package guide](https://neo4j.com/developer/genai-ecosystem/graphrag-python/), [Neo4j LLM Knowledge Graph Builder](https://neo4j.com/developer/genai-ecosystem/llm-graph-builder/), [Neo4j MCP integrations](https://neo4j.com/developer/genai-ecosystem/model-context-protocol-mcp/).

**Why it is dangerous:** this stack gives enterprise buyers the obvious answer to "we need knowledge-grounded agents." It has mature infra, graph visualization, graph analytics, vector search, Cypher, cloud hosting, MCP integration, and a large consulting ecosystem. It also looks legible to CTOs: "our knowledge lives in Neo4j; agents query it." Recent work shows the pattern is credible in adjacent hard domains: technical-literature GraphRAG over large paper corpora, financial/public-registry GraphRAG with deterministic strong nodes plus LLM weak nodes, PDE/FEM agents using a Neo4j GraphRAG knowledge base for material properties and failure patterns, sustainability standards KGs with expert-guided draft-to-certified promotion, and codebase KGs for issue resolution. Sources: [TechGraphRAG](https://arxiv.org/abs/2606.01613), [Agentic GraphRAG for registries](https://arxiv.org/abs/2605.18770), [PDE-Agents](https://arxiv.org/abs/2606.07850), [SSKG Hub](https://arxiv.org/abs/2603.00669), [Prometheus codebase KG](https://arxiv.org/abs/2507.19942).

**Where Neo4j/GraphRAG stops short of caramel:** it provides a powerful substrate for connected retrieval, but the substrate does not define the epistemic contract. A graph can store extracted entities and relationships without proving that an atomic claim is entailed by a cited source passage. It can retrieve related chunks without deciding whether a finding is `verified`, `partial`, `neutral`, `contradict`, `assumption`, `dirty`, or `superseded`. It can expose graph memory to agents without forcing generated code to cite verified domain claims or flag assumptions. Put sharply: Neo4j is excellent at "what is connected to what?" caramel is about "what may this coding agent rely on, and what must the code/test diff honor?"

**The close-call competitor shape:** a Neo4j-backed vendor could build a vertical "verified domain KG for coding agents" by adding claim atomization, source entailment, confidence basis, contradiction lifecycle, route packets, and code gates on top of Neo4j. That would be directly competitive. The risk is not the database; the risk is an application layer that copies caramel's knowledge-code contract while using Neo4j as storage. SSKG Hub is the warning sign: expert-guided draft/certified KGs with provenance are already natural in standards-heavy domains. Prometheus is the code-side warning sign: repository-as-KG retrieval is already being applied to software issue resolution.

**Caramel response:** do not compete with graph databases. Compete as the private managed epistemic layer. Neo4j, Memgraph, TigerGraph, Kuzu, or a file-derived NetworkX graph can all be storage/index substrates. The moat is the typed claim lifecycle plus code/test enforcement:

1. atomic domain claim, not arbitrary entity/relation triple
2. passage-to-claim entailment, not just chunk provenance
3. confidence derived from evidence record, not similarity/retrieval score
4. contradiction/retraction propagation, not only graph traversal
5. per-slice route packets, not open-ended Cypher access
6. cite-or-flag code gate, not Q&A over a graph
7. stale-evidence suppression at use-time, not only graph ingestion
8. private accumulated project/domain memory, not a user-visible graph schema

**Architecture implication:** keep the local v1 graph as files plus in-memory traversal because that is the best five-minute core and avoids "you need Neo4j first" friction. For startup/product, allow a future managed backend to use Neo4j or another graph database internally, but never make "bring your Neo4j graph" the main product surface. If an enterprise already has Neo4j, integrate by importing/exporting route-relevant claims or reading approved graph slices; do not expose caramel's internal ontology as a Neo4j schema the customer can clone.

**Positioning line:** "Neo4j gives agents connected knowledge. Caramel gives agents warranted knowledge they are allowed to use in code."

#### Deeper Substrate Decision: Should caramel use Neo4j/GraphRAG?

Short answer: **not for the local v1 core; possibly yes for a private managed backend.**

Neo4j/GraphRAG would be more potent than files+NetworkX in specific dimensions:

- **Scale and query power:** Cypher, indexes, vector search, graph algorithms, and persistent graph storage are better once a project has many thousands/millions of nodes, cross-project memory, or nontrivial graph analytics.
- **Hybrid retrieval:** Neo4j's GraphRAG package combines KG construction, vector retrievers, vector+Cypher retrievers, and vector database integrations. That is stronger than hand-built local traversal for exploratory retrieval, multi-hop search, and "show me related evidence" workflows.
- **Enterprise legibility:** many CTOs already understand Neo4j/Aura, access control, hosted databases, visualization, backups, connectors, and vendor support. "Your knowledge graph lives in our managed Neo4j/Aura layer" is easier to sell to some enterprises than "we rebuild a graph from Markdown each run."
- **MCP and agent integration:** Neo4j's MCP ecosystem lets agents inspect schemas, execute read/write Cypher, run graph algorithms, and use Neo4j as memory. That makes it a natural substrate for persistent-agent loops.
- **Visualization and debugging:** graph explorers, Bloom-style visual tools, and schema inspection can make a complex project knowledge graph easier to audit internally.
- **Cross-project/product memory:** a managed graph backend can support multi-tenant memory, project-to-project transfer, domain packs, benchmark corpora, and provider-side telemetry in ways a purely local file graph cannot.

But those advantages are not v1-critical, and they come with strategic and product costs:

- **Onboarding friction:** requiring Neo4j makes the five-minute demo heavier and less magical.
- **Wrong abstraction risk:** Neo4j optimizes storage/query of connected data; caramel's hard part is the warrant model: entailment, confidence basis, contradictions, route eligibility, stale evidence, and cite-or-flag.
- **Schema exposure risk:** putting caramel's internal ontology into a user-visible Neo4j schema makes the moat easier to reconstruct.
- **Agent overreach risk:** MCP/Cypher access can let agents browse or mutate too much unless caramel mediates all route/gate operations.
- **Source-of-truth drift:** a persisted graph can diverge from files, git state, source excerpts, and code unless invalidation is extremely disciplined.
- **Licensing/ops gravity:** Neo4j introduces database operations, cloud cost, edition/licensing questions, and enterprise procurement dynamics before the core mechanism is proven.

The clean architecture is therefore layered:

1. **Local v1 / demo:** Markdown/YAML files are truth; in-memory graph rebuilt every run; zero DB; deterministic gates. This proves the epistemic contract quickly.
2. **Private managed product:** caramel may internally use Neo4j/GraphRAG or another graph DB as an implementation detail for scale, search, analytics, and cross-project memory.
3. **Enterprise integration:** if a customer already has Neo4j, caramel can ingest approved graph slices or export audit/claim projections, but all route/gate decisions still go through caramel's warrant layer.

Decision rule:

- Use files+NetworkX when the task is verification, route eligibility, local reproducibility, and a five-minute core.
- Use Neo4j/GraphRAG when the task is large-scale retrieval, visual exploration, cross-project memory, domain-pack analytics, or enterprise integration.
- Do not expose the internal claim ontology as a customer-owned Neo4j schema until the company has decided that the protocol is meant to become public.

Potential private managed backend shape:

```text
User repo/files/docs
    -> caramel ingestion and entailment service
    -> private managed claim graph / evidence graph (Neo4j optional)
    -> route packet API
    -> coding agent
    -> cite-or-flag gate
    -> audit report
```

In that shape, Neo4j increases potency and expandability without becoming the product. The user buys caramel's warranting and enforcement layer, not a graph database.

### 2026 Hard-Domain Coding Update: The Moat Is Narrower Than "KG For Agents"

_Added 2026-06-13 after a targeted scan for domain-specific coding, codebase KGs, stale agent memory, and formal-verification KGs._

The competitive field is moving quickly toward knowledge graphs for agents. The important update is not that caramel should become more graph-shaped. The update is that "knowledge graph plus coding agent" is already an obvious architecture, so caramel's moat must be the narrower warrant layer that decides what an agent is allowed to rely on and then checks whether the diff honored it.

**DomAgent:** a direct warning shot for domain-specific code generation. DomAgent combines top-down knowledge-graph reasoning with bottom-up case-based reasoning to improve domain-adapted code generation, and its authors report strong gains on DS-1000 plus real truck-software tasks. Its public repo is currently small but strategically important because it names the same pain: generic models underperform when code depends on specialized domain knowledge. Source: [DomAgent paper](https://arxiv.org/abs/2603.21430), [DomAgent repo](https://github.com/Wangshuaiia/DomAgent). Gap versus caramel: retrieval and adaptation, not source-entailment-checked claim lifecycle, contradiction status, per-slice route eligibility, and cite-or-flag diff gating.

**Grounded Code Development for Research:** this paper states almost caramel's problem statement for scientific domains: coding agents lack up-to-date specialized knowledge, and niche experts cannot keep fine-tuning or embedding new findings. Its proposed open implementation points at uploaded documents, research repositories, technical documentation, and editor workflow enforcement. Source: [On Accelerating Grounded Code Development for Research](https://arxiv.org/abs/2604.19022). Gap versus caramel: grounded access and workflow rules are not enough; the product must prove which atomic claims are warranted, which claims are dirty, and which code/test obligations follow.

**Verification-centric KGs:** "Knowledge Graphs, the Missing Link in Agentic AI-based Formal Verification" uses a KG over requirements, RTL structure, signals, assumptions, properties, diagnostics, counterexamples, and coverage to generate and refine SystemVerilog assertions. Source: [formal-verification KG paper](https://arxiv.org/abs/2605.06434). This is a close conceptual pattern: domain structures, formal-tool feedback, and agent loops can become a traceable graph. Gap versus caramel: it is a vertical formal-verification workflow; caramel's opportunity is a horizontal warrant contract for hard-domain code generation, not one assertion-synthesis pipeline.

**Codebase KGs are getting strong:** Prometheus turns a repository into a unified KG with memory-enhanced navigation for issue resolution and reports strong SWE-bench style performance. RepoDoc builds a RepoKG for documentation generation and incremental updates. Sources: [Prometheus](https://arxiv.org/abs/2507.19942), [RepoDoc](https://arxiv.org/abs/2604.26523). Gap versus caramel: these systems understand code structure and change impact. They do not validate external domain truth before code is written. Caramel should eventually integrate codebase graph signals, but the original moat remains external evidence -> atomic claim -> route packet -> code/test obligation -> gate.

**Stale memory is now a benchmarked failure mode:** STALE shows that agents often retrieve updated evidence but still act on outdated assumptions, with the best evaluated model only reaching 55.2% overall accuracy across its state-resolution tests. Source: [STALE](https://arxiv.org/abs/2605.06527). This reinforces caramel's stale/dirty/superseded lifecycle. The moat is not "remember more"; it is "refuse to route stale or contradicted knowledge into code."

**Competitive conclusion:** the world is converging on three commodities:

1. graph-backed retrieval over docs/code
2. agent workflow enforcement
3. memory across long-running tasks

Caramel should not compete by being a generic version of any of those. It should compete by making the hidden epistemic contract explicit and enforceable:

1. Is the claim atomically stated?
2. Is the claim entailed by a locally stored source passage?
3. Is its confidence basis derived from evidence, not retrieval score?
4. Is it contradicted, dirty, stale, assumption-only, or superseded?
5. Is it eligible for this slice?
6. What code/test obligation does it impose?
7. Did the generated diff cite or satisfy that obligation?

If a competitor implements those seven questions with hard gates, they are a real caramel competitor. If they only retrieve related knowledge into a coding agent, they are substrate, integration, or market education.

### Deep Read: Neo4j-Backed Competitors And Signals

_Added 2026-06-13 after a deeper public-code/news scan of Neo4j-backed agent, GraphRAG, memory, and codebase-KG systems._

This scan strengthens the prior conclusion: Neo4j is not just a database option. It is becoming the default enterprise substrate for graph-grounded agents. The direct threat is not "Neo4j stores a graph"; the direct threat is a vendor or open project that combines Neo4j retrieval, agent memory, codebase understanding, evidence scoring, and a code gate.

#### Neo4j Official Stack: Substrate Threat

**Public signal:** Neo4j now ships or hosts almost the whole GraphRAG substrate: first-party `neo4j-graphrag-python`, LLM Knowledge Graph Builder, Neo4j MCP servers, NeoConverse, Aura, vector indexes, Text2Cypher, LangChain/LlamaIndex integrations, and GraphAcademy courses for building agents. The official GraphRAG Python repo had roughly 1.2k stars and 440 commits at scan time; LLM Graph Builder had roughly 4.8k stars and 1,356 commits; Neo4j MCP servers had roughly 961 stars, 250 forks, 52 releases, and an April 2026 `mcp-neo4j-cypher` release. Sources: [neo4j-graphrag-python](https://github.com/neo4j/neo4j-graphrag-python), [GraphRAG Python docs](https://neo4j.com/developer/genai-ecosystem/graphrag-python/), [LLM Graph Builder](https://github.com/neo4j-labs/llm-graph-builder), [Neo4j MCP](https://github.com/neo4j-contrib/mcp-neo4j), [Neo4j MCP guide](https://neo4j.com/developer/genai-ecosystem/model-context-protocol-mcp/), [NeoConverse](https://neo4j.com/developer/genai-ecosystem/neoconverse/).

**What it can do:** turn PDFs/text/web/YouTube/docs into Neo4j KGs, support schema-constrained extraction, chat over graph/vector/fulltext modes, expose graph schema/read/write Cypher to agents over MCP, store personal memory as a graph, manage Aura instances through agents, and deploy MCP servers over STDIO/SSE/HTTP.

**Why it matters:** a competent enterprise team can now assemble a "knowledge-grounded coding/research agent" with off-the-shelf Neo4j pieces. That means caramel cannot win by saying "we have a knowledge graph." The graph layer is already available, documented, and increasingly agent-native.

**Gap versus caramel:** Neo4j still offers storage, retrieval, graph construction, graph querying, and agent access. It does not define the warrant contract: atomic domain claims, passage-to-claim entailment, confidence basis, dirty/superseded lifecycle, per-slice route eligibility, code/test obligations, and cite-or-flag gates.

**Caramel response:** treat Neo4j as an optional managed backend or integration substrate later. Do not expose caramel's internal ontology as a user-visible Neo4j schema. Keep the user-facing product centered on route packets, assumptions, citations, and gate verdicts.

#### Prometheus / EuniAI: Strongest Code-Agent Threat

**Public signal:** Prometheus is no longer only a paper artifact. The GitHub repo redirected to `EuniAI/Prometheus`, with roughly 995 stars, 62 forks, 1,081 commits, GPL-3.0 community licensing plus commercial licensing, Docker/Neo4j/PostgreSQL setup, tests, docs, and a product-style README. The README positions it as an "AI-Powered Software 3.0 Platform," explicitly claims there is more beyond Lovable and Replit, and reports a November 2025 SWE-bench leaderboard signal. Sources: [Prometheus repo](https://github.com/EuniAI/Prometheus), [Prometheus paper](https://arxiv.org/abs/2507.19942).

**What it can do:** build a Tree-sitter AST and semantic code representation in Neo4j, run LangGraph state machines, classify issues, reproduce bugs, retrieve graph context, generate patches, validate with Docker-isolated execution, answer questions over codebases, and support multiple LLM providers.

**Why it matters:** Prometheus is the closest Neo4j-backed competitor on the coding-agent side. It owns "repository as knowledge graph for issue resolution" more directly than caramel does today. It also has public code, visible traction, and startup/product language.

**Gap versus caramel:** Prometheus is about codebase understanding and repair. It does not appear to validate external domain evidence into atomic claims before code is written, derive confidence from evidence, route domain claims as code/test obligations, or gate generated domain logic with cite-or-flag. It can make the agent better at navigating code; caramel should make the agent legally/epistemically allowed to rely on a domain premise.

**Caramel response:** do not compete on generic issue resolution or codebase-KG retrieval. Later, integrate codebase graph signals for impact analysis. Near-term, prove the thing Prometheus does not prove: same coding agent, same task, domain-wrong baseline, caramel prevents or flags the silent domain error.

#### PDE-Agents: Hard-Domain Vertical Proof

**Public signal:** PDE-Agents was submitted on June 5, 2026 and released code/evaluation artifacts in `MatPro-IFE/pde-agents`. The repo had roughly 109 commits, MIT license, and no stars at scan time, but it is unusually concrete: LangGraph orchestration, local LLMs, FEniCSx/DOLFINx, Neo4j, NeoDash, PostgreSQL, Redis, MinIO, document ingestion, simulation APIs, and benchmark modes. Sources: [PDE-Agents paper](https://arxiv.org/abs/2606.07850), [PDE-Agents repo](https://github.com/MatPro-IFE/pde-agents).

**What it can do:** automate PDE/FEM simulation workflows with Simulation, Analytics, and Database agents; use Neo4j GraphRAG for material properties, known failure patterns, prior run lineage, document chunks, embeddings, and similar-run retrieval; run ablations with KG On, KG Off, and KG Smart modes; seed materials/failure patterns/reference nodes; and store simulation run lineage.

**Why it matters:** this is a hard-domain proof that domain-specific agent systems can be made much stronger with graph-backed memory and prior-run retrieval. It also shows a subtle failure mode: naive KG tool use can hurt if it burns budget or times out; "KG Smart" warm-start injection beats always-querying. That is directly relevant to caramel route-packet design.

**Gap versus caramel:** PDE-Agents is a vertical FEM simulation system, not a general knowledge-code warrant layer. It does V&V for solvers and uses curated materials/failure patterns, but it does not expose a general passage-to-claim-to-code/test contract.

**Caramel response:** steal the lesson, not the product: route packets should be small, preselected, and task-specific. The agent should not be asked to browse a giant graph during the coding loop unless a failure or unknown material makes it necessary.

#### ElephantBroker: Verifiable Agent Memory Threat

**Public signal:** ElephantBroker was submitted March 26, 2026. The paper claims an open-source cognitive runtime built on Neo4j + Qdrant through Cognee, with evidence verification, lifecycle management, guardrails, an AI firewall, multi-org authority, dashboard oversight, and more than 2,200 tests. I did not find a public GitHub repo from normal search or the arXiv code links during this scan, so treat it as a high-concept research/product signal rather than a confirmed public-code competitor until the repo is located. Source: [ElephantBroker](https://arxiv.org/abs/2603.25097).

**Why it matters:** the language is close to caramel's danger zone: trustworthy agents, durable verifiable memory, evidence verification, lifecycle, auditability, human oversight. If implemented well, it could become a general memory substrate under coding agents.

**Gap versus caramel:** the unit of value appears to be agent memory and context assembly, not domain claim enforcement into generated code. It may verify memory records; caramel must verify domain claims and use them to constrain code/test diffs.

**Caramel response:** watch closely. The seven-question competitive test applies here. If ElephantBroker grows from memory verification into claim-to-code obligations and gates, it becomes a core competitor.

#### Kumiho / MemState: Belief Revision And Governed Memory Signals

**Public signal:** Kumiho proposes graph-native cognitive memory with formal belief revision semantics, Redis working memory, Neo4j long-term graph, hybrid retrieval, immutable revisions, mutable tag pointers, typed dependency edges, and benchmark gains on LoCoMo/LoCoMo-Plus. MemState/GEM argues that long-term agent memory correctness is a state-trajectory problem, not a record-level database problem, and uses a property-graph backend to explore governed evolving memory. Sources: [Kumiho](https://arxiv.org/abs/2603.17244), [MemState/GEM](https://arxiv.org/abs/2605.26252).

**Why it matters:** this is the same conceptual neighborhood as caramel's dirty/superseded/JTMS lifecycle. The world is noticing that memory and knowledge need revision semantics, not just retrieval.

**Gap versus caramel:** these systems focus on agent memory correctness over time. They do not specialize in external hard-domain evidence becoming code/test obligations.

**Caramel response:** keep the JTMS/stale-evidence discipline. Do not let route/gate semantics degrade into plain retrieval. Consider "belief revision for domain claims" as a future v2 research thread, but do not pull it into the five-minute core.

#### TechGraphRAG And Agentic Registry GraphRAG: Research/Evidence Front-End Threats

**Public signal:** TechGraphRAG (June 1, 2026) describes a 13-step Neo4j-backed technical literature pipeline over roughly 2,100 papers, with intent classification, evidence sufficiency scoring, external academic search, graph traversal, citation integrity checks, and self-correcting generation. Agentic GraphRAG for financial registries (April 2026) uses Neo4j over verified structured "strong nodes" plus LLM-extracted "weak nodes," deterministic entity resolution, secure graph access, a human-in-the-loop dashboard, and multi-tier evaluation over Swiss commercial registry data. I did not find public repos for either during this scan. Sources: [TechGraphRAG](https://arxiv.org/abs/2606.01613), [Agentic GraphRAG for registries](https://arxiv.org/abs/2605.18770).

**Why they matter:** both are credible patterns for research/evidence front ends. They show how quickly teams can build vertical, audit-friendly GraphRAG systems with Neo4j, evidence scoring, and human dashboards.

**Gap versus caramel:** they answer questions and support analysis. They do not enforce that generated code cites eligible domain claims or that tests/invariants become non-vacuous obligations.

**Caramel response:** do not build a generic literature assistant first. Borrow the evidence-sufficiency and strong/weak-node distinction for future ingestion, but keep v1 focused on the downstream code gate.

#### Graph Extraction Attacks: IP Exposure Warning

**Public signal:** AGEA shows that GraphRAG systems can leak latent entity-relation graphs under adaptive black-box querying, with the paper reporting up to 90% entity/relationship recovery under tested conditions and publishing code. Source: [AGEA graph extraction attacks](https://arxiv.org/abs/2601.14662).

**Why it matters:** this reinforces the decision not to expose caramel's full ontology, graph schema, or broad Cypher/MCP access. Even if caramel runs on a private graph backend later, the API surface should return scoped route packets and gate verdicts, not free-form graph exploration.

#### Updated Threat Ranking

1. **Neo4j official stack:** highest substrate threat. It makes GraphRAG/KG agents easy for everyone.
2. **Prometheus / EuniAI:** highest coding-agent threat. It has public code, traction, Neo4j codebase KGs, and product framing.
3. **ElephantBroker / Kumiho / MemState:** highest memory/revision threat. They push "verifiable evolving agent memory" toward caramel's lifecycle territory.
4. **PDE-Agents:** strongest hard-domain vertical proof. It validates that graph-backed agent systems can matter in scientific/engineering workflows.
5. **TechGraphRAG / registry GraphRAG:** strongest research/evidence front-end threat. They could become upstream competitors if they add claim atomization and code gates.

#### Updated Caramel Implication

The fastest path to playing with serious competitors is still not a bigger graph. It is a sharper proof of the warrant layer:

1. a tiny hard-domain trap corpus
2. source files with hashable passages
3. atomic findings with entailment/status/confidence
4. route packets that avoid graph browsing during coding
5. cite-or-flag over real diffs
6. non-vacuous tests/invariants
7. benchmark arms showing vanilla/prose/atomic/caramel deltas

If caramel cannot demonstrate that route+gate beats a well-written prose context on silent domain errors, Neo4j-backed retrieval systems will look "good enough." If it can, Neo4j becomes an implementation detail and the category becomes "verified domain-code gate," not GraphRAG.

### Public-Vs-Startup Implication

This scan strengthens the case for a public five-minute core. Generic workflow space is already crowded; hiding caramel until it is a full pipeline would make it look like a late entrant. The defensible move is to publish the narrow thing competitors do not have:

1. `FINDINGS-SPEC v0.2`
2. a validator/router/gate CLI that runs locally in five minutes
3. a tiny hard-domain demo where vanilla/prose/atomic behavior differs
4. compatibility with existing agent ecosystems instead of a new orchestration religion

Career upside and startup optionality are aligned here: if the public core becomes the legible standard for "verified knowledge routed into coding agents," stars and adoption become distribution. Commercialization can sit later on hosted/team surfaces, dashboards, managed benchmark reports, domain packs, and enterprise policy/governance, while the protocol remains open.

-----

## Claude Code Loops Signal

_Added 2026-06-13 after Boris Cherny's reported Claude Code `/loops` and Routines workflow._

The shift toward many persistent coding agents running in parallel or overnight strengthens, rather than changes, caramel's thesis. If orchestration moves from one attended chat session to dozens or thousands of background loops, the bottleneck becomes less "can an agent keep working?" and more "what is each agent allowed to rely on, what evidence changed, and what assumptions did it silently introduce?"

Implication: caramel should not become a loops framework. Claude Code, Superpowers, and similar hosts will own orchestration. caramel should be the knowledge-control layer underneath those loops:

1. route each loop/slice to the verified claims it may use
2. surface excluded, dirty, disputed, or assumption-only claims before work proceeds
3. re-check stale evidence and source integrity at route/gate time
4. propagate contradictions/retractions across dependent slices
5. gate loop output with cite-or-flag rather than trusting agent momentum

Future CLI shape, if loops become a first-class integration surface:

```text
caramel route --loop <task-or-slice>
caramel propagate --since <git-sha>
caramel gate --diff <changed-files>
```

Strategic read: persistent-agent loops make caramel more urgent, but they do not move the moat into orchestration. The moat remains verified, routable, contradiction-aware domain knowledge enforced at build time.

-----

## Synthesis: Where The Seam Is

Every leader above converged on the same two lessons: **state lives in files** and **enforcement must be mechanical**. The 2026 GitHub scan adds a third convergence: agents need evidence-backed claims, proof artifacts, and grounded memory. Claude Code's loops/Routines signal adds a fourth: agent work is becoming persistent and massively parallel, which raises the cost of stale or ungrounded knowledge. But the same gap remains: these projects generally validate workflow, memory, specs, loops, or done-claims. They do not yet bundle source-entailment-checked domain claims, contradiction lifecycle, per-slice routing, and cite-or-flag enforcement for code/test generation.

That unanswered question is Jacquard's seam, and the strategy follows from it: adopt their solved problems wholesale, compose with their ecosystems rather than fight them, and spend all original effort on the one layer the scan still does not show as solved: verified, routable, comprehensible domain knowledge grounded by entailment and enforced at build time.
