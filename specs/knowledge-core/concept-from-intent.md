# Concept from Intent (Agent A — the user's lens)

_Feature: knowledge-core · Conception pass: 2026-06-13 · Stage 03, Agent A_

> This is the **operator's lens** in the Conception triangulation. It articulates what the operator wants, believes, and assumes — as faithfully and sharply as possible, **without correcting it toward the research** (that is the adjudicator's job, fed by Agent B). Every claim is cited to its source. The closing section names the load-bearing assumptions the adjudicator must test.
>
> Sources: blueprint `input/caramel.md` (rev. 3, primary intent), `input/FINDINGS-SPEC.md`, `input/landscape-report.md`, `specs/intake-brief.md`, `specs/intake-qa.md`, `specs/constitution.md`, `CLAUDE.md`. Informed by (not derived from) `specs/research/domain.md`.

---

## 1. Core concept — what the operator is building, in one paragraph

The operator is building **Jacquard v2 ("caramel")**: an AI coding pipeline for **hard-domain software** — clinical scoring, signal processing, financial regulation, scientific computing — domains the model "only half-knows," where a confidently-wrong threshold, equation variant, or constraint produces code that **compiles, passes shallow tests, and is silently incorrect** (caramel.md §1). The single mechanism behind everything is a **knowledge layer of atomic, verified domain claims that acts as a context compiler**: at the moment any slice of code is generated, the coder receives **exactly the verified claims that slice depends on** — "not an 80-page research dump, not a prompt-based read-list it might ignore" — and must either **cite a claim or surface a visible assumption**, so confabulation becomes "structurally detectable instead of buried" (caramel.md §1–§2). The shape the operator pictures is concrete and deliberately lightweight: **plain markdown files with thin typed YAML frontmatter**, one atomic claim per file; routing is a **dependency-closure set operation over frontmatter**, not a database; gates are **mechanical** (a validator passed, not a prompt said so); and the whole thing runs as **reusable, independently-invocable stages** (research, spec, design, slice, execute, review) that compose into a cold-build mode and a warm-loop mode (caramel.md §2, §4, §5). Everything heavier — graph engine, propagation-rule engine, LLM judges, audit, the comprehension interface — is **explicitly contingent**, parked in an Appendix and built only when the core "earns it" (caramel.md "How to read this doc", Appendix). The differentiator is narrow and the operator states it plainly: research output that is **mechanically routable and citable at code-generation time** — "that, and nothing heavier, is the invention" (caramel.md §2).

---

## 2. What they want, and why (the goal behind the goal)

**Stated goal:** "Agents that build hard domain software without hallucinating the domain — every slice generated against exactly the verified knowledge it needs" (caramel.md one-line pitch, §1).

The deeper outcome the operator is really after has three layers, in priority order:

1. **Catch the silent residual.** The real enemy is not code that fails loudly — it is code that runs, converges, and is *wrong*: "a 3× CFL error, a 10× clinical volume" (CLAUDE.md, constitution §value pillars). The operator's "why" is that base models in 2026 are now *good enough to be dangerous* — strong on the bulk, silently wrong on the residual ~40% that only domain expertise catches (this framing is sharpened in the constitution's "two value pillars" and CLAUDE.md, evolving the blueprint's original "LLMs fail hard-domain code"). The payoff must land **at build time** — every feature must make the next slice of code "more correct, or cheaper for a human to verify, *at build time*"; ship-time payoffs (audit, provenance, traceability) are **byproduct exhaust** (caramel.md §1 design test, constitution non-negotiable #5).

