# The Agentic Pipeline Landscape — Reassessed from the Jacquard v2 Core

*Companion to the Jacquard v2 Blueprint (rev. 3). Figures and status as of mid-2026. Each entry: what it is, what it proved that we adopted, where it stops short of our thesis, and our relationship to it.*

-----

## Superpowers (obra / Jesse Vincent)

**What it is:** The category leader in methodology enforcement for Claude Code — ~147k stars since Oct 2025, distributed via the official plugin marketplace. Skills auto-trigger as mandatory workflows (brainstorm → plan → TDD → subagent dispatch → review) rather than suggestions; works across Claude Code, Cursor, Codex, Gemini CLI and others.

**What it proved, and we adopted:** Skills as the delivery mechanism (our stages ship the same way); auto-triggering as the answer to “the orchestrator forgot to read the stage file”; graceful degradation (small task → small subset of skills), which informed our two-mode design.

**Where it stops short of our thesis:** It enforces *process* discipline, not *knowledge* correctness. Nothing in it knows whether the domain claim behind the code is true, contested, or hallucinated. Its known failure modes also shaped us by negation: community complaints of over-engineering everything, and interactive Q&A that blocks builds mid-flight — the reason our checkpoints are *declared, not improvised*.

**Relationship: host ecosystem, not rival.** Our research/knowledge skill pack should run *inside* Superpowers. Honest threat assessment: Superpowers could add a research skill in a weekend; what it cannot cheaply retrofit is the findings ontology, the routing closure, and the comprehension interface built on them. That gap is our entire defensible surface — guard it with research depth, not orchestration features.

## GSD — Get Shit Done

**What it is:** ~51k stars; the best-engineered answer to context rot. Fresh orchestrator per phase kept under ~50% context, orchestrators never touch files, all state persisted to disk as markdown, atomic commit per task, goal-backward verification (“what must be TRUE?”), and a 90+ file test suite for the framework itself.

**What it proved, and we adopted:** Most of our pipeline mechanics are GSD patterns, openly borrowed — state-in-files, per-phase coordinators, atomic commits, goal-backward review, framework-tests-itself. Its core maxim (“complexity lives in the file system, not the context window”) is our principle #1.

**Where it stops short:** GSD manages *context health*; it has no notion of whether the content flowing through that healthy context is domain-correct. It optimizes the pipes; we claim the value is in verifying the water.

**Relationship: pattern source.** Possibly also a host (our knowledge layer composes with its phase structure). No rivalry — different layer of the stack.

## GitHub Spec Kit

**What it is:** ~90k stars, vendor-backed, the institutional pick for spec-driven development. CLI supporting 30+ agents; a “constitution” of immutable project principles; specify → plan → tasks → implement.

**What it proved, and we adopted:** Spec-first and eval-first framing; the constitution idea echoes in our hard-capped, versioned FINDINGS-SPEC. Maximum portability as a distribution philosophy.

**Where it stops short:** A spec records what the team *decided*; it carries no machinery for whether the decision rests on verified domain knowledge. Specs written on hallucinated premises are faithfully implemented wrong. We sit one layer beneath: findings justify specs.

**Relationship: compatible standard.** Our knowledge layer can feed Spec Kit specs; “Jacquard findings → Spec Kit constitution” is a plausible integration story for enterprise users already standardized on it.

## OpenSpec

**What it is:** ~52k stars, the most actively maintained lightweight option, built for brownfield work. Strict proposal → apply → archive state machine; `specs/` as current truth, `changes/` holding delta-spec proposals.

**What it proved, and we adopted:** Our Mode B warm loop’s change management is OpenSpec’s model nearly verbatim — `changes/` proposals as the only path to code modification, which is also how our UI’s “writes to knowledge and decisions, never code” rule lands in the file system.

**Where it stops short:** Delta specs track *what* is changing, not *why it is true*. No provenance, no contradiction handling, no notion of a claim.

**Relationship: pattern source for the warm loop.** Direct adoption, with the knowledge layer added underneath.

## BMAD-METHOD

**What it is:** ~47k stars; 12+ role agents across the full SDLC (PM, architect, UX, dev, QA). The closest analogue to original Jacquard’s shape.

**What it proved:** Multi-role agent teams can work at adoption scale — original Jacquard’s instinct wasn’t wrong.

**Where it stops short / cautionary value:** Widely criticized as heavy; the ceremony tax is real and is precisely what our two-mode design and stage reusability exist to avoid. BMAD is the timeline where Jacquard kept its 11-stage monolith.

**Relationship: cautionary tale, occasionally a pattern source for role design.**

## Tessl

**What it is:** Commercial spec/skill registry with published before/after benchmarks (e.g., vendor skills lifting task success from ~47% baselines to 84–96%).

**What it proved, and we adopted:** Evidence as the adoption currency. Our Phase-0-before-anything rule and “publish the ablation delta” stance are the Tessl norm applied to ourselves.

**Relationship: norm-setter; possible future registry channel for domain finding-packs (Appendix F).**

## Adjacent, not competitors

**FutureHouse / PaperQA2:** The research-excellence reference — agentic literature retrieval exceeding PhD-level accuracy, citation-graph traversal, continuous contradiction detection (ContraCrow). Source of our nine-point research bar and our delegation target for life-science discovery. Relationship: capability supplier, item 9 of the bar.

**Graphify:** MIT-licensed markdown/code → NetworkX knowledge-graph extraction (Tree-sitter ASTs + LLM concept extraction). Deferred to Appendix A: the core needs only dependency-closure over frontmatter, but if global graph views are ever unlocked, Graphify is adopted, never rebuilt.

-----

## Synthesis: where the seam is

Every leader above converged on the same two lessons — **state lives in files** and **enforcement must be mechanical** — and then differentiated on orchestration ergonomics. All of them, without exception, treat the knowledge their agents build *from* as out of scope: Superpowers disciplines the process, GSD protects the context, Spec Kit and OpenSpec govern the specs, BMAD staffs the roles, Tessl benchmarks the skills. None can answer: *is the domain claim this code rests on true, contested, or invented?*

That unanswered question is Jacquard’s seam, and the strategy follows from it: adopt their solved problems wholesale (we did — most of Part I §5 is their convergence), compose with their ecosystems rather than fight them (skills inside Superpowers, deltas like OpenSpec, specs feeding Spec Kit), and spend all original effort on the one layer none of them have — verified, routable, comprehensible domain knowledge — pending Phase 0 proving it pays.