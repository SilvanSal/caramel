---
agent: concept-from-research
stage: "03"
date: 2026-06-13
sealed: true
sources-read:
  - specs/research/domain.md (§2–§7)
  - input/research-findings/CONCEPTS.md
  - input/research-findings/INDEX.md
  - input/research-findings/RF-2026-06-12-001 through RF-2026-06-12-015
  - specs/constitution.md (non-negotiables + integration context + non-goals only)
denied-reads: [specs/intake-brief.md, specs/intake-qa.md, input/caramel.md, input/FINDINGS-SPEC.md, input/landscape-report.md]
provenance-weighting: domain-intrinsic findings + CONCEPTS.md convergence primary; user-example-specific findings (RF-005, RF-007) down-weighted
---

# Concept from Research (Agent B)

_Stage 03 — Conception. Research-lens derivation. Never reads operator framing._

---

## 1. The Problem's Real Structure (First Principles)

### The axis the sources actually describe

The research does not fundamentally describe a "hard domain" problem in the sense of a category of software domains. It describes a **epistemic gap problem with a specific failure mode**: LLM code generation systems operate with confidently incomplete domain knowledge, and the failure that results is *invisible* — it compiles, runs, and passes generic tests.

The axis is not "scientific domains vs CRUD" (that is a symptom of where the gap bites hardest). The axis is:

**The gap between a model's generative confidence and its actual epistemic state about a specific domain claim.**

Three convergent bodies of evidence establish this structure independently:

1. **SciCode (Tian et al., NeurIPS 2024; RF-003):** On scientific coding problems, providing explicit scientist-authored domain background roughly triples model success rate (4.6% → 12.3% in 2024; ~58% SOTA in 2026). The paper's conclusion is direct: "knowledge deficits, not coding ability, drive failures." The background that works is *specific* — particular constants, equation variants, algorithmic regime constraints. Vague domain context lifts less.

2. **Judge-Agent study (Yang, arXiv:2603.25780; RF-012):** 42% of LLM-generated scientific simulation code is silently wrong across 12 domains. Code "compiles, runs, and appears to converge while producing fundamentally incorrect results." The prototypical example — a CFL violation producing a 3x error in stress predictions — is invisible to compilation/execution tests and to the model generating the code. This is not a scientific-domain-specific phenomenon; it is a failure mode of *any domain where the model has a confident-but-wrong belief about a constraint*.

3. **PKGPT (2026, Pharmaceutics 18:501; RF-006):** Tobramycin peripheral volume V2 = 149 L (expert: ~13 L) — 11x wrong. Code ran, converged, produced an OFV. Wrong because the model's implicit knowledge of pharmacokinetic plausibility was absent, and nothing in the generation process required it to be present.

The **real taxonomy** the sources imply is not "domain categories" but **knowledge claim complexity classes**:

- **Class A — Structural knowledge:** How to call an API, which function signature is correct, language idioms. Standard RAG and code completion work here. DomAgent (RF-005, domain.md §4.5) covers this tier.
- **Class B — Domain-semantic knowledge:** What the claim behind the code should be — the equation variant, the physiological bound, the numerical regime, the constant. This is where LLMs fail silently. SciCode's failures are almost entirely Class B. PKGPT's failure is Class B (physiological distribution knowledge).
- **Class C — Contested or uncertain claims:** Where the literature genuinely disagrees, or where expert consensus is absent. The model produces confident code from a contested premise without surfacing the contestation.

**What a correct solution must address:** Class B and Class C failures are not catchable by compilation tests, generic test suites, or general-purpose RAG. They require (a) a prior determination of what the claim *should be*, grounded in the literature, with a locator and faithfulness check, and (b) a mechanism that makes the gap between the claim and the code visible at code-generation time.

This is the structural discovery the sources imply: the problem is not about domains per se, but about **the epistemic traceability gap between a knowledge claim and the code that implements it**.

---

## 2. Best Concept / Strategy the Literature Supports

### The concept: a claim-grounded context compiler with per-slice routing

From first principles, the literature supports a strategy with four mandatory components in a specific dependency order:

**Component 1: Grounded, atomic, status-lifecycled claims** (not documents, not summaries)

The SOTA in scientific knowledge management has converged — independently and from different directions — on per-claim traceability with two-kind provenance:

- **Kosmos (arXiv:2511.02824; RF-008):** The shared world model stores *report statements*, each linked to either a literature source or a specific Jupyter notebook. Interpretation-tier statements reach only 57.9% accuracy (vs 85.5% for data-derived statements), validating that synthesis claims are less reliable and must carry lower confidence.
- **Nanopublications + 2025 knowledge-provenance extension (RF-010):** The 20-year established atom for "one verified claim + its provenance + its contradictions" is the nanopublication (assertion + provenance + publicationInfo + 2025: knowledge-provenance for supporting AND conflicting sources). This is prior art for the `contradicts` edge structure.
- **PaperQA2 RCS (RF-001):** Accuracy is determined by whether a passage was LLM-evaluated for relevance and faithfulness before being accepted as claim support — not by embedding similarity alone. At retrieval depth 20, high recall is achieved regardless of embedding model, *because* the RCS step is doing the real filtering.