2. **Cost-democratization** (added at the Stage-01 close and the Opus-4.8 critic gate; constitution §value pillars, non-negotiable #8, revision history 2026-06-13). The operator wants the knowledge layer to let a **cheaper/smaller model reach frontier-grade domain correctness**, so correctness is "not gated behind frontier-API spend" (most users are on ~$25/mo subscriptions). This is what makes the thesis *durable as base models improve*: caramel "does not bet against scaling, it bets that affordable access to frontier-grade *domain correctness* lags raw frontier capability." Concretely the operator now wants caramel **free and open-source, BYOK, with a v1 local-model (Ollama/llama.cpp) path** so a user with a capable machine "pays literally nothing for inference" (constitution non-negotiable #8). _This is a material evolution of the blueprint, which had no free/local/cost pillar; the operator's intent has widened from "correctness for hard-domain teams" to "correctness democratized to every user."_

3. **Own the seam no one else owns.** Every surveyed pipeline leader (Superpowers, GSD, Spec Kit, OpenSpec, BMAD) "treat the knowledge their agents build *from* as out of scope"; none can answer "is the domain claim this code rests on true, contested, or invented?" — and "that unanswered question is Jacquard's seam" (landscape-report.md §Synthesis). The operator wants to **adopt their solved problems wholesale** (state-in-files, mechanical gates, skills-as-delivery) and **spend all original effort on the one layer none of them have**. The strategic "why": this is the only **defensible surface** — Superpowers "could add a research skill in a weekend; what it cannot cheaply retrofit is the findings ontology, the routing closure, and the comprehension interface" (landscape-report.md §Superpowers).

**The goal behind all three:** the operator is not trying to win on orchestration ergonomics (explicit non-goal: "Superpowers/GSD/Spec Kit won that"); they are trying to make **domain correctness a structural, checkable property of agent-generated code** — and to prove it pays empirically before believing it (caramel.md §6, §13).

---

## 3. The operator's problem model (how they carve the problem)

The operator's mental model of the problem is **not** "LLMs are bad at coding." It is a precise epistemic carve:

- **The unit of failure is a domain claim, not a line of code.** Wrong threshold, wrong equation variant, wrong constraint (caramel.md §1). The problem lives at the **claim** level, which is why the **atom of the solution is the claim** (one atomic claim per file). Atomicity is load-bearing in the operator's model: "atomicity is what makes routing a mechanical set operation instead of a judgment call, and what makes the knowledge searchable enough for the interface's localization to work" (caramel.md §2).

- **The failure is *silent* — invisible without domain expertise.** Code compiles, passes shallow/generic tests, converges. The operator's whole design exists to make confabulation **structurally detectable** at the moment of generation rather than discoverable later (caramel.md §1).

- **The leverage point is the generation context.** The operator believes the decisive intervention is *what claims reach the coder at the instant a slice is generated*. A prose dump is too big (gets skipped/ignored); a prompt read-list is unreliable (might be ignored). The cure is a **compiler that delivers exactly the dependency-closure of verified claims for that slice, and forces cite-or-flag** (caramel.md §1–§2). This is why the operator names it a "context compiler," not a knowledge base or a RAG system.

- **Two distinct activities, two modes.** Most real work is *not* greenfield: it is **change against an existing project** (Mode B warm loop), with cold build (Mode A) reserved for "the impressive demo and the regulated-greenfield case" (caramel.md §4). The operator's model treats **stage reusability as the enabling primitive** — Mode B is just "invoke the closure of affected stages" rather than "all in order." Reusability is not a nicety; it is what makes the everyday product exist at all.

- **Knowledge quality is a separate, equally-hard problem.** The operator does not assume good claims appear for free. The research engine has a **nine-point excellence bar** distilled from Perplexity Deep Research and FutureHouse/PaperQA2 (caramel.md §3). "The knowledge layer is only as good as what fills it."

- **Belief must be earned by measurement.** The operator explicitly refuses to assume the thesis. The **3-arm ablation** (vanilla / prose-dump / atomic-findings) is the gate: if atomic findings (c) don't beat prose (b), "atomic findings don't earn their distillation tax — drop the knowledge layer and ship structured research documents instead" (caramel.md §6). _Note the evolution: the blueprint made this a hard pre-build gate; intake demoted it to a deferred benchmark; the Opus-4.8 critic gate then **reinstated** it as a cheap, SciCode-native, pre-Phase-1 step (constitution non-negotiable #6, revision 2026-06-13). The operator's underlying conviction — "correctness is measured, not assumed" — survived all three moves; only the cost/placement of the test changed._

**The taxonomy the operator carves the solution by — provenance `kind`:** `evidence` (sourced, with locators) · `synthesis` (derived from other findings, genealogy recorded) · `decision` (human gate choice) · `assumption` (no evidence yet, flagged) · `convention` (engineering judgment, no domain claim) (caramel.md §2, FINDINGS-SPEC.md). This five-way split is the operator's core epistemic structure: it is what "lets emergent insight be *captured* (as synthesis with parents) rather than excluded or faked as a citation," and what makes `assumption` a first-class, visible object instead of a silent guess.

---

## 4. What the operator believes the solution *is* (the shape they picture)

Concretely, the operator pictures:

- **The ontology as the single most important artifact** (caramel.md §2 header). Plain markdown + thin typed frontmatter; **frontmatter is the contract, the body is the human-readable report, structure is emergent from files**, not a database stood up. **Hard caps to prevent the "ontology rabbit hole": 6 node types, 6 edge types, 5 provenance kinds, versioned, no OWL/RDF/SHACL** (caramel.md §2, FINDINGS-SPEC.md). FINDINGS-SPEC v0.1 is "the contract between markdown and the knowledge graph" — "get this right and the graph, context routing, UI, and audit all work; get it wrong and none of them do" (FINDINGS-SPEC.md).

- **Routing as dependency-closure over frontmatter** — "~tens of lines, not a maintained graph layer" (caramel.md Appendix A). **No graph DB, no vector DB, no server in the core** (caramel.md §13). The operator is emphatic this is *enough* for Phases 0–3.

- **The thin CLI: `state`, `gate`, `route`** as the Phase-1 deliverable (caramel.md §10), delivered in **Python — a testable library core + a thin CLI wrapper** (intake Q6=D; constitution tech-stack lock).

- **Mechanical gates + cite-or-flag** as the correctness enforcement: a stage advances only on a passed validator; the coder cites a verified finding or mints a visible assumption; **"nothing builds on a `disputed` claim"** (caramel.md §2, §5; constitution non-negotiables #2, #3).

- **A comprehension-first interface as the "gate-quality multiplier"** — but **build-contingent on Part I proving out** (caramel.md Part II header). The operator's reasoning: the correctness model rests on human gates, and "gates silently fail when the human can't comprehend fast enough and rubber-stamps." Governing rule: **UI writes to knowledge and decisions, never to code** (caramel.md §7). The picture includes local-neighborhood renders (never a "global hairball"), an "ask" affordance per node (read-only Q&A on that node's dependency closure), an async five-minute decision queue, and "build-from-the-couch" phone/desktop steering (caramel.md §7–§8). The operator flags **localization quality** (mapping a vague complaint to the right node neighborhood) as the **keystone risk** with its own mini-eval (caramel.md §8).

- **A disciplined deferral structure.** Everything heavy is in an Appendix, **off by default, tagged with the evidence that unlocks it**: the graph engine (adopt Graphify, never rebuild) (A); Level-2 propagation + Level-3 LLM judges (B); full impact-triage classifier — "the highest-risk component," must "bias every uncertain call to escalate to human" (C); knowledge-state pinning/audit (D); "knowledge as source, code as projection" (E); ecosystem/community knowledge (F). "Nothing in the Appendix is built until the core earns it" (caramel.md Appendix).

- **Composition outward, not competition.** The knowledge layer and research stage must **work standalone as skills inside Superpowers / Spec Kit / vanilla Claude Code** (caramel.md §5, constitution integration context). Build-vs-integrate has been resolved in the operator's favor toward **delegation**: self-host PaperQA2 (Apache-2.0) for research caps 1–4, delegate life-sci discovery to FutureHouse (opt-in, BYOK), borrow nanopub/Kosmos/GROUNDING.md *designs*, and **build only** the verified-knowledge layer + per-slice routing + cite-or-flag gate (domain.md §7 Implication 14 — informed context; consistent with the operator's "adopt their solved problems wholesale" instinct).

**The examples/specifics the operator anchored on** (and how central each is to their mental model):

| Anchor | Where | Centrality |
|---|---|---|
| 3× CFL error, 10× clinical volume, tobramycin V2 149 L | CLAUDE.md, constitution; PKGPT/Judge-Agent in research | **Central** — these are the operator's *definition* of the enemy (the silent residual). The whole pitch is "catch this." |
| "80-page research dump" vs "prompt read-list it might ignore" vs "exactly the verified claims" | caramel.md §1 | **Central** — the contrast that defines what a "context compiler" *is* and isn't. |
| One atomic claim per file; 6/6/5 caps | caramel.md §2, FINDINGS-SPEC | **Central** — the atom *is* the design; the caps are a stated guard against the failure this stage exists to prevent. |
| The five `kind`s (evidence/synthesis/decision/assumption/convention) | caramel.md §2 | **Central** — the operator's epistemic taxonomy; `assumption` and `synthesis` as first-class are load-bearing. |
| The 3-arm ablation (a/b/c), "if (c) ≤ (b), drop the knowledge layer" | caramel.md §6 | **Central but its *form* moved** — gate → deferred → cheap SciCode-native gate. The *conviction* is load-bearing; the *mechanics* are incidental/contested. |
| Mode B warm loop (complaint-driven + ingest-driven) | caramel.md §4 | **Central** — "the everyday product"; the reason stages must be reusable. |
| Nine-point research excellence bar (PaperQA2 / Perplexity) | caramel.md §3 | **Load-bearing for knowledge quality**, but caps 1–4 are Phase-1, 5–9 deferred (intake Q9=B, provisional). |
| Comprehension interface, "build-from-the-couch," tri-pane neighborhood view | caramel.md §7–§8 | **Aspirational / build-contingent** — explicitly the *product vision*, gated behind Part I. Central to the *dream*, peripheral to the *core build*. |
| SciCode 2D-Ising/Metropolis (kT/J ≈ 2.269) as benchmark domain | intake Q2, constitution #6, domain.md | **Central to the measurement**, recently locked; cost-makes-it-possible (SciCode supplies arms a/b free). |
| Free / OSS / BYOK / Ollama-in-v1 | constitution #8, CLAUDE.md (post-blueprint) | **Now central** — a value pillar; *not present in the original blueprint*. |
| Superpowers/GSD/OpenSpec/Spec Kit as ecosystems to compose with, not rivals | landscape-report.md, caramel.md §5 | **Central to positioning**; the seam argument is the operator's strategic spine. |

---

## 5. Open aspects (where the operator was unsure or left things implicit)

- **The exact form and placement of the correctness experiment** has visibly oscillated (hard gate → deferred benchmark → cheap pre-Phase-1 SciCode-native step). The operator's conviction is stable; the *mechanics* (when, how cheap, hand-authored vs machine-distilled arm (c)) are the unsettled part (caramel.md §6, intake Q1/Q2/Q4 meta-decision, constitution #6 revision).
- **In-phase checkpoint design is explicitly deferred** — "exactly which phases get in-phase checkpoints, and how they're declared and surfaced, is deferred — it needs its own design pass" — yet "declared interaction" is a non-negotiable (caramel.md §4; intake brief conflict #4). Intake Q8=D (hardcoded pre/post per stage, revisit in Phase 2) is a provisional minimum.
- **FINDINGS-SPEC's status as build-tool-contract vs product-contract** — the operator chose "single schema, namespaced" (intake Q5=C) with a fallback to forking later. Left deliberately reversible.
- **Whether Level-2 propagation rules and Level-3 LLM judges are Phase-1 core or deferred** — FINDINGS-SPEC documents them prescriptively; caramel.md Appendix B defers them (intake brief conflicts #2, #3). The operator's resolution leans deferred, but the *schema* that accepts draft `contradicts` edges is Phase-1 (domain.md Implication 9 — informed).
- **Research engine scope for Phase 1** (caps 1–4 vs more) marked **provisional — "might change"** pending Stage-01's deep-research findings (intake Q9, Q3 standing directive).
- **Mode B localization mechanism** — chosen as "LLM-driven localization, correction-rate is the metric" (intake Q7=D) but acknowledged as a keystone risk evaluated only manually for now.
- **Whether the comprehension interface is part of the thing being proven or a later bet** — the operator treats it as load-bearing for gate quality yet entirely build-contingent on Part I (caramel.md Part II header). This tension (is the interface core to the value, or downstream of it?) is left unresolved.

---

## Operator's core assumptions (the adjudicator keys on these)

The full list, each marked `[stated]` / `[inferred]` and **load-bearing** vs **incidental**, for the adjudicator to test against Agent B's research-derived concept:

- **A1 — `[stated]`, load-bearing — Atomic distillation beats prose in context.** The operator assumes that distilling research into **atomic, cited, typed claims** delivered as exact per-slice dependency-closure produces **more correct code** than the same research delivered as a prose dump or a read-list — enough to "earn its distillation tax." This is the entire thesis; the 3-arm ablation exists *because* the operator treats it as a claim to be proven, not a given (caramel.md §1, §6). **Unstated premise beneath it:** that a coding agent reliably *uses* claims it is handed and *honors* the cite-or-flag contract rather than gaming it.

- **A2 — `[stated]`, load-bearing — Markdown + frontmatter + dependency-closure is sufficient; no graph/vector DB is needed for the core.** The operator assumes routing as a set operation over YAML frontmatter ("~tens of lines") covers Phases 0–3, and that the 6/6/5 hard caps are *enough* expressivity while *preventing* the ontology rabbit hole (caramel.md §2, §13, Appendix A). **Unstated premise:** that hand-authored / machine-distilled atomicity stays clean enough that closure-over-frontmatter does not silently route the wrong claim set.

- **A3 — `[stated]`, load-bearing — The silent residual is the real, frequent, high-value enemy — and *semantic* grounding (right threshold/variant/constraint) is the right lever for it.** The operator assumes hard-domain silent failure is common enough and costly enough to justify the whole apparatus, and that *knowledge-side* grounding (not numerical validation) is what addresses it (caramel.md §1, constitution value pillar #1). _Research flags a live challenge here (Judge-Agent achieves 42%→1.5% via automated numerical validation, not curation) — exactly the kind of divergence the adjudicator must surface; the operator's framing is "complementary to, not replacement for" numerical validation._

- **A4 — `[stated]` (post-blueprint), load-bearing — Cost-democratization: a cheaper/smaller model + the knowledge layer can reach frontier-grade domain correctness.** The operator assumes the knowledge layer's value is *durable as base models improve* because affordable access to domain correctness lags raw capability — and that this is deliverable **free, BYOK, with a v1 local-Ollama path** (constitution #8, value pillar #2). This is the newest and least-tested belief; it did not exist in the blueprint.

- **A5 — `[stated]`, load-bearing — Stage reusability is achievable and is what makes the warm loop (the everyday product) exist.** The operator assumes stages can be built as clean-I/O reusable skills such that Mode B = "closure of affected stages" with no refactor — and that machine-readable per-stage manifests make this an auditable claim (caramel.md §4, intake Q10=B). **Unstated premise:** that **localization** (vague complaint → right node neighborhood) is reliable enough for Mode B to be trustworthy — the operator's own named keystone risk.

- **A6 — `[stated]`, load-bearing — The moat is the *integration* of the six mechanisms, and it is defensible because competitors can't cheaply retrofit it.** The operator assumes that bundling atomic+verified+status-lifecycled claims, locator/excerpt-hash faithfulness, per-slice closure routing, and a cite-or-flag gate is something no surveyed competitor has, and that adopting-their-solved-problems-while-composing-outward is the winning strategy (landscape-report.md, caramel.md §5, §13). _Research confirms individual mechanisms now have 2026 prior art (GROUNDING.md, nanopubs, Kosmos); the bundle-for-per-slice-build-time-grounding is the surviving novelty — an adjudication point on phrasing._

- **A7 — `[inferred]`, incidental-to-core but real — A single domain-expert operator can author/curate findings (and run the benchmark) at sufficient quality to be a fair test.** The intake assumes single-operator authorship against a FINDINGS-SPEC rubric is a fair proxy for what the eventual engine produces (intake Q4=C). Incidental to whether the *thesis* is true, but load-bearing for whether the *experiment* is interpretable.

**The three sharpest, in one breath:** (1) *atomic-distilled claims in exact per-slice context make code measurably more correct than prose* — the thesis the ablation exists to test; (2) *plain markdown + frontmatter + dependency-closure, with 6/6/5 caps, is sufficient — no database, no heavier ontology, and atomicity stays clean enough to route correctly*; (3) *the knowledge layer's value is durable and democratizing — a cheaper/local model plus verified claims reaches frontier-grade domain correctness, deliverable free and BYOK* (the newest, least-proven belief).
