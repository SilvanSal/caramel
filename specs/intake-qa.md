# Intake Q&A
_Intake pass: 2026-06-12_

_All answers recorded by the orchestrator at the Stage 00.5 gate (2026-06-12)._

> **Meta-decision — re-contextualizes Q1, Q2, Q4, Q7.** Phase 0 is **dropped as a hard gate**: the knowledge-layer thesis is taken as an accepted premise (prior evidence: Jacquard v1, IfcOracle). The 3-arm ablation survives as a **deferred correctness benchmark** (published evidence), not a blocker on Phase 1. Constitution non-negotiable #6 was amended accordingly. So the Phase-0 mechanics questions below (Q1 scoring, Q2 tasks, Q4 arm-(c) authorship) now scope that **deferred benchmark**, not a gate.

## Q1: Phase 0 correctness metric — how is "correctness of generated domain code" scored?

The entire Phase 0 decision rule ("if (c) > (b) > (a), the context-compiler thesis holds") rests on a single primary metric — correctness of generated domain code — but no scoring rubric, judge, or pass/fail criterion is defined. If this is left underspecified, the experiment cannot produce a defensible result, and Phase 1 has no gate to clear.

A. **Domain-expert manual review with a predefined checklist** — the operator (or a collaborator with relevant domain knowledge) scores each arm's output against a written rubric (e.g., correct threshold values, correct equation variant, correct constraint handling) for each build task; pass/fail at the claim level, aggregate score per arm.
B. **Automated test suite authored before the arms run** (recommended — this makes the gate mechanical, mirrors the "gates are mechanical" non-negotiable, minimizes scorer bias between arms, and is auditable; the test suite becomes a deliverable of Phase 0 itself)
C. **LLM judge scoring** — a separate LLM evaluator, prompted with domain ground truth, scores each arm's output; fast but introduces a second model's domain knowledge as a confound.
D. **Hybrid: automated tests for objective claims (thresholds, equations), human review for structural/architectural correctness** — splits the metric by claim type; more effort but cleaner signal per claim class.

**Answer:** **B** — automated test suite authored before the arms run.
Operator note: model the suite on **Jacquard v1's TDD / eval-spec gate** (pass/fail conditions defined before any implementation). Now scopes the scoring of the *deferred* correctness benchmark, not a Phase-1 gate.

---

## Q2: Phase 0 task selection — which 3–5 hard-domain build tasks are used?

The choice of tasks directly determines whether Phase 0 returns a generalizable signal or a cherry-picked one. Tasks too easy (shallow domain) make all three arms succeed and produce no differential; tasks too hard (novel research frontier) make all three arms fail. The selection also fixes which domain expertise is needed to author the Phase 0 arm (c) findings.

A. **Single domain, deep** — 3–5 tasks all within one domain the operator knows well (e.g., clinical scoring); maximizes finding-authoring quality for arm (c) but limits generalizability of the result.
B. **Two domains, spread** — tasks split across two domains (e.g., clinical + signal processing); tests whether the mechanism generalizes across domain boundaries at acceptable cost.
C. **Operator-chosen tasks from the v1 Jacquard history** (recommended — the operator already has ground truth and domain context for tasks they previously built with v1; this minimizes task-definition effort and enables a direct v1-vs-v2 comparison as a secondary signal)
D. **Synthetic benchmark tasks designed to isolate specific failure modes** (hallucinated threshold, wrong equation variant, silent constraint violation) — maximizes diagnostic clarity but requires significant upfront design effort and may not reflect real build complexity.
E. **Tasks drawn from a regulated-domain client or collaborator's real backlog** — maximizes ecological validity and potential adoption signal, but introduces timeline dependency on a third party.

**Answer:** **Custom (blends C + new hard domains).** Real ground-truth tasks the operator already has:
- **IfcOracle** — built with Jacquard v1 (operator has ground truth; enables a direct v1-vs-v2 comparison).
- **Nemos** — built with **vanilla Claude Code** (not Jacquard); a ready-made arm-(a)-style baseline contrast the operator already owns.

**Plus ~2 genuinely hard public-data domains** — deep scientific / pharma algorithms where correctness needs real reasoning, not recall; must be measurable and have sufficient public data. These two are **handed to Stage 01 (Domain-Researcher) to propose** as candidates with justification (depth, measurability, public-data availability). Part of the deferred benchmark.

---

## Q3: v2 origin — fresh build or fork of the v1 Jacquard pipeline?

