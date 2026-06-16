# Domain Research — Jacquard v2 (Caramel)

_Research pass: 2026-06-12_
_**Research pass: 2026-06-12 (round 2)** — deep pass after an opus critique of the sonnet round-1. Adds 2025-26 evidence (SciCode SOTA re-baseline, Kosmos, PaperQA3, GROUNDING.md, nanopublications, Spec Kit Agents, Judge-Agent silent-failure study); fixes integrity errors (SciCode author = Tian; PKGPT & DomAgent = 2026; p-value transplant; fabricated GSD URL; Superpowers star count; Snyk scope); restates the moat; adds a disconfirming pass. 2024 sources kept as labeled historical baseline. New findings: RF-008…014._
_**Research pass: 2026-06-12 (round 3 — build-vs-integrate)** — answers the operator's "use their API, don't rebuild" instinct with real 2026 availability/license/cost/coverage per component. Net: caramel self-hosts PaperQA2 (Apache-2.0) for the research engine, delegates life-sci discovery to FutureHouse (Apache-2.0 client), borrows nanopub/Kosmos/GROUNDING.md designs, reuses the SciCode harness, and BUILDS only the verified-knowledge layer + per-slice routing + cite-or-flag gate. Resolves Q-R2-A (moat = A integration, framed with C). See §7 Implication 14, `specs/research/build-vs-integrate.md`, and RF-015._
_**Research pass: 2026-06-16 (round 4 — competitive deep-dive)** — parallel-subagent deep dive starting from Probably (a16z) across four startup clusters. Three new findings: (1) deterministic-validator-over-LLM is now a funded category (Probably/a16z \$9M, Code Metal \$125M, AUI) validating the weak-model+strong-harness thesis but with closed-world oracles, not entailment-over-sources; (2) caramel's verification primitives (NLI entailment, contradiction, groundedness gate) are commoditized runtime products (FutureAGI/HHEM/Lynx/Luna; Cleanlab TLM self-confidence acqui-hired by Handshake) — defensibility = durable verified corpus + JTMS + build-time gate; (3) Tessl (\$125M) pivoted twice to a SKILL.md skills package manager (intent/quality/security, not evidence) — the evidence-verified + deterministic-gate cell is unoccupied and Tessl is the only credible down-stack threat. See §4ter, §7 Implication 7 [R4], and RF-022/023/024._

---

## 1. Problem Framing

Caramel builds **Jacquard v2**: an AI coding pipeline for hard-domain software — software in domains that a model only half-knows (clinical scoring, pharmacokinetics, signal processing, financial regulation, scientific computing), where a confidently wrong threshold, equation variant, or constraint produces code that compiles, passes shallow tests, and is silently incorrect. The single mechanism: a **knowledge layer of atomic, verified domain claims that acts as a context compiler**. At the moment any slice of code is generated, the coder receives exactly the verified claims that slice depends on and must either cite a claim or surface a visible assumption — making confabulation structurally detectable instead of buried. The domain to understand here is therefore two nested things: (a) the **AI agentic deep-research space** (systems that ingest, verify, and synthesize scientific literature), and (b) the **AI coding pipeline space** (systems that orchestrate agents to build software with verified context). Caramel's unique position is at the intersection: it applies research-grade knowledge verification to the code-generation context.

---

## 2. Current Solutions Survey