The axis the sources imply: **claims must be assembled from evidence first, with LLM-evaluated passage relevance and passage hashing, before generation is constrained by them.** This is not a post-hoc validation approach; it is a pre-generation grounding approach.

**Component 2: Calibrated abstention as a first-class output**

PaperQA2's abstention rate (21.9% on LitQA2; RF-004) is a design decision that achieves 85.2% precision precisely by refusing to produce an answer when evidence is insufficient. HALT-RAG (corroborating, RF-004) shows abstention improves QA precision from 0.984 to 0.998.

The structural implication: a knowledge layer that always produces a confident answer is less useful, and more dangerous, than one that surfaces "I don't have evidence for this" as a first-class finding type. The failure mode it prevents is the exact failure mode of silent domain hallucination: the model filling an epistemic gap with a confident but wrong claim.

**Component 3: Per-slice routing of exactly the relevant claims**

SciCode's error-accumulation pattern (26% subproblem accuracy → 4.6% main problem accuracy, a 5.7x gap; RF-003) establishes that correctness in multi-step code generation is multiplicative. A wrong claim in an early slice propagates. This means "give the model all the relevant domain knowledge at session start" is not the right strategy — the dependency must be per-slice.

DomAgent (domain.md §4.5; RF-005) confirms that KG-structured domain knowledge improves domain code generation over whole-dump RAG (+7.6pp on DS-1000), even when the KG is code-structural rather than domain-epistemic. Per-stage repository grounding (Spec Kit Agents; RF-009) shows +0.15/5 quality improvement per stage from targeted context over whole-repo dump.

Long-context evaluations (RF-013 disconfirming source) partially challenge this: with ~1M-token windows and context-aware compression maintaining 91% of critical information at 68% smaller context, "you must route, can't dump" is weaker than in 2024. However, the evidence is that routing is required for *quality at the margin* — it is the correct approach for load-bearing domain claims even if not strictly necessary for feasibility.

**Component 4: A mechanical cite-or-flag gate at code-generation time**

GROUNDING.md (arXiv:2604.21744, 2026; RF-009) demonstrates that a cite-or-flag mechanism for hard-domain code is implementable and effective: the agent refuses to produce non-compliant code while citing the constraint, and the constraint wins any conflict with user intent. This is the closest existing prior art to the cite-or-flag invariant.

The gap in GROUNDING.md: it operates at document scope (one prose doc per field, injected globally), not at per-claim scope. It has no per-passage source locators, no excerpt hashes, no status lifecycle on individual constraints, and no per-slice dependency-closure routing. It is a partial implementation of the mechanism at document granularity.

The structural implication from the comparison: the cite-or-flag gate is necessary but not sufficient. The gate's value depends on what it is gate-enforcing: a globally injected prose document (GROUNDING.md's approach) vs. a per-slice, excerpt-hash-verified, status-lifecycled claim (the approach the full mechanism requires).

**The strategy the sources support:**

> Route exactly the verified, status-lifecycled, excerpt-hash-grounded claims a given code slice depends on to the coder at generation time, and enforce that the coder either cites a claim or surfaces a visible assumption. The research stage that produces these claims must LLM-evaluate passage relevance before accepting any passage as claim support, must produce calibrated abstention (`type: assumption`) when evidence is absent, and must run contradiction detection on every new claim ingest.

This is not a novel strategy by any single mechanism — each component has prior art. The structure the sources imply is that no system currently bundles all four components for per-slice, build-time code grounding (RF-009 six-mechanism matrix). The moat is integration, not invention.

---

## 3. Core Assumptions a Correct Solution Must Make

These are what the sources say a correct solution *must assume or account for*, not what a newcomer typically assumes.

**Assumption R1: The failure mechanism is epistemic, not syntactic.**

A correct solution must assume the problem is in the *claim behind the code*, not in the code structure, API usage, or algorithmic patterns. DomAgent (domain.md §4.5) explicitly demonstrates this gap: its KG is code-structural (packages/functions/parameters), and it improves code generation — but it cannot prevent physiological implausibility like V2=149 L, because that failure lives in the epistemic layer (wrong physical constant), not the structural layer (wrong function call). A solution that only routes code-structural knowledge is insufficient for Class B failures.

**Assumption R2: Verification must precede generation; post-hoc citation is vacuous.**