The blueprint describes "reusable stage skeletons" as a Phase 1 deliverable and references v1 throughout, but never states whether Phase 1 is written from scratch, forked from the v1 codebase, or built as an evolution of v1 in-place. This decision affects the starting state of the repo, whether v1 technical debt is inherited, and how the pipeline currently being used to build caramel (the Jacquard v1 pipeline) relates to the thing being built.

A. **Fresh build, no fork** — Phase 1 code is written from scratch; v1 is a reference only; the caramel repo starts clean. Avoids inheriting v1 technical debt; higher initial effort.
B. **Fork v1, evolve in-place** — the caramel repo forks the v1 Jacquard repo and Phase 1 stages replace v1 stages incrementally; preserves v1 commit history and any reusable utilities.
C. **Selective extraction** — specific v1 components (e.g., a research stage, a gate validator) are extracted and adapted; the rest is rewritten. Middle path; requires judgment about what to carry over.
D. **Fresh build, but v1 continues to run in parallel as the build tool** (recommended — this is the safest interpretation of the current setup: caramel is being built *using* the v1 Jacquard pipeline, so v1 is the operator toolchain while v2 is the artifact; a fork would conflate the two and risk breaking the build tool mid-build)

**Answer:** **D / A** — fresh build, no fork; v1 Jacquard keeps running beside caramel as the build tool (the sibling-repo setup already in place). v1 informs v2 by **study**, not code import.

**Standing research directive (added by operator, binding on Stage 01):** treat v1 Jacquard as an **important reference** — to the operator's knowledge *no other pipeline has the verified-knowledge-layer mechanism* — and go **much deeper** into what **Perplexity Deep Research / FutureHouse-style agentic deep-research systems** do, and what caramel needs from that direction.

---

## Q4: Phase 0 arm (c) authorship — who writes the hand-curated findings, and at what quality bar?

Arm (c) ("pipeline with hand-curated atomic findings — a human faking the context compiler's output") is the critical test arm. Its result is only interpretable if the hand-curated findings are genuinely representative of what the Phase 1 research engine should eventually produce: atomic, cited, correctly typed, with real locators. If the findings are low quality, arm (c) failing to beat arm (b) proves nothing about the thesis.

A. **Operator alone authors all findings for all tasks** — fastest to start, but the operator's time is the bottleneck and there is a risk of unconscious bias (the operator knows the right answer and may inadvertently over-specify).
B. **Operator authors findings; a second reviewer (domain collaborator) validates claim accuracy and atomicity** — adds quality control at the cost of coordinating an external collaborator.
C. **Findings are authored against a pre-written finding quality rubric derived from FINDINGS-SPEC v0.1** (recommended — the rubric forces the operator to meet the same schema contract that the eventual research engine must meet, making arm (c) a fair proxy; it also produces the rubric as a reusable Phase 1 artifact; this can be done by the operator alone)
D. **Findings are authored by a domain expert who is not the pipeline operator** — maximizes domain accuracy but requires recruiting a collaborator and briefing them on FINDINGS-SPEC; significant coordination cost.
E. **Findings are partially generated by the Phase 1 research engine prototype and then human-edited** — not viable for Phase 0 (Phase 1 is gated behind Phase 0); included to exclude this option explicitly.

**Answer:** **C** — findings authored against a quality rubric derived from FINDINGS-SPEC v0.1; the rubric becomes a reusable artifact. Applies to the deferred benchmark's arm (c).

---

## Q5: FINDINGS-SPEC ownership boundary — is FINDINGS-SPEC v0.1 a build-tool contract, a product contract, or both?

FINDINGS-SPEC.md is simultaneously the schema for caramel's own knowledge layer (findings produced while building caramel) and the schema that the finished Jacquard v2 product imposes on target projects. These are two different consumers with potentially different evolution pressures. Conflating them risks the product schema being dragged by the build's own bookkeeping needs, or the build being constrained by product stability commitments.

A. **Single schema serves both** — caramel's build findings and target-project findings use the same FINDINGS-SPEC v0.1; any schema change requires versioning discipline affecting both consumers simultaneously.
B. **Product schema is FINDINGS-SPEC; build findings use a lighter internal format** — the build's own working notes do not need the full typed schema; only findings that the product itself produces (in target projects) must conform to FINDINGS-SPEC.
C. **Single schema serves both, but with a declared namespace or tag distinguishing build-time from product findings** (recommended — keeps one schema to maintain while making the boundary explicit and auditable; the `kind: decision` and `kind: convention` node types already accommodate build-time-only entries; no new format to design)
D. **Fork the schema at Phase 1 completion** — start with one schema, split into build and product variants once Phase 1 demonstrates what the real divergence pressures are; defers a decision that cannot be made without more information.