### 2a. Superpowers (obra / Jesse Vincent)
- **URL:** https://github.com/obra/superpowers
- **What it is:** Category-leader Claude Code skills framework (~**147-150k** GitHub stars as of Apr 2026 [R2 fix: Round-1's "174k" overstated by ~20%]; created by Jesse Vincent / obra, Oct 2025; accepted into the official Anthropic Claude Code plugin marketplace 2026-01-15). Skills auto-trigger as mandatory workflows; process: brainstorm → plan → TDD → subagent dispatch → review.
- **What it does well:** Skills-as-delivery-mechanism is the proven distribution model. Auto-triggering avoids agent forgetting. Graceful degradation (small task → smaller skill subset). Composable: skills ship inside Claude Code's plugin marketplace.
- **What it does badly:** Enforces *process* discipline, not *knowledge* correctness. Nothing in it knows whether the domain claim behind the code is true, contested, or hallucinated. Community complaints of over-engineering and improvised blocking Q&A mid-run (shaped caramel's declared-checkpoint non-negotiable). No findings schema, no routing closure, no comprehension interface.
- **Caramel relationship:** Host ecosystem. Research/knowledge skill pack runs *inside* Superpowers. **[R2 re-scope] Snyk ToxicSkills (scan 2026-02-05)** found **36%** of skills flawed (13.4% critical) and **76 malicious payloads** across the **ClawHub + skills.sh ecosystem (~3,984 skills)** — this is an **ecosystem-wide** finding, **NOT "36.8% of Superpowers skills"** as Round-1 stated. Relevant to caramel's skill-pack distribution attack surface if released into that ecosystem.

### 2b. GSD (Get Shit Done)
- **URL [R2 fix]:** https://github.com/gsd-build/get-shit-done (by TÂCHES; ~**48-60k** stars, Apr-May 2026; launched Dec 2025; installs via `npx get-shit-done-cc`; works across Claude Code + 12 runtimes). Round-1's `jellysquid3/gsd @ ~51k` URL was **wrong/fabricated** — `jellysquid3` is a Minecraft-mod developer (Sodium), unrelated.
- **What it is:** Best-engineered context-rot solution. State-in-files, per-phase fresh coordinators, atomic commits, goal-backward verification, framework's own test suite. Solves context rot by running heavy research/planning/execution in fresh-context subagents while keeping the main session lean.
- **What it does well:** Solves context rot structurally. Clear "complexity lives in the file system" principle that caramel inherits.
- **What it does badly:** Manages context health, not content correctness. No notion of whether domain claims flowing through healthy context are accurate.
- **Caramel relationship:** Primary pattern source for pipeline mechanics.

### 2c. FutureHouse PaperQA2
- **URL:** https://github.com/future-house/paper-qa
- **What it is:** Agentic RAG system for scientific literature achieving superhuman QA performance. Three-phase loop: Paper Search → Gather Evidence (with RCS reranking) → Generate Answer. Citation graph traversal tool (forward/backward via Semantic Scholar + Crossref). ContraCrow configuration for contradiction detection.
- **What it does well:** Claim-level source locators. Full-text ingestion (Grobid for section-aware chunking). Calibrated output (21.9% "insufficient information" abstention rate). Citation-graph traversal improving paper recall. Superhuman performance on LitQA2 (85.2% precision, 66.0% accuracy vs. expert 64.3%/63.1%).
- **What it does badly:** Output is synthesis for human consumption (Wikipedia-style articles), not routable atomic claims for downstream code generation. No routing closure, no dependency graph over claims, no code-citation linkage. Not designed as a context compiler.
- **Caramel relationship:** Delegation target for life-science/chemistry paper discovery; source of 9-point excellence bar; ContraCrow pattern adopted for FINDINGS-SPEC Level-3 contradiction detection.

### 2d. DomAgent (Domain-Specific Code Generation)
- **URL:** https://arxiv.org/html/2603.21430
- **What it is:** First agent combining knowledge graph (top-down) with case-based reasoning (bottom-up) for domain-specific code generation. KG nodes = packages, functions, descriptions, parameters. DomRetriever uses similarity + embedding. DS-1000 benchmark: 58.6% with GPT-4o (+7.6% over baseline).
- **What it does well:** First system to explicitly inject KG-structured domain knowledge into code generation. Better than pure RAG for domain-specific code.
- **What it does badly:** No claim verification before routing to code. Knowledge facts are retrieved but not validated against authoritative sources. No "cite-or-flag" mechanism. No status lifecycle (draft/verified/disputed). No contradiction detection. KG is code-structural (packages/functions), not domain-epistemic (claims about the world).
- **Caramel relationship:** Closest prior art to caramel's routing mechanism — but missing the verification layer entirely. Confirms the seam.

### 2e. Graphify
- **URL:** https://graphify.net | https://github.com/safishamsi/graphify
- **What it is:** MIT-licensed markdown/code → NetworkX knowledge graph extraction (Tree-sitter ASTs + LLM concept extraction). Three passes: AST (deterministic), transcription (local), LLM concept extraction (parallel). Output: graph.json, GRAPH_REPORT.md, graph.html. Integrates with Claude Code via PreToolUse hooks.
- **What it does well:** Best available open-source substrate for code+doc knowledge graph extraction. 71.5x claimed token reduction vs raw file reading. Leiden community detection for clustering.
- **What it does badly:** No claim-level provenance tracking (which source passage justified which edge). No verification mechanism beyond confidence scoring on INFERRED edges. No status lifecycle for claims. License: MIT (compatible with Apache-2.0).
- **Caramel relationship:** Named substrate for the deferred graph engine (Appendix A). Adopt if unlocked, never rebuild.

---

## 3. User Workflows Observed

**Primary user: domain-expert developer** (the operator, who authored the system). Workflow today (v1):
1. Drop materials (PDFs, briefs, specs) in `input/`
2. `Go` → orchestrator reads materials, dispatches Domain-Researcher subagent
3. Domain-Researcher runs iterative research loop (relay across rounds), produces `domain.md` and `RF-*.md` structured findings
4. Operator reviews research, answers A/B/C/D questions from findings
5. Conception → Architecture → Slice-plan → TDD execution per slice
6. Step-Researcher greps `input/research-findings/INDEX.md` for tags matching each slice's domain concepts; surfaces constraints into `knowledge.md`
7. Coder reads `knowledge.md` + `step-spec.md`, writes TDD implementation
8. Code-Reviewer checks `implemented_by` links and hallucination-traps

**Knowledge curation workflow — v1 actual capabilities (R1-F correction, Q-R1-F=B):**

v1 has more structure than an initial characterization suggested. What v1 **already has**:
- `status` field on findings (`active / superseded / retracted / pending-review`)
- Confidence levels on claims
- Provenance tags and source chains per finding
- A maintained INDEX.md across findings

What v1 **genuinely lacks** (and v2 adds mechanically):
- Claim-level locators (`supported_by.locator`) — no per-passage pointer in v1
- Excerpt hashes (`excerpt_sha256`) — no mechanical faithfulness check in v1
- `contradicts` edges — no contradiction tracking in v1
- Computed dependency-closure routing — v1 uses grep-based surfacing (manual, not computed)
- Cite-or-flag enforced at code review — no gate check on `implemented_by` in v1

**Architectural direction:** v2's FINDINGS-SPEC is an **evolution** of v1's findings schema (not a replacement). v1's status lifecycle, confidence levels, provenance tags, and INDEX structure are kept as the foundation; the six missing mechanisms are the delta. v1's research→findings preprocessing workflow is studied and improved, not discarded. No code fork (Q3 = fresh build).

**Phase 0 arm (c) workflow (deferred benchmark):**
A human operator hand-curates atomic findings, faking the context compiler's output at FINDINGS-SPEC quality, then runs TDD against those findings. Scoring via automated test suite (Q1=B). Operator is the sole author (Q4=C: against quality rubric from FINDINGS-SPEC v0.1).

---

## 4. Academic / Technical Prior Art (Deep Reading)

### 4.1 PaperQA2: Language Agents Achieve Superhuman Synthesis of Scientific Knowledge (Skarlinski et al., 2024)

**Citation:** Skarlinski et al. (2024), arXiv:2409.13740. https://arxiv.org/abs/2409.13740

**Problem addressed:** Prior RAG systems for scientific literature suffered from retrieval quality ceiling, inability to calibrate uncertainty, and lack of citation graph exploitation. The paper asks: can a language agent match or exceed human PhD-level performance on scientific literature tasks?

**Methodology:** Three-phase agentic pipeline with dynamic tool selection:
1. **Paper Search:** Agent generates keyword queries → Semantic Scholar API → parse PDFs with Grobid (section-aware, table-to-XML) → chunk per section → hybrid embedding (OpenAI text-embedding-3-large dense + 256-dim sparse keyword vectors via tiktoken).
2. **Gather Evidence (RCS):** Dense retrieval → LLM re-ranks each chunk (relevance 0-10, 300-word summary). RCS compresses text 5.6x while correcting embedding ranking failures. Depth 1→10 chunks shows significant accuracy gain; saturation 20-30 chunks. At depth 20, ~95% key passage recall regardless of embedding model choice.
3. **Citation Traversal:** Papers with RCS score ≥8 trigger API calls (Semantic Scholar forward/backward + Crossref backward). Overlap filtering: citations in ≥α fraction of source papers retained (α=1/3 default). For 6 source papers, ≥2 overlaps required. Results: +4-6pp accuracy without precision harm. Agent performs this tool on 46% of questions (not always needed).
4. **Generate Answer:** Top-15 summaries (optimal 5 for accuracy) injected into final LLM prompt.

**Key results:**
- LitQA2 (248 questions, obscure findings not in abstracts): 85.2% precision, 66.0% accuracy vs. human 64.3%/63.1%
- Abstention ("insufficient information"): 21.9% of cases — calibrated, first-class output
- Agentic vs. non-agentic: agentic +6-8pp accuracy (54%→60%, engineering blog). **[R2 fix: the "p=0.015" cited here in Round 1 was a transplant of the depth-ablation p=0.014; no p-value is attached to the dynamic-vs-fixed comparison in readable sources — removed.]**
- Dynamic tool ordering vs. fixed: +6pp accuracy, +8pp recall
- WikiCrow (240 Wikipedia gene articles): 13.5% unsupported citations vs. 24.9% for Wikipedia; 3.5% uncited vs. 13.6% for Wikipedia

**ContraCrow:** Separate agent on PaperQA2. Extracts claims from a paper via LLM completion calls → feeds each claim into PaperQA2 with contradiction detection prompt → 11-point Likert scale confidence. On 93 biology papers: 2.34±1.99 contradictions per paper; 70% validated by expert review. ContraDetect benchmark: ROC-AUC 0.842; threshold ≥8 → 73% accuracy, 88% precision, 7% false-positive rate.

**Stated limitations:** RCS requires high-performing LLMs (GPT-4-Turbo, Claude-Opus level); GPT-3.5 and Llama3-70B degrade accuracy. Parsing quality affects table-heavy tasks (WikiCrow) more than text QA (LitQA2). Run-to-run cost: $4.48±$1.02 per WikiCrow article (491s).

**Architectural implications for caramel:** See Section 7.

**Citations followed:**
- LitQA2 benchmark design → read (foundational, created by this paper)
- Semantic Scholar API → read (load-bearing for retrieval)
- Grobid (scientific PDF parser) → noted, not followed further (tooling choice, not architectural)
- PaperQA2 engineering blog → read (Section 4.2)

### 4.2 FutureHouse Engineering Blog: Journey to Superhuman Performance (2024)

**Citation:** FutureHouse Research Announcements (2024). https://www.futurehouse.org/research-announcements/engineering-blog-journey-to-superhuman-performance-on-scientific-tasks

**Key findings beyond the paper:**
- Agentic flexibility specifically: accuracy 54%→60%, recall 71%→79% (fixed→dynamic tool ordering)
- RCS depth: monotonically increases accuracy; 5.6x text compression enables examining much more per question
- Citation graph as orthogonal signal: captures domain-relevant papers keyword search misses
- Gene name conflation (most common failure mode in WikiCrow: 6/9 cases) → fixed by Grobid structured parsing with metadata JSON → dropped to 2/171 (p<0.001)
- Key design philosophy: "accuracy over cost and latency" — not appropriate for all use cases but sets the quality ceiling

### 4.3 SciCode: A Research Coding Benchmark Curated by Scientists (Tian et al., 2024; NeurIPS 2024)

**Citation [R2 author fix]:** **Tian et al.** (2024) — NOT "Huang" — arXiv:2407.13168, NeurIPS 2024 Datasets & Benchmarks. https://arxiv.org/abs/2407.13168

> **R2 re-baseline (see §4.9, RF-011).** The 4.6%/12.3% below is the **2024 historical baseline**. On the **2026** SciCode leaderboard (Artificial Analysis), frontier models reach **~56-60%** (Claude Fable 5 60.2%, Gemini 3.1 Pro 58.9%, GPT-5.4 56.6%). o1-preview reached 7.7% in 2024. Scientist-written background still lifts all models, but the 2026 with-vs-without *delta* is unpublished (flag). Thesis reframed from "LLMs fail hard-domain code" to "frontier models are now good enough to be dangerous — they're silently wrong on the residual ~40%."

**Problem addressed:** Existing benchmarks (HumanEval, MBPP) test only algorithmic coding skills; they do not test domain knowledge integration. SciCode fills this by requiring real scientific domain knowledge to solve problems — not just programming skill.

**Structure:** 80 main problems decomposed into 338 subproblems across 16 scientific subfields (physics, chemistry, biology, materials science, mathematics). Problems require: knowledge recall, multi-step reasoning, and code synthesis in an integrated workflow. Each subproblem has scientist-annotated gold solutions and domain-specific test cases designed to catch "silently incorrect" code.

**Why models fail — three mechanisms:**
1. **Domain knowledge deficits:** Models lack specific constants, formulas, and discipline-specific conventions. The paper states these are "abundant high-quality data not usually made available to current LMs." Example: Pauli matrix definitions, lattice vectors with exact numerical relationships, gauge transformations.
2. **Algorithmic choice failures:** Models select inappropriate numerical methods (wrong ODE integrator, wrong convergence criterion, wrong approximation regime).
3. **Silent incorrectness:** Code runs without errors but produces physically meaningless results. The benchmark addresses this via domain-specific test cases requiring reproduction of known results (2D Ising phase transition at kT/J ≈ 2.269, surface plasmon modes matching theory, etc.).

**Performance results:**
- Claude 3.5-Sonnet (best model): 4.6% pass@1 on main problems (no background), 12.3% with scientist-written background
- GPT-4o, Claude 3-Opus: ~1.5%
- Llama-3-70B, Mixtral: fail to complete any main problems despite solving some subproblems
- Error accumulation: generated (not gold) prior solutions must work → realistic but harder
- Conclusion: "knowledge deficits, not just coding ability, drive failures" (all models substantially benefit from explicit background knowledge)

**Domains with hardest failures:**
- Quantum computing/condensed matter: Haldane model (Chern numbers, U(1) gauge fields)
- DFT: self-consistent field convergence
- Neutrino oscillation: PMNS matrix calculations

**Architectural implications for caramel:** See Section 7.

**Citations followed outward:**
- HumanEval baseline → read (established coding benchmark; confirms SciCode is not captured by standard benchmarks)
- Physics Reasoner (knowledge-augmented physics QA, 2024) → noted, deferred (same theme as SciCode but narrower)

### 4.4 PKGPT: Expert-Orchestrated Recursive LLM Agent for NONMEM PopPK Modeling (2026)

**Citation [R2 date fix]:** PKGPT (**2026**), Pharmaceutics **18**(4):501, published **2026-04-18** (vol 18 = 2026, not 2025). https://doi.org/10.3390/pharmaceutics18040501

> **R2 fixes:** three datasets are **warfarin, theophylline, tobramycin** (all converged). Tobramycin **V2 = 149 L (~10-fold high)** confirmed; the expert "**13.2 L**" denominator is **UNVERIFIED** (gated full text; paper says "~10-fold"). The 149 L run is subject to PKGPT's stated **non-determinism** — representative instance, not fixed denominator. For quantified multi-domain silent-failure evidence, see §4.10 (Judge Agent: 42% across 12 domains).

**Problem addressed:** Pharmacokinetic (PK) model development in NONMEM (nonlinear mixed-effects modeling) is highly specialized — naive LLM zero-shot prompting "typically produces NONMEM code that fails to execute." PKGPT introduces a recursive agentic system with five sequential phases (base model establishment → structural diagnostics → overfitting reduction → random-effects optimization → covariate analysis), powered by Gemini 3.0 Flash with pharmacometrics expertise embedded in phase-specific expert-agent prompts.

**Key results (benchmarked against human expert solutions):**
- Theophylline (1-compartment): Ka = 1.59 vs. expert 1.46 h⁻¹; CL = 0.0399 vs. 0.0404 L/h/kg — close
- **Tobramycin (2-compartment):** V2 = 149 L vs. expert 13.2 L — physiologically implausible by 11x. Code ran and converged; silent domain failure.
- Covariate identification: PKGPT did not identify clinically established covariates across datasets
- Run-to-run reproducibility: variable (non-deterministic)

**Conclusion:** "Physiological plausibility and clinical interpretability still require human-in-the-loop oversight." PKGPT substantially improves over naive prompting (code now executes) but produces silently incorrect parameter estimates that look plausible to a non-expert.

**Why this is the prototypical silent-correctness failure for the benchmark:**
The peripheral volume V2 = 149 L vs. 13.2 L passes model fitting convergence criteria and produces an OFV, but is clinically meaningless (no drug distributes to 149 L of peripheral tissue in tobramycin's known distribution profile). An automated test suite checking for plausibility bounds (V2 < 50 L for tobramycin) would flag this; generic compilation/execution tests would not.

**Architectural implications for caramel:** See Section 7.

### 4.5 DomAgent: Knowledge Graphs and Case-Based Reasoning for Domain-Specific Code Generation (2026)

**Citation [R2 date fix]:** DomAgent (**2026**; arXiv:2603.21430, submitted 2026-03-22, **AAMAS 2026 Extended Abstract**; Wang, Parthasarathy, Feldt, Yu). https://arxiv.org/html/2603.21430 — an extended abstract, ~3 months old at research time; treat as bleeding-edge, not settled prior art. DS-1000 +7.6pp / 58.6% is the paper's own claim, not independently re-derived.

**Problem addressed:** Standard RAG for code generation retrieves semantically similar code snippets without structured domain knowledge. DomAgent is the first agent system combining KG-guided retrieval (top-down) with case-based reasoning (bottom-up).

**Architecture:** KG nodes = packages (root) → functions (child, k-means clustered) → parameters. Edges = package-function dependencies and invocation patterns. DomRetriever: top-down similarity search over KG + bottom-up embedding search over cases → LLM-guided refinement via tool calls → code generation.

**Results:** DS-1000 benchmark: 40.5% (LLaMA3.1-8B), 58.6% (GPT-4o+DomRetriever, +7.6% over baseline). Truck CAN Signal (real-world): 96.64% (Qwen2.5-7B).

**Critical gap:** No verification of domain facts before routing. Knowledge is retrieved and passed through LLM refinement (overlap filtering) but not validated against authoritative sources. No cite-or-flag mechanism. No claim status lifecycle. No contradiction detection. The KG is code-structural (packages/functions), not domain-epistemic (claims about the physical world).

### 4.6 GraphRAG: From Local to Global (Edge et al., Microsoft Research, 2024)

**Citation:** Edge et al. (2024), arXiv:2404.16130. https://arxiv.org/abs/2404.16130

**Problem addressed:** Standard RAG fails on "global questions" over entire text corpora (e.g., "what are the main themes in this dataset?"). GraphRAG builds an entity knowledge graph via LLM extraction, then pre-generates community summaries using Leiden algorithm. Global queries aggregate partial responses from all community summaries.

**Architecture:**
1. LLM extracts entities and relationships from source documents into a knowledge graph
2. Leiden algorithm detects communities (hierarchical clustering)
3. LLM pre-generates community summaries
4. Query: each community generates a partial response → final summary aggregates all

**Performance:** "Substantial improvements over conventional RAG baseline for comprehensiveness and diversity of answers" on global sensemaking over 1M+ token corpora.

**Gap relative to caramel:** Community summaries are not verified claims; they are synthetic summaries without provenance. No cite-or-flag. No status lifecycle. Designed for comprehension, not routing. The "dependency closure" in caramel is over verified claim frontmatter, not over community membership.

---

## 4bis. Round-2 prior art (2025-26 wave the round-1 pass missed)

### 4.7 GROUNDING.md — epistemic grounding for AI-assisted code (Palmblad et al., 2026) — the most threatening miss

**Citation:** Palmblad, Ragland, Neely (2026), arXiv:2604.21744 (2026-04-23). Companion: `proteomics_GROUNDING.md` (github.com/OmicsContext/proteomics-context). Digest: RP-grounding-md-palmblad-2026. Finding: RF-009.

A field-scoped, community-governed **markdown** document encoding **Hard Constraints** (refuse-and-error, citing the HC) and **Convention Parameters** (warn). It demonstrably implements three of caramel's "unique six": **cite-or-flag** (agent refuses non-compliant code while citing the constraint), **versioned provenance** (generated code records the GROUNDING.md commit SHA), **domain-constraints-over-user-intent** (the doc wins any conflict with plan/skills/prompt). Case study: **mass-spec proteomics** — a hard scientific domain, exactly caramel's beachhead. **This is why Round-1's "no competitor has cite-or-flag" claim is stale.** What it lacks: atomic claim-per-file, per-slice dependency-closure routing, claim-level source locators + excerpt hashes, status lifecycle, contradiction representation. File format: compact markdown prose, **no YAML/RDF** — a strong existence proof for markdown-not-RDF, but *document-scoped*, not *atomic-claim-scoped*.

### 4.8 Kosmos — AI Scientist over a shared structured world model (FutureHouse/Edison, Nov 2025) & PaperQA3

**Citation:** Kosmos, arXiv:2511.02824 (2025-11-07). PaperQA3 / Edison Literature (edisonscientific.com, live 2026-02-18). Digest: RP-kosmos-edison-2025. Findings: RF-008, RF-014.

Kosmos coordinates ~166 data-analysis + ~36 literature agents over a **shared structured world model** (agents don't message; they read/write summaries to the store). **Atom = a report statement; every statement cites either a literature publication OR a specific Jupyter notebook** (two-kind provenance: source vs computed). Per-run: 1,500 papers, 42,000 LOC, 12h. **Statement accuracy 79.4%** (data-analysis 85.5%, interpretation **57.9%** — the interpretive tier is the least reliable, validating caramel's synthesis-confidence cap). The world-model **internal schema is unpublished** — notably, even the SOTA store does not lean on RDF, and **has no contradiction/uncertainty representation** (so caramel's `contradicts` edge is genuinely additive). **PaperQA3** is PaperQA2's multimodal successor (figures/tables, 150M+ papers/patents, Nemotron Parse, LABBench2-leading) — "PaperQA2 is SOTA" is no longer true.

### 4.9 Nanopublications + 2025 knowledge-provenance extension — the established atom & the storage-format question

**Citation:** nanopub.net guidelines; Menotti & Marchesin et al. (2025), doi:10.1007/s00799-025-00431-x + CEUR Vol-3937 paper10; survey PMC12376154 (23 ontologies). Digest: RP-nanopublications-knowledge-provenance-2025. Finding: RF-010.

The 20-year prior art for caramel's atom: a nanopublication = **assertion graph** (the claim) + **provenance graph** (`prov:wasDerivedFrom`…) + **publicationInfo graph** (identity/version), all RDF. A **2025 extension** adds a **fourth graph, knowledge provenance**, that explicitly represents an assertion supported by **multiple, possibly conflicting** sources — a published, citable schema for caramel's `contradicts`/`contested`. **Implication:** FINDINGS-SPEC's atom and contradiction edge are *not novel* — the novelty is the routing + gate. The markdown-over-RDF choice is now defensible (see §7), and the spec should borrow nanopubs' explicit separation of concerns + versioning/retraction semantics.

### 4.10 Judge Agent — quantified, multi-domain silent-failure evidence (2026)

**Citation:** Chengshuai Yang (2026), arXiv:2603.25780. Finding: RF-012.

LLM scientific-simulation code is **silently wrong on ~42% of 134 cases across 12 domains** ("programs compile, run, and appear to converge while producing fundamentally incorrect results"). A classical-validation Judge Agent cuts this to **1.5%**; clinical CT (n=200) reaches **99% of expert quality**. Prototypical example: a **CFL violation** makes stress predictions **wrong by 3x** while the sim runs and converges. This replaces Round-1's two anecdotes with a population statistic and a second clinical instance — AND is a partial *challenge* (automated validation, not curation, achieves the fix; see §5 disconfirming notes / RF-013).

### 4.11 Tessl Spec Registry & Spec Kit Agents — adjacent grounding systems (2026)

**Citations:** Tessl Spec Registry (tessl.io) — 10,000+ versioned Usage Specs, up to 3.3x better correct API usage. Spec Kit Agents (arXiv:2604.05278, 2026-04-07) — read-only context-grounding hooks per SDD stage (+0.15/5, p<0.05, 99.7-100% test compat). Digest: RP-spec-kit-agents-2026. Finding: RF-009.

Tessl is a **shared, versioned, domain-correctness spec registry** (API correctness, not physical-world claims; no verification/contradiction) — a partial instance of the knowledge layer. Spec Kit Agents grounds each stage in **repository** evidence (not verified domain claims) — adjacent to per-slice routing. Both confirm the 2026 field is converging on "ground each stage in evidence"; caramel's differentiator is *which* evidence (verified domain claims) + the cite-or-flag gate.

**[R4 update, 2026-06-16 — RF-024]:** Tessl has since **pivoted twice** (raised \$125M: \$25M seed + \$100M Series A led by Index, ~\$750M valuation). By Jan 2026 it rebranded from "spec-driven development" (spec compiles to code) to **"the package manager for agent skills,"** now building on **Anthropic's SKILL.md standard** rather than a proprietary spec format. Critically, Tessl's verification is **structural-quality scoring** (against Anthropic best-practices, explicitly "rather than factual accuracy") + a **Snyk security scan** ("does not verify factual accuracy or technical correctness — only behavioral threats"). Its registry "prevents API hallucinations" by **handing the agent the right doc**, not by verifying a claim against a source. So Tessl captures **intent + effectiveness**, never evidence-verified truth — confirming the seam, while remaining the one player with the capital, distribution, and Snyk-trust-signal pattern to plausibly move down-stack into evidence-verification (the standing watch-item).

---

## 4ter. Round-4 competitive deep-dive (2026-06-16) — the commercial landscape around caramel's seam

A parallel-subagent pass starting from the Probably/a16z announcement, mapping the *startup* landscape (not just academic prior art) into four clusters. Net: every commercial player occupies one ring of caramel's bundle; none occupies the intersection (evidence-verified + atomic + JTMS-persisted + per-slice-routed + deterministically gated for build-time codegen).

### 4.12 Deterministic-validator-over-LLM is now a funded category — Probably, Code Metal, AUI (RF-022)

**Citations:** Probably (techcrunch.com/2026/06/16/probably-raises-9m…; probably.dev) — \$9M seed led by a16z; Code Metal (\$125M Series B at \$1.25B, Salesforce Ventures); AUI Apollo-1 (~\$750M valuation). Finding: RF-022.

The "LLM proposes/explains, a deterministic harness decides, and a strong harness lets you run a weaker model" pattern is now venture-mainstream. **Probably** is the closest public articulation of caramel's own thesis: a local-first "verifiable data agent" whose outputs are "checked letter-for-number against the actual computation traces" and "rejected for revision" on mismatch, running "models four classes weaker than frontier" because "the better your harness engineering is, the weaker the model can be." **Code Metal** wraps neuro-symbolic code translation in formal proof; **AUI** gates LLM actions through a symbolic deterministic-logic engine. **The seam:** each verifies against a *closed, self-generated, or structural oracle* — computation traces it executed (Probably), formal code proofs (Code Metal), task/policy state machines (AUI). **None does open-world entailment over external sources, contradiction tracking, or a JTMS.** Caramel's verification oracle (entailment against literature + a contradiction-tracking belief network) is untouched by this cluster. **Use as external validation of the harness-over-model bet; keep the moat on the oracle, not the gate pattern (now commodity).** Watch-item: a Probably push into "medical/precision-sensitive" is the one roadmap vector that could move it toward source-grounded textual verification.

### 4.13 Caramel's verification primitives are commoditized runtime products (RF-023)

**Citations:** FutureAGI (`fi.evals`, Apache-2.0; DeBERTa-v3 NLI + LLM-augment; `Groundedness` "release gate"); Vectara HHEM (DeBERTa-v3 cross-encoder NLI, <50ms, v1 open); Patronus Lynx (Llama-3-70B faithfulness judge, open); Galileo Luna (\$45M Series B, small EFMs, context adherence); Cleanlab TLM (BSDetector self-confidence, arXiv:2308.16175; acqui-hired by Handshake AI Jan 2026); Scite (SciBERT supporting/contrasting, ~1.8B citations, acquired ~\$20.9M); Consensus (\$11.5M Series A, "Consensus Meter"). Finding: RF-023.

Each individual primitive caramel relies on — NLI entailment, contradiction detection, atomic-claim faithfulness, a groundedness pass/fail gate — now ships as a runtime product, often open-source or sub-cent-per-call. **FutureAGI** ships functional analogues of *all five* caramel primitives, with `Groundedness` framed as a CI "release gate." **HHEM** is textbook NLI entailment in a small open encoder; **Lynx** an open Llama-3-70B faithfulness judge; **Scite/Consensus** prove support/contradiction signals are commodity at billion-statement scale. The one *confidence-scoring* product, **Cleanlab TLM, uses model self-confidence** (consistency-sampling + self-reflection) — precisely the approach §7/RF-018 rejects as unsafe — and was acqui-hired out of the standalone race. **The seam:** 100% of this cluster is **runtime answer-scoring that discards the score** (attached to a trace/span); none persists a durable, atomic, source-cited, status-lifecycled verified corpus with belief-revising JTMS. **Implications:** (a) treat the NLI/contradiction engine as a *swappable component* — caramel can build *on* DeBERTa-NLI / HHEM / Lynx rather than train its own; (b) add the **runtime-vs-build-time axis** to the moat; (c) promote **confidence-from-the-evidence-record** as the headline wedge, with TLM (self-confidence) as the named foil — it is the one primitive with no safe competitor.

### 4.14 Build-time-grounding landscape — intent/consensus, not evidence (RF-024)

**Citations:** Tessl (\$125M; see §4.11 [R4 update]); GitHub Spec Kit (MIT, ~113k stars, intent capture, human-review-only); GROUNDING.md (arXiv:2604.21744 — consensus, not evidence; see §4.7); Anthropic SKILL.md / AGENTS.md / Cursor Rules / Continue (intent/convention files, zero truth-verification). Finding: RF-024.

The cluster caramel positions inside captures **developer intent (Spec Kit, Cursor Rules, SKILL.md), community consensus (GROUNDING.md), or effectiveness/security (Tessl + Snyk)** — never the **truth** of a domain claim against its primary-source evidence, and never with a *deterministic* (hard) gate; the closest gates are soft (test-pass, quality-score, system-prompt priority). **The evidence-verified-truth + deterministic-gate cell is genuinely empty.** **Strategic reads:** (a) re-anchor positioning away from "anti-hallucination for OSS APIs" (Tessl's well-capitalized turf) toward **evidence-verified knowledge for high-stakes/regulated domains** with a deterministic gate, where intent-capture and quality-scoring structurally cannot win; (b) treat SKILL.md / GROUNDING.md as **caramel's egress format** (emit verified findings into the agent-context rails the ecosystem already reads) rather than as rivals — already flagged Phase-4 in RF-009/015; (c) Tessl is the standing down-stack monitor item — watch for any factual/citation trust signal on registry artifacts (the Snyk-pattern extended from security to facts).

---

## 5. Known Failure Modes

1. **Silent domain hallucination in generated code.** The central failure mode caramel addresses. **[R2 broadened]** Quantified, multi-domain evidence: the **Judge-Agent study (2026, arXiv:2603.25780) finds 42% of LLM scientific-simulation code is silently wrong across 12 domains** (compiles, runs, appears to converge, fundamentally incorrect) — e.g. a CFL violation → stress wrong by 3x. SciCode: 4.6% pass (2024 baseline; ~58% in 2026 — but the residual ~40% are still silent-domain failures). PKGPT: tobramycin V2 = 149 L (~10-fold high; "13.2 L" expert figure UNVERIFIED; clinical/PK instance). These failures pass compilation and generic tests and are invisible without domain expertise. **Honest 2026 framing:** base models are now strong enough (~58%) that the danger is *silent* failure on the residual, not outright failure. **Disconfirming note (RF-013):** the Judge Agent achieves 42%→1.5% with *automated classical validation*, not a curated knowledge layer — caramel's value is best framed as *semantic* grounding (wrong threshold/variant, no convergence signal) *complementary to* numerical validation, not a replacement for it. This is unproven at 2026 capability and is exactly what Phase-0 arm (b)-vs-(c) must measure.

2. **Context rot across pipeline stages.** GSD identified: context window fill → agent loses prior research context → decisions made without prior findings. Mitigation in v1: state-in-files. Still present if findings aren't mechanically routed to the code stage.

3. **Abstract-level hallucination in research synthesis.** PaperQA2's WikiCrow: 24.9% of Wikipedia citations "cited and unsupported" (source does not support claim). Gene name conflation: 6/9 failure cases without structured parsing. Mitigation: excerpt hashes in `supported_by`, Grobid-level parsing for claim locators.

4. **Overconfidence / uncalibrated output.** PaperQA2: ContraCrow agrees with human experts on 60.4% of claims vs. human-human agreement of 75.5%. System is overconfident relative to inter-rater agreement. Caramel mitigation: `confidence: contested` field, first-class `assumption` type, "the literature doesn't say" as recordable output.

5. **Dependency propagation failure.** If a `verified` finding is later `disputed`, transitive dependents may continue citing it as valid. FINDINGS-SPEC Level-2 propagation rules address this via dirty-marking, but are deferred. Pre-deferral risk: orphaned citations to disputed claims.

6. **Localization fragility in the warm loop.** Mode B entry (complaint-driven) requires mapping vague human complaint to the right finding neighborhood. If localization fails, the wrong subset of claims is updated, and derived code remains stale for the actual issue. Caramel mitigation: atomic findings are highly searchable; agent confirms before acting; correction rate is the mini-eval metric.

7. **Research stage doing domain work the coder should do.** Risk of knowledge-management displacement: agents spend context curating findings rather than building. Mitigation: dedicated research stage, not the coder; hard caps on ontology; mechanical gates.

8. **Skill pack security (distribution risk).** **[R2 re-scope]** Snyk ToxicSkills (scan 2026-02-05): **36%** of skills flawed (13.4% critical) and **76 malicious payloads** across the **ClawHub + skills.sh ecosystem (~3,984 skills)** — an **ecosystem-wide** finding, **not "36.8% of Superpowers skills"** as Round-1 stated. Caramel's skill-pack distribution into that ecosystem must account for this attack surface.

---

## 6. Regulatory / Legal Surface

No regulatory regime directly binds the caramel tool itself. Caramel stores only project files locally, sends nothing externally except chosen LLM/research API calls (Claude Agent SDK, optionally FutureHouse API for life-science domains).

**Use-case exposure (not tool-level):** Caramel targets regulated domains as its beachhead — HIPAA (clinical scoring), GxP/ICH E6 (pharmacometrics/NONMEM), IEC 62304 (medical device software), GDPR (data handling in EU-deployed systems). These regulations constrain the *target project's* build, not caramel itself. The audit byproduct (every domain claim cited in implemented code) may satisfy HIPAA risk documentation or ICH E6 traceability requirements — byproduct value, not product pitch.

**Apache-2.0 dependency chain:** All named dependencies are license-compatible: NetworkX (BSD-3), Tree-sitter (MIT), Graphify (MIT), Grobid (Apache-2.0), PaperQA2 (Apache-2.0), LiteLLM (MIT). **[R3-confirmed via the API/license pages, 2026-06-12]** also Apache-2.0: `futurehouse-client` (FutureHouse/Edison platform client), `nanopub-py` (borrow-only), SciCode (benchmark harness). **No GPL/AGPL in the recommended stack; no Apache-2.0 conflicts.** Operational caveats (terms, not licensing): Semantic Scholar API data is non-redistributive; OpenAlex introduced usage-based pricing Feb 2026; the hosted FutureHouse/Edison + Kosmos services are commercial ToS (an API-usage relationship, not a code dependency). See `specs/research/build-vs-integrate.md` and RF-2026-06-12-015.

---

## 7. Architectural Implications Extracted from Research

### Implication 1: Agentic retrieval loop is architecturally required — fixed pipelines are materially worse

**Source:** PaperQA2 paper (arXiv:2409.13740), §4 and Engineering Blog.
**Finding:** Dynamic tool selection improved accuracy 54%→60% and recall 71%→79% vs. fixed tool ordering. The agent performs citation traversal on only 46% of questions (not always needed). Forced tool ordering imposes unnecessary cost and misses dynamic adaptation.
**What it means for the software:** The research stage (Stage 01 in caramel's pipeline) must implement an agentic loop (retrieve → read → reason about gaps → retrieve again), not a fixed sequence. This is already in the 9-point excellence bar (item 1).
**Design constraint introduced:** The research stage's tool calls must be orchestratable in any order; the agent decides sequence. The relay mechanism (each round produces a round file, orchestrator re-dispatches) is the correct implementation — not a fixed N-step pipeline.
**If ignored:** Research stage produces systematically lower quality findings than PaperQA2 achieves, undermining the knowledge layer's correctness guarantee.

### Implication 2: RCS-style reranking (LLM judges on retrieval, not just embedding) is required for load-bearing claims

**Source:** PaperQA2 paper and Engineering Blog.
**Finding:** Embedding-based retrieval at depth 20 achieves ~95% key passage recall regardless of embedding model — once RCS is in place. Without RCS, embedding model choice matters significantly. RCS is the accuracy-determining step, not the embedding model.
**What it means for the software:** For FINDINGS-SPEC `kind: evidence` claims, excerpt hashes and locators require full-text passage retrieval — not abstract-only. The research stage must retrieve and rerank at passage level, not document level. This maps to capability 2 of the 9-point bar (full-text ingestion with claim-level locators).
**Design constraint introduced:** The `supported_by.locator` and `excerpt_sha256` fields in FINDINGS-SPEC require that the research stage actually reads full text and confirms the excerpt is present at the stated locator before writing the finding. Abstract-only ingestion is disqualifying (stated in caramel.md §3 — confirmed by PaperQA2).
**If ignored:** `supported_by` links cannot be faithfulness-checked; the "does the excerpt actually support the claim?" gate is vacuous.

### Implication 3: Citation graph traversal provides orthogonal signal that keyword/vector search misses

**Source:** PaperQA2 paper (arXiv:2409.13740), citation traversal tool analysis.
**Finding:** Citation traversal on 46% of questions (when evidence score ≥8) adds +4-6pp accuracy without precision harm. Traversal "mirrors the way scientists interact with the literature." Forward citations (papers that cite the source) reveal newer contradictions or corroborations; backward citations reveal foundational claims.
**What it means for the software:** The research stage's citation-following protocol (caramel pipeline §01, "Citation-following protocol") is well-grounded. The overlap filter (α=1/3: citations appearing in ≥1/3 of high-scoring source papers) is a sound heuristic for prioritizing which outward citations to follow.
**Design constraint introduced:** Citation traversal should be triggered conditionally (when evidence score is high enough to trust as a seed), not universally. The triage protocol (foundational / repeatedly-cited / load-bearing) in the pipeline is the right boundary condition.
**If ignored:** Foundational papers contradicting a finding may be missed; the knowledge layer may endorse a claim that the broader literature has contested.

### Implication 4: Claims must be assembled from evidence first; generation constrained by it — not bolted on after

**Source:** PaperQA2 design philosophy + caramel.md §3 (item 4 of 9-point bar).
**Finding:** PaperQA2's "Generate Answer" tool operates on summaries that were retrieved and validated before generation. The system cannot add citations post-hoc to a pre-generated answer. ContraCrow evaluates existing claims against literature — it doesn't generate claims and then check them.
**What it means for the software:** FINDINGS-SPEC `kind: evidence` findings must have `supported_by` populated before the claim is written, not after. The `excerpt_sha256` must be the hash of the passage that was read during research, not a post-hoc lookup.
**Design constraint introduced:** Finding authoring workflow: (1) fetch source, (2) locate excerpt at `locator`, (3) hash excerpt, (4) write claim constrained to what excerpt supports. This is a process constraint on the Domain-Researcher, not a schema constraint (the schema already requires `supported_by` for `kind: evidence`).
**If ignored:** `supported_by` fields may be filled with plausible-sounding locators that don't actually support the claim — the exact failure mode PaperQA2's citation faithfulness check is designed to catch.

### Implication 5: Silent correctness failure in hard-domain code is real, frequent, and not caught by generic tests — domain-specific test cases are required

**Source:** SciCode (arXiv:2407.13168, NeurIPS 2024); PKGPT (Pharmaceutics 2025).
**Finding:** Claude 3.5-Sonnet solves only 4.6% of SciCode problems correctly. PKGPT produces V2 = 149 L vs. 13.2 L for tobramycin — code runs, converges, produces an OFV, is silently 11x wrong. The benchmark requires domain-specific test cases (reproduce known results like Ising phase transition at kT/J ≈ 2.269) to catch these failures; generic compilation/execution tests miss them entirely.
**What it means for the software:** The deferred correctness benchmark (Phase 0 ablation, now benchmark) must use automated test suites (Q1=B) with domain-specific assertions — not just compilation/execution checks. The benchmark domains must have objective, quantitative ground truth (specific parameter values, conservation law satisfaction, known phase transitions).
**Design constraint introduced:** Benchmark domain selection criteria: (a) ground truth is a specific numerical value or conservation law, not a subjective quality judgment; (b) LLMs reliably produce code that compiles but gets the number wrong; (c) the domain has public data/literature sufficient to author FINDINGS-SPEC-quality findings.
**If ignored:** The benchmark cannot distinguish "code that is silently wrong" from "code that is correct" — the experiment has no signal.

### Implication 6: Contradiction detection must be triggered on every new claim ingest, not as a post-hoc pass

**Source:** ContraCrow (PaperQA2 paper, §ContraCrow); FINDINGS-SPEC Level-3.
**Finding:** ContraCrow finds 2.34 contradictions per paper (70% expert-validated) in random biology papers. Contradictions exist silently until systematically sought. At 11-point Likert threshold ≥8: 88% precision, 7% false positive rate. Expert inter-rater agreement: 75.5% — meaning contradiction detection is inherently uncertain.
**What it means for the software:** FINDINGS-SPEC Level-3 (contradiction detection via ContraCrow pattern) is correctly deferred (Appendix B) — it requires LLM judge agents. However, Level-1 structural validation (detecting explicit `contradicts` edges) and Level-2 propagation rules (dirty-marking transitive dependents of `disputed` findings) must precede it. The adjudication queue (proposed edges with `status: draft` until human confirms) is sound.
**Design constraint introduced:** When a new finding is written with a `contradicts` edge to a `verified` finding, it must trigger an adjudication item immediately — not wait for a batch pass. Level-3 agents propose edges; they do not resolve them.
**If ignored:** Contradicting findings coexist silently; coder may cite a `verified` claim that is actually contested in the literature.

### Implication 7 [R2 RESTATED]: The moat is the per-slice integration, not any single mechanism

**Source:** R2 survey adding GROUNDING.md (2604.21744), Kosmos (2511.02824), nanopublications + 2025 knowledge-provenance, Spec Kit Agents (2604.05278), Tessl Registry — on top of DomAgent/GraphRAG/Graphify. Finding: RF-009 (corrected matrix), RF-005 (restated in place).
**Corrected finding:** Round-1's "no competitor has cite-or-flag / excerpt-hashes / status-lifecycle" was **stale and over-claimed**. **Individual mechanisms now have 2026 prior art:** cite-or-flag (GROUNDING.md — refuse-and-cite for hard-domain code), atomic-claim+provenance and contradiction (nanopublications), per-claim traceability (Kosmos), per-stage repo grounding (Spec Kit Agents), versioned shared specs (Tessl). What no single system does is **bundle all six for per-slice, build-time grounding of code against verified domain claims.**
**Restated moat (defensible):** *Caramel is the first to bundle (a) atomic, verified, status-lifecycled claims with (b) claim-level source locators + excerpt-hash faithfulness checks into (c) per-slice dependency-closure routing with (d) a mechanical cite-or-flag gate at code-generation time.* The defensible surface is the **integration**, not any one mechanism. (See §4.7-4.11 and RF-009's mechanism-by-mechanism matrix.)
**Design constraint introduced:** Positioning must say "first to bundle X for per-slice build-time grounding," never "no one has cite-or-flag." A single 2026 citation (GROUNDING.md) refutes the old phrasing. Consider borrowing GROUNDING.md's HC/CP error-vs-warning split (HC ↔ gate-blocking `verified`; CP ↔ `convention`-kind warning).

**[R4 EXTENDED, 2026-06-16 — RF-022/023/024]:** The round-4 competitive deep-dive sharpens this implication along two axes. **(1) The gate/propose-decide pattern is itself now commodity** — Probably, Code Metal, and AUI all ship a deterministic decide-layer (§4.12); so the moat cannot rest on "we have a deterministic gate," only on the *verification oracle* (entailment-over-sources + JTMS) that none of them attempt. **(2) The verification primitives are commodity runtime products** — FutureAGI/HHEM/Lynx/Luna ship entailment, contradiction, and groundedness-gating, often open-source (§4.13). The bundle therefore needs an explicit **runtime-vs-build-time axis**: every competitor *scores a live answer and discards the score*; caramel *persists a durable, atomic, source-cited, status-lifecycled verified corpus with a belief-revising JTMS*, gated at build time. **Restated-again moat:** *first to bundle [atomic + evidence-verified + locator-hashed + status-lifecycled + per-slice-routed + cite-or-flag-gated] knowledge as a **durable corpus for build-time grounding** — as opposed to runtime answer-scoring (the entire eval cluster) or intent/consensus capture (Tessl/Spec Kit/GROUNDING.md).* **Design constraints:** (a) specify the NLI/contradiction engine as a swappable component (may wrap DeBERTa-NLI / HHEM / Lynx — do not make a model load-bearing); (b) promote **confidence-from-the-evidence-record** as a headline differentiator, naming Cleanlab TLM's model-self-confidence as the foil (RF-018); (c) name the persisted, belief-revising `contradicts` JTMS as a top differentiator vs the compute-and-discard competitors (Consensus/Scite/ContraCrow).

### Implication 12 [R2 NEW]: Markdown-frontmatter over RDF is now an *informed* choice — record the justification

**Source:** Nanopublications + 23-ontology survey (RF-010); GROUNDING.md markdown choice; Kosmos's non-RDF store. FINDINGS-SPEC, domain.md §2.
**Finding:** The established atom for "verified claim + provenance + contradictions" is the nanopublication (RDF: assertion/provenance/publicationInfo graphs + 2025 knowledge-provenance graph for supporting+conflicting evidence). Caramel's "no OWL/RDF/SHACL" cap was previously asserted without engaging this. It is now defensible on three grounds: (1) caramel's findings are local, single-project, dual human+LLM — RDF's global-interoperability overhead (IRIs, ontology alignment) buys nothing at 10²-10³ nodes with no server; (2) the hard part is semantic typing, which caramel pushes to LLM judges + human adjudication, where RDF/SHACL add no leverage; (3) lighter peers are converging on markdown (GROUNDING.md) and even the SOTA store (Kosmos) isn't RDF. Caramel sits between GROUNDING.md (prose, document-scoped) and nanopubs (RDF, atom-scoped): **atomic like nanopubs, markdown like GROUNDING.md.**
**Design constraint introduced:** FINDINGS-SPEC must (a) state this markdown-over-RDF rationale explicitly, citing nanopublications, so the cap is informed not blind; (b) keep assertion/provenance/identity/contested-ness as explicitly separated facets (mirroring nanopubs' separation of concerns); (c) reuse nanopub versioning/retraction as the reference model for the `superseded`/`retracted`/`disputed` lifecycle. **This directly feeds FINDINGS-SPEC — the project's most important artifact.**

### Implication 13 [R2 NEW]: Stage-01 stays a relay loop; the shared-store is the latent scale upgrade

**Source:** Kosmos multi-agent-over-shared-store vs PaperQA2 relay loop; PaperArena (2510.10909). Finding: RF-014.
**Finding:** The single agentic loop is superseded as the SOTA *research-product* design (Kosmos coordinates 200 rollouts via a shared world model; PaperQA3 is multimodal), but not for caramel's *bounded* per-project Stage-01. The relay loop's dynamic-tool-ordering advantage (RF-001) survives. Crucially, **caramel's on-disk findings corpus already plays the world-model role** — so the shared-store upgrade is the relay loop *with concurrency*, not a rewrite.
**Design constraint introduced:** Stage-01 = relay loop in Phase 1 (no change). Document "concurrent research sub-agents over the findings corpus" as the Appendix-class scale path, to be benchmarked against the relay loop only if research becomes data-heavy.

### Implication 14 [R3 NEW]: Build vs integrate vs borrow — caramel self-hosts PaperQA2, delegates life-sci discovery to FutureHouse, borrows the rest, and BUILDS only the verified-knowledge layer + per-slice gate

**Source:** Round-3 build-vs-integrate evaluation against real 2026 availability/license/cost/coverage. Decision matrix: `specs/research/build-vs-integrate.md`. Finding: RF-2026-06-12-015. Resolves Q-R2-A (moat) and the "use their API" instinct from Q-R2-C.

**Finding:** With current facts in hand, caramel's build surface collapses to the differentiator and almost nothing else:

- **Research excellence (caps 1–4) = INTEGRATE PaperQA2 as a self-hosted library**, not built. `paper-qa>=5` ("PaperQA2") is **Apache-2.0**, `pip install paper-qa`, usable as a library (`ask()`, `agent_query()`, `Docs`), LiteLLM-backed so it runs on Claude, and self-hostable. It *is* the agentic-retrieval + full-text-ingest + RCS-rerank + citation-traversal machinery Round-1/2 framed as heavy. Stage-01 therefore becomes a **thin driver** over PaperQA2 + an adapter that writes its cited synthesis into atomic FINDINGS-SPEC findings (adding claim-level locators + excerpt hashes). Self-hosting on Claude is **materially cheaper** (~low hundreds of $ in tokens/project) than the per-query hosted API and removes an external dependency.
- **Life-science/chemistry discovery = INTEGRATE the FutureHouse/Edison hosted API** (CROW/FALCON/OWL via the **Apache-2.0** `futurehouse-client`), per caramel.md §3 item 9. Cost ≈ $1–2/query (1–2 credits); free tier 10 credits/mo; **academic .edu = 650 credits/mo free**. Optional, per-domain.
- **nanopublications, Kosmos, GROUNDING.md = BORROW (design only).** Markdown is decided (Q-R2-C=A); emitting RDF/standing up a shared store/integrating a field-doc engine buys nothing at 10²–10³ local nodes with no server. Borrow nanopub facet-separation + versioning/retraction (RF-010), the Kosmos two-kind-provenance model (RF-008), and the GROUNDING.md HC/CP error-vs-warning split (RF-009). Kosmos hosted is **$200/run** — overkill for bounded per-project research; the shared-store pattern stays the Appendix-class scale upgrade (Implication 13). Optional Phase-4 byproducts: emit nanopub-compatible RDF and/or a GROUNDING.md field doc for ecosystem interop.
- **Deferred benchmark = INTEGRATE the SciCode harness** (**Apache-2.0**: harness + gold + scientist background, domain already locked to 2D Ising/Metropolis, RF-007). Position caramel's *semantic* grounding as **complementary to** Judge-Agent-style numerical validation, not a replacement (RF-013) — caramel builds no general numerical-validation engine.
- **Caramel BUILDS only:** FINDINGS-SPEC + its validator (status lifecycle with the "nothing builds on `disputed`" gate; excerpt-hash faithfulness; the `contradicts` adjudication-edge schema); **per-slice dependency-closure routing** over frontmatter; the **cite-or-flag gate** at code generation; and the thin stage glue that drives PaperQA2. Nothing off-the-shelf does this bundle (six-mechanism matrix, RF-009).

**License flags:** **No Apache-2.0 conflicts.** PaperQA2, futurehouse-client, nanopub-py, SciCode are all Apache-2.0; Grobid Apache-2.0; LiteLLM MIT; NetworkX/Tree-sitter/Graphify BSD-3/MIT. Operational caveats only (not licensing): Semantic Scholar's non-redistributive data ToS; OpenAlex usage-based pricing introduced Feb 2026; the hosted FutureHouse/Edison + Kosmos services are commercial ToS — an API-usage relationship, not a code dependency, so they do not touch caramel's Apache-2.0 licensing.

**Moat consequence (Q-R2-A resolved):** **A — integration-moat**, framed honestly with **C — complementary-infrastructure**. Heavy API/library delegation *sharpens* the moat: after the borrowable machinery is delegated, what remains un-integrated is exactly caramel's bundle (atomic + verified + status-lifecycled + locator-hashed claims, per-slice dependency-closure routed, cite-or-flag gated at code-generation time). Positioning stays "first to bundle [X] for per-slice build-time grounding" (A); the complementary-to-numerical-validation / can-emit-GROUNDING.md story is the honest validation-boundary framing (C), not the headline. Delegation is the "composable outward" principle (caramel.md §5), i.e. evidence *for* A.

**Design constraint introduced:** (1) Stage-01 vendors PaperQA2 and is implemented as a driver+adapter, not a from-scratch research engine; (2) FutureHouse delegation is the life-sci/chem discovery path (Phase 2/4); (3) nanopub/Kosmos/GROUNDING.md/SciCode are borrow-or-reuse, never reimplemented; (4) caramel's own code is confined to the knowledge layer + routing + gate; (5) positioning uses moat A framed with C.

### Implication 8: Phase 1 research capabilities 1–4 are sufficient and well-grounded; deferring 5–9 is correct

**Source:** PaperQA2 paper (source of capabilities 5-9 origins); caramel Q9.
**Finding:** PaperQA2 achieves its highest gains from capabilities 1-4 (agentic retrieval, full-text ingestion with RCS, citation traversal, citations-before-synthesis). Capabilities 5-9 (contradiction mining, source integrity, build-driven gap identification, calibrated output, FutureHouse delegation) require additional infrastructure (LLM judges, Semantic Scholar retraction API, assumption-queue management). Q9=B (Phase 1 = caps 1-4) is supported by PaperQA2's ablation showing these four are the primary drivers of superhuman performance.
**Design constraint introduced:** Phase 1 research stage must implement caps 1-4 at quality sufficient to produce FINDINGS-SPEC-valid findings. "Sufficient" means: full-text ingestion with Grobid-level locators, citation traversal outward 2-3 levels, claims from evidence before generation. The RCS pattern (LLM reranking before accepting a passage as supporting evidence) must be present even in Phase 1.

**R1 confirmation (Q-R1-E=A, 2026-06-12):** Confirmed. Capabilities 1–4 + the RCS pattern are the Phase-1 scope. The RCS-before-`supported_by` constraint is now confirmed (not provisional): an LLM must evaluate passage relevance/faithfulness before a passage is accepted into `supported_by`. This is a process constraint on the Domain-Researcher, not a schema constraint.

---

### Implication 9: Adjudication queue = inline draft status on `contradicts` edge (Phase-1 schema requirement)

**Source:** ContraCrow design; Q-R1-D=A (operator decision, 2026-06-12).
**Finding:** Contradiction edges proposed by agents carry `status: draft, proposed_by: <agent-name>` inline on the `contradicts` edge in the finding's frontmatter. The gate validator surfaces draft contradictions and blocks the finding from advancing to `verified` until a human adjudicates. Draft-edge support is a **Phase-1 schema** requirement even though LLM judge agents (which propose edges) are Phase 2. This avoids a Phase-2 schema migration.
**Design constraint introduced:** FINDINGS-SPEC v0.1 must define the `contradicts` edge as: `contradicts: [{id: F-XXX, status: draft|confirmed|rejected, proposed_by: <agent-name>}]`. Gate validator: any finding with a `draft` `contradicts` edge is blocked from `verified` status. LLM agents that can *propose* such edges are Phase 2; the schema that accepts them is Phase 1.
**Why this approach (not a separate queue file):** Inline keeps provenance atomic per finding. A separate queue file creates a synchronization problem: the finding and its contradiction queue entry can diverge. Inline is consistent with the "complexity lives in the file system" principle (per GSD, inherited by caramel).

---

### Implication 10: Excerpt hash requirement split by source accessibility

**Source:** Q-R1-G=C (operator decision, 2026-06-12).
**Finding:** `excerpt_sha256` is **required for parseable web/arXiv (HTML) sources** — it gates `kind: evidence` acceptance for these. For **paywalled PDF sources** (requiring Grobid-level parsing), it is **optional in Phase 1** (Grobid infrastructure is not a Phase-1 blocker). This split keeps the faithfulness gate real where it is cheap to enforce without blocking Phase 1 on PDF parsing infrastructure.
**Design constraint introduced:** FINDINGS-SPEC validator must check: if `kind: evidence` AND source URL is HTML-parseable (arXiv HTML, public web pages) → `excerpt_sha256` required. If source is paywalled PDF → `excerpt_sha256` optional (absence is noted but not blocking). Phase-2 tightens this to required for all sources once Grobid integration is built.
**Fallback:** If the split is too complex to implement in Phase-1 validation, fall back to Q-R1-G=B (optional everywhere in Phase 1, required in Phase 2).

---

### Implication 11: Benchmark primary domain = SciCode 2D Ising/Metropolis; stretch = popPK via PKPy (Phase-1 deferred)

**Source:** Q-R1-A=C, Q-R1-B=A, Q-R1-C=A (operator decisions, 2026-06-12).
**Finding:** The deferred correctness benchmark uses: (primary) SciCode 2D Ising model / Metropolis algorithm — exact answer kT/J ≈ 2.269, public test harness + gold solutions + scientist-written background descriptions; (stretch) population pharmacokinetics via PKPy Python framework (NONMEM dropped). Both domains satisfy the three benchmark criteria: deep domain reasoning, measurable objective ground truth, public data sufficient for FINDINGS-SPEC-quality findings. Benchmark structure is provisional (both domains); final task count + domain set locked at benchmark-planning time. Benchmark is deferred — not a Phase-1 gate.
**Design constraint introduced:** Benchmark arm (c) authorship for Ising domain can use SciCode's scientist-written background descriptions as source material, formatted to FINDINGS-SPEC standard. No new infra required: SciCode GitHub provides the test harness. PopPK arm uses PKPy datasets (Theophylline/Tobramycin); operator must learn PK concepts sufficient to author findings (partial expertise acknowledged).

---

## 8. Open Questions — Status After Round 1

Round 1 answers received 2026-06-12. All five R1 findings (F1–F5) confirmed by operator. No Round 2 needed. Converged to research-summary.

**Resolved (Q-R1 answers):**
- Q-R1-A (popPK expertise): C — PKPy-based popPK kept as stretch domain; NONMEM dropped.
- Q-R1-B (SciCode subfield): A — 2D Ising/Metropolis as primary hard domain. Locked.
- Q-R1-C (one vs. two domains): A provisional — both domains, final set locked at benchmark-planning time.
- Q-R1-D (adjudication queue schema): A — inline draft status on `contradicts` edge. Phase-1 schema requirement.
- Q-R1-E (Phase-1 scope): A — Q9=B stands; capabilities 1–4 + RCS pattern confirmed for Phase 1.
- Q-R1-F (v1 characterization): B — corrected. v1 has status lifecycle + confidence + provenance; lacks mechanical layer (locators, hashes, closure, cite-or-flag). v2 FINDINGS-SPEC is evolution, not replacement.
- Q-R1-G (excerpt hash strictness): C — required for HTML/arXiv sources; optional for paywalled PDFs.

**Still open / deferred:**
- Optimal RCS depth for caramel given Claude API cost constraints — defer to Stage 02.
- Dependency closure computation at Phase 1 scale — defer to Stage 04.
- Phase 2 capabilities 5–9 (contradiction detection via LLM agents, source integrity, build-driven gap ID, FutureHouse delegation) — Phase 2 scope.
- Final benchmark domain set + task count — locked at benchmark-planning time.
- Localization mini-eval metric (localization correction rate) — defer to benchmark planning.
- Skill-pack security review (Snyk ToxicSkills concern) — defer to ecosystem phase / Stage 04.