PaperQA2's design (RF-001, Implication 4 in domain.md §7) makes this concrete: the system cannot add citations post-hoc to a pre-generated answer. The `supported_by` entry must be written from a passage that was read and LLM-evaluated *before* the claim was written, not looked up after. This is a process constraint, not a schema constraint. A solution that allows post-hoc `supported_by` linking gives the appearance of grounding without the substance.

**Assumption R3: Contradictions are endemic, not exceptional.**

ContraCrow finds 2.34 contradictions per paper in random biology papers, with 70% expert validation (RF-002; domain.md §4.1). The 2025 nanopublication knowledge-provenance extension (RF-010) exists precisely because multi-source assertions with supporting AND conflicting evidence are common enough to require a formal schema. A solution that treats contradiction as an edge case — or that produces a single confident claim when evidence is contested — will systematically over-certify claims.

**Assumption R4: Automated numerical validation and semantic grounding are complementary, not substitutes.**

The Judge-Agent study (RF-012, RF-013) achieves 42%→1.5% silent-failure reduction with *automated classical validation* (well-posedness, convergence, error certification), not with a curated knowledge layer. This is the strongest disconfirming evidence for any claim that knowledge curation alone solves the problem. The sources imply the correct framing: numerical/convergence-style validation catches structural/regime violations (CFL errors); semantic grounding catches wrong-threshold/wrong-variant/wrong-constant failures where there is *no convergence signal to check* (PKGPT's V2=149 L passed convergence — it is uncatchable by numerical validation alone). A correct solution must position itself as complementary to numerical validation, not as a replacement.

**Assumption R5: The knowledge atom must be at claim granularity, not document granularity.**

GROUNDING.md (RF-009) demonstrates that document-scoped grounding with cite-or-flag already works for hard-domain code. The gap is that it cannot route *which* claims a specific code slice needs — it injects a whole field document globally. The sources imply that per-slice routing of the *minimum sufficient set* of relevant claims is the correct approach, because error accumulation in multi-step code is multiplicative (RF-003) and because lost-in-the-middle effects reduce effective context quality (RF-013). Claim-granularity is required for routing to be meaningful.

**Assumption R6: "The literature doesn't say" is a valid and important output.**

PaperQA2's 21.9% abstention rate achieves 85.2% precision precisely because it refuses to produce a claim when evidence is absent (RF-004). The inverse — always producing a confident claim — is the mechanism of silent hallucination. A correct solution must make explicit assumption recording (with `assumption_risk`) a first-class workflow, not a failure mode.

---

## 4. Where the Literature Disagrees

### Contested concept 1: Whether knowledge curation is necessary at 2026 frontier model capability

**The bet:** The knowledge layer is the lever for hard-domain correctness.

**The challenge (RF-013 — strongest disconfirming):** The Judge-Agent study achieves 42%→1.5% silent-failure reduction with automated classical validation alone, with no curated knowledge layer. If cheap post-hoc validation captures most of the value, build-time knowledge curation is harder to justify.

**The resolution the sources imply:** The two approaches address *different failure classes*. Numerical validation catches well-posedness and convergence violations (CFL errors). It does not catch wrong-threshold/wrong-variant failures where the code converges on the wrong answer without any convergence signal (PKGPT tobramycin V2=149 L passed convergence). The sources do not resolve whether these two classes have equal frequency or which matters more for the target use case. This is genuinely open and must be empirically settled by the 3-arm ablation (RF-011, RF-013).

**Strength of evidence:** The challenge is strong (42%→1.5% is a well-documented result across 12 domains and 134 cases). The rebuttal is logical but unquantified at 2026 capability. Neither side has the stronger evidence for the specific failure class that semantic grounding targets.

### Contested concept 2: Whether atomic findings (c) outperform a structured prose dump (b)

**The bet:** Per-claim atomicity, status lifecycle, and excerpt hashes produce measurably better code correctness than providing a researcher-authored prose research summary.

**The challenge (RF-013):** SciCode's "scientist-written background" (the closest analog to a prose research dump, arm (b)) is *already structured* and *already triples model success rate* (4.6%→12.3% in 2024). Nothing in the current literature shows that per-claim atomicity, routing, and hashing add measurable value over well-structured prose. The SciCode authors even warn the background "may over-specify" and could constrain models inappropriately.

**Strength of evidence:** Both sides have 2024 data. The 2026 with-vs-without background delta is unpublished and may have diminished as base models improved to ~58%. The atomic-over-prose hypothesis is **genuinely unproven** and is the whole point of the Phase-0 ablation.

### Contested concept 3: Whether per-slice routing is required or merely optimal

**The bet:** Per-slice dependency-closure routing is structurally required, not just best practice.

**The challenge (RF-013):** With ~1M-token context windows and context-aware compression maintaining 91% of critical information at 68% of context, "you must route, can't dump" is weaker than in 2024. The argument for routing is quality-at-the-margin, not feasibility.

**Strength of evidence:** Lost-in-the-middle effects (11/13 LLMs below 50% baseline by 32K tokens; RF-013) still support routing over naive dump. But the feasibility argument is eroded. The claim must be "routing improves quality" (corroborated) rather than "routing is the only workable approach" (not supported at 2026 context lengths).

### Contested concept 4: The magnitude of the knowledge-layer lift on 2026 frontier models

**The bet:** Providing verified domain claims significantly improves frontier model output on hard-domain code.

**The challenge (RF-011):** The 2024 result (+167% from background) may not hold at the 2026 ~58% base capability. The 2026 with-vs-without delta is unpublished. The lift may be smaller on problems where the base model is now competent.

**Strength of evidence:** The 2026 delta is simply unknown. It is equally plausible that the lift is concentrated in the ~40% residual (the silently wrong cases), where it matters most. This cannot be resolved without measurement.

---

## 5. What the Research Cannot Determine

These are genuinely open questions that require the operator or empirical measurement to resolve.

**Open R1: Whether atomic-over-prose produces a measurable correctness delta at 2026 capability**

The literature establishes that domain knowledge helps (SciCode) and that atomic claim structures are the SOTA for knowledge persistence (Kosmos, nanopublications). But no published study directly compares per-claim atomic findings with excerpt hashes and status lifecycle against a well-structured prose research summary at 2026 model capability. This is the core Phase-0 empirical question. The research cannot answer it.

**Open R2: The magnitude of the semantic grounding contribution relative to numerical validation**

The Judge-Agent study (RF-012) establishes that automated numerical validation is highly effective (42%→1.5%). The research establishes conceptually that the two address different failure classes. But the *frequency* of Class B semantic failures (wrong-threshold, wrong-variant, wrong-constant) relative to Class C numerical failures (CFL, convergence errors) in the target use cases is not quantified in the literature. The answer depends heavily on which domains caramel targets.

**Open R3: The right RCS depth given the cost/quality tradeoff at project scale**

PaperQA2 uses depth 20-30 for academic QA at $4.48±$1.02 per WikiCrow article. The cost-quality curve for a bounded per-project research stage (not academic QA) running on Claude API pricing is not published. The optimal depth for caramel's specific use case (fewer questions, higher stakes per claim, bounded corpus) requires empirical measurement.

**Open R4: Whether the `contradicts` edge approach scales to contested knowledge domains**

ContraCrow achieves 88% precision but only 60.4% agreement with human experts (vs. human-human 75.5%; RF-002). For domains where scientific consensus is actively contested — e.g. emerging regulatory interpretations, cutting-edge computational methods — the contradiction detection mechanism may over-flag or under-flag. The boundary conditions for useful contradiction detection are not established in the literature.

**Open R5: The appropriate granularity boundary for "domain-critical" code units**

The constitution mandates function/module granularity (non-goal: "no line-level provenance"). The research literature does not provide guidance on where domain-criticality begins within a code unit. This requires domain-expert judgment about which sub-operations within a function carry domain knowledge risks vs. which are purely structural.

---

## The Structure the Research Implies

Three bullets — the sharpest statement of the axis and core assumptions a correct solution must honour:

- **The problem is an epistemic traceability gap, not a domain-category problem.** LLM-generated code fails silently on Class B failures (wrong claim, not wrong syntax) because nothing in the generation process requires the model's epistemic state about a domain claim to be grounded before the claim is implemented. The solution is to make that grounding a structural pre-condition of code generation, not a post-hoc check. (Supported by: SciCode RF-003, PKGPT RF-006, Judge-Agent RF-012, PaperQA2 design RF-001.)

- **Verification must be claim-first and passage-hash-grounded, with calibrated abstention as a first-class output.** The research-to-code chain requires: (1) passages evaluated for relevance and faithfulness by an LLM *before* claims are written (RCS pattern, RF-001); (2) explicit `type: assumption` when evidence is absent (PaperQA2 abstention rate, RF-004); (3) contradiction edges on every new ingest (ContraCrow 2.34/paper, RF-002); and (4) lighter-than-RDF serialization that nonetheless preserves nanopublication-style separation of assertion/provenance/identity/contested-ness (RF-010). Any of these missing degrades the faithfulness of the knowledge layer.

- **The moat is the per-slice integration, not any single mechanism, and its value is genuinely unproven at 2026 capability.** No existing system bundles atomic+verified+locator-hashed+status-lifecycled claims with per-slice dependency-closure routing and a mechanical cite-or-flag gate (RF-009 six-mechanism matrix). However: cite-or-flag now has 2026 prior art (GROUNDING.md), atomic-claim provenance has 20-year prior art (nanopublications), and the assertion that atomic findings (c) outperform structured prose (b) on 2026 frontier models is empirically untested (RF-013). A correct solution must treat its own value hypothesis as an empirical question — not an axiom — and measure it before building the full system.