**Answer:** **C** — single schema with a namespace/tag distinguishing build-time from product findings (`kind: decision` / `convention` already cover build-only entries). **Fallback to D** (fork the schema at Phase 1 completion) only if real divergence pressure appears.

---

## Q6: CLI surface — what is the "thin CLI" (`state`, `gate`, `route`) actually delivered as in Phase 1?

Phase 1 specifies "the thin CLI (`state`, `gate`, `route` via dependency closure)" as a core deliverable but does not specify the language, runtime, or distribution mechanism. This is not purely a language preference question: the choice determines how the CLI is invoked by Claude Code / Superpowers skills, how it is installed on developer machines, and whether it can be used as a library by the pipeline stages themselves.

A. **Python script(s) with a `pyproject.toml` / `uv` install** — natural fit for NetworkX (dependency-closure), compatible with FutureHouse API clients, widely available on developer machines; installable as a CLI via `pip install -e .` or `uvx`.
B. **TypeScript / Node.js CLI (e.g., built with `commander` or `oclif`)** — aligns with Claude Code's own tooling ecosystem (TypeScript SDK, Claude Code plugins); familiar to many JS-stack developers; dependency-closure over frontmatter is straightforward.
C. **Shell scripts (`bash` / `zsh`) with a thin YAML parser** — zero runtime dependency, maximum portability; but dependency-closure graph traversal in shell is fragile at any scale.
D. **Python with a clean library API and a thin CLI wrapper** (recommended — separates the graph traversal logic (testable as a library) from the CLI surface (thin, swappable); NetworkX is the named Graphify substrate and is Python-native; the framework's own test suite (Phase 1) is easiest to write in the same language; and the Claude Agent SDK has a Python client)

**Answer:** **D** — **Python**: a testable library core + a thin CLI wrapper. Locks the language (deferred constitution tech-stack item); version/tooling pinned at Stage 02.

---

## Q7: Mode B localization — what is the minimum viable localization mechanism for Phase 0's mini-eval?

The blueprint assigns localization quality its own mini-eval in Phase 0 ("can a vague complaint be mapped to the right node neighborhood reliably enough to trust?") but does not specify how localization is implemented for the eval — it must work before any product code is written. Without a concrete localization mechanism to evaluate, the mini-eval has no subject.

A. **Pure keyword / frontmatter search** — localization is a grep over `claim:` fields and `id` tags; human selects from ranked matches. Fastest to implement manually; baseline for the mini-eval.
B. **LLM embedding similarity over finding claims** — vague complaint is embedded and compared to finding claim embeddings; top-K returned for human confirmation. Requires an embedding call but no product code.
C. **Structured complaint template** — the human fills a lightweight template (affected domain concept, symptom, suspected finding IDs) before localization runs; shifts cognitive work to the human but makes the eval cleaner.
D. **LLM-driven localization prompted with the full finding index** (recommended — this is what the eventual product will do; running it manually against hand-curated findings in Phase 0 gives a fair signal for the mini-eval with zero product code; the operator confirms or corrects, and that correction rate is the metric)

**Answer:** **D** — LLM-driven localization prompted with the full finding index; operator confirms/corrects, correction rate is the metric. Note: localization is part of the **deferred** Mode-B / interface mini-eval; with Phase 0 dropped as a gate this is not Phase-1 core work — recorded as the chosen mechanism for when localization is evaluated.

---

## Q8: Interaction checkpoint design — when and how are in-phase checkpoints declared and surfaced?

The blueprint explicitly defers the checkpoint design ("exactly which phases get in-phase checkpoints, and how they're declared and surfaced, is deferred — it needs its own design pass") while simultaneously making "declared interaction, not improvised blocking" a non-negotiable. This gap means Phase 1 stage skeletons cannot be written without deciding at minimum which stages have checkpoints and what triggers them.

A. **Checkpoints are declared in a stage's manifest file** (input/output/checkpoint spec as YAML frontmatter on each stage skeleton); the CLI reads the manifest and blocks at declared points — fully mechanical, aligns with the "gates are mechanical" non-negotiable.
B. **Checkpoints are a special finding kind (`kind: decision`) that the stage emits and the gate validator requires a human to resolve before advancing** — reuses the existing schema; checkpoints become a subset of the gate mechanism rather than a separate concept.
C. **Checkpoints are declared in `STATE.md`** (`.jacquard/STATE.md`) as a list of pending human decisions per phase; the operator resolves them in a session and the next stage does not start until the list is empty.
D. **Each stage has a hardcoded pre/post checkpoint; the design is revisited in Phase 2** (recommended — this defers the full checkpoint design to Phase 2 as the blueprint states, while giving Phase 1 enough structure to write testable stage skeletons; the pre/post pattern is the minimum viable declared-interaction model and avoids improvised blocking)

**Answer:** **D** — hardcoded pre/post checkpoint per stage; full declared-checkpoint design revisited in Phase 2.
(Note the affinity with Q10/Q8-A: once Phase 1 stages carry a machine-readable manifest (Q10=B), checkpoints can later migrate into that manifest — option A — without a redesign.)

---

## Q9: Research engine scope for Phase 1 — which of the nine research-excellence capabilities are in scope for Phase 1 core vs. Phase 2?

The blueprint lists nine capabilities that make the research stage "excellent" (agentic iterative retrieval, full-text ingestion, citation-graph traversal, etc.) but assigns all of them to "the research engine" without specifying which subset is required for Phase 1 ("reusable stage skeletons") vs. which are Phase 2 ("stages as reusable skills, Mode A end-to-end"). Phase 1 stage skeletons that omit critical capabilities will make Phase 2 a rewrite rather than an integration.

A. **All nine capabilities in Phase 1** — the research stage is fully implemented to the excellence bar before the two-mode pipeline is built; no rework in Phase 2 but Phase 1 scope expands significantly.
B. **Capabilities 1–4 in Phase 1 (retrieval loop, full-text ingestion, citation traversal, citations-before-synthesis); 5–9 deferred to Phase 2** — the four that affect output correctness most directly are in core; contradiction mining, integrity checks, gap identification, calibration, and delegation are added in Phase 2.
C. **Capability 1 (agentic iterative retrieval) + capability 8 (calibrated output) in Phase 1; full bar in Phase 2** — minimum viable research stage that can produce findings good enough for the Phase 1 test suite; everything else added when the mode pipeline demands it.
D. **Phase 1 delivers a research stage interface contract (inputs/outputs/schema) and a stub implementation; full capabilities in Phase 2** (recommended — aligns with the "thin CLI + reusable stage skeletons + framework test suite" framing of Phase 1; the stub must produce valid FINDINGS-SPEC output so the gate validator and test suite can be written against real schema; it does not need to be research-excellent to unblock Phase 2)

**Answer:** **B** _(provisional — operator flagged "might change")._ Capabilities 1–4 (agentic iterative retrieval, full-text ingestion, citation-graph traversal, citations-before-synthesis) in Phase 1; capabilities 5–9 (contradiction mining, source-integrity assessment, build-driven gap identification, calibrated output, FutureHouse delegation) deferred to Phase 2. Subject to revision after Stage 01's research into deep-research systems (see Q3 directive).

---

## Q10: Two-mode pipeline entry — is Mode B ("warm loop") a Phase 2 feature or a Phase 1 design constraint?

The blueprint's roadmap places Mode B implementation in Phase 2, but the core principle "stages are reusable units, not a hardcoded chain" is a Phase 1 non-negotiable. If Mode B's entry-point model (complaint-driven vs. ingest-driven, partial stage closure computation) is not designed into Phase 1 stage skeletons from the start, Phase 2 may require structural refactoring of Phase 1 deliverables — violating the "reusable units" principle in practice even while stating it.

A. **Mode B is purely a Phase 2 concern** — Phase 1 builds stages in order; Mode B entry points and closure computation are added in Phase 2 without changing Phase 1 stage APIs.
B. **Phase 1 stage skeletons must declare their dependency graph (inputs, outputs, affected finding-node types) in a machine-readable manifest** so that Phase 2 closure computation can route through them without modifications — Mode B is Phase 2, but its contract is Phase 1. (recommended — this is the minimum design investment in Phase 1 that makes "stages are reusable units" an auditable claim rather than a statement; the manifests are small, testable, and become Phase 2's routing table)
C. **Phase 1 implements a minimal Mode B stub** (one hard-coded complaint entry point for one stage transition) so the warm loop is tested end-to-end before Phase 2 generalizes it.
D. **Phase 1 defers the entire reusability question to Phase 2** — stages are written as a hardcoded chain and refactored in Phase 2; accepted technical debt with a known refactor cost.

**Answer:** **B** — Mode B (warm loop) is a Phase-2 feature, but its **contract** is Phase 1: each stage skeleton declares its inputs / outputs / affected-node-types in a machine-readable manifest, so Phase-2 closure routing plugs in without a refactor (makes "stages are reusable units" auditable).
Operator note: **Mode B reuses Mode A stages** — the manifests are exactly what makes that reuse clean.
