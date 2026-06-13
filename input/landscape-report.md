# The Agentic Pipeline Landscape - Reassessed from the Jacquard v2 Core

_Companion to the Jacquard v2 Blueprint (rev. 3). Figures and status as of mid-2026. Each entry: what it is, what it proved that we adopted, where it stops short of our thesis, and our relationship to it._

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

### Public-Vs-Startup Implication

This scan strengthens the case for a public five-minute core. Generic workflow space is already crowded; hiding caramel until it is a full pipeline would make it look like a late entrant. The defensible move is to publish the narrow thing competitors do not have:

1. `FINDINGS-SPEC v0.2`
2. a validator/router/gate CLI that runs locally in five minutes
3. a tiny hard-domain demo where vanilla/prose/atomic behavior differs
4. compatibility with existing agent ecosystems instead of a new orchestration religion

Career upside and startup optionality are aligned here: if the public core becomes the legible standard for "verified knowledge routed into coding agents," stars and adoption become distribution. Commercialization can sit later on hosted/team surfaces, dashboards, managed benchmark reports, domain packs, and enterprise policy/governance, while the protocol remains open.

-----

## Synthesis: Where The Seam Is

Every leader above converged on the same two lessons: **state lives in files** and **enforcement must be mechanical**. The 2026 GitHub scan adds a third convergence: agents need evidence-backed claims, proof artifacts, and grounded memory. But the same gap remains: these projects generally validate workflow, memory, specs, or done-claims. They do not yet bundle source-entailment-checked domain claims, contradiction lifecycle, per-slice routing, and cite-or-flag enforcement for code/test generation.

That unanswered question is Jacquard's seam, and the strategy follows from it: adopt their solved problems wholesale, compose with their ecosystems rather than fight them, and spend all original effort on the one layer the scan still does not show as solved: verified, routable, comprehensible domain knowledge grounded by entailment and enforced at build time.
