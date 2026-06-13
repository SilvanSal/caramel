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
---

# Concept-from-Research (Agent B) — Stage 03 Conception

_Sealed research-lens concept for the `knowledge-core` feature. Derived only from `specs/research/domain.md`, the research-findings corpus (`input/research-findings/**`), and the constitution's hard constraints. The operator's framing (`intake-brief`, `intake-qa`, raw `input/**`, Agent A) was not read — by design._

_Provenance discipline applied: findings tagged `user-example-specific` (RF-005, RF-007 per `INDEX.md`) are down-weighted to "instance, find the axis behind it." Everything else in the corpus is `domain-intrinsic` and weighted as structural signal — including RF-009 (the moat restatement), which `INDEX.md` explicitly flags as literature-grounded, not operator-leaked._

---

## 1. The problem's real structure (first principles)

### 1.1 The axis the sources converge on

Strip the four example regulations, the specific drugs, the specific benchmark — and ask what the literature is *actually* about. The convergent axis across every independent source is:

> **Frontier code models are now competent enough to be dangerous in hard domains: they emit code that compiles, runs, and converges, while being semantically wrong on the domain — and that wrongness is invisible to every test that does not encode domain ground truth.**

This is not "LLMs fail at hard code." It is a **silent-residual** structure, and it is quantified, multi-source, multi-domain:

- **Judge-Agent (RF-012, domain-intrinsic):** 42% of LLM scientific-simulation code is silently wrong across **12 domains / 134 cases** — "compile, run, and appear to converge while producing fundamentally incorrect results." The CFL-violation example (stress wrong by 3×, sim converges) is the prototype.
- **SciCode (RF-003 + RF-011, domain-intrinsic):** the 2024 "4.6%" is a labelled historical baseline; 2026 SOTA is ~58%. The *thesis re-baselined to the residual*: ~40% of hard-domain outputs are silently wrong even at frontier capability.
- **PKGPT (RF-006, RF-012):** tobramycin V2 = 149 L passes convergence and produces an OFV; it is clinically meaningless. (The "13.2 L" denominator is UNVERIFIED and the run is non-deterministic — so this is an *instance* of the silent-failure class, not a load-bearing statistic; breadth rests on RF-012's 42%.)

The structural claim (CONCEPTS.md row "Silent correctness failure") is **established and well-corroborated after R2** — no contesting source. This is the bedrock the concept must honor.

### 1.2 The failure has two distinct sub-classes — and they need different mechanisms

The sources force a taxonomy that a newcomer would collapse:

| Sub-class | What is wrong | Detection signal available? | Source |
|---|---|---|---|
| **Numerical / well-posedness** | wrong stability regime, non-convergence, wrong integrator, conservation violated | **Yes** — re-run, check CFL, check convergence, certify error | RF-012 (Judge-Agent: 42%→1.5% by *automated classical validation alone*) |
| **Domain-semantic** | wrong threshold, wrong equation variant, wrong constant, wrong clinical bound | **No intrinsic signal** — the run converges; only knowing the *correct value* catches it (V2=149 L passed convergence) | RF-003, RF-006, RF-013 |

This split is the single most important thing the research implies, and it is **partly disconfirming for any "one knowledge layer fixes everything" framing** (see §4). Automated numerical validation is a *real competing mechanism* for the first sub-class. The structural axis a correct solution must occupy is therefore narrower and sharper: **supply the missing domain-semantic ground truth at the point of generation, where no convergence signal exists to catch the error otherwise.**

### 1.3 The required processing stages the sources imply

Reading the corpus as a pipeline rather than a feature list, three stages are structurally required, in order:

1. **Evidence acquisition under uncertainty** — an *agentic* retrieval loop (not a fixed pipeline), full-text (not abstract-only), with an LLM relevance/faithfulness judge before any passage is accepted as support, and citation-graph traversal as an orthogonal recall channel. (RF-001, domain-intrinsic; CONCEPTS rows 1–3, all `established`.)
2. **Atomic, traceable, lifecycled persistence** — the unit of knowledge is *one verified claim* with separated facets (assertion / provenance / identity / contested-ness), a status lifecycle, and a two-kind origin (source-backed vs computed). This is **20-year-established prior art** (nanopublications), not novel. (RF-008, RF-010, domain-intrinsic.)
3. **Point-of-use grounding** — at code generation, route exactly the claims a unit depends on, and force the coder to either cite a verified claim or mint a visible assumption. (RF-009 matrix; RF-003 Implication 3; constitution NN#2.)

The structure behind all three: **the knowledge moves from the literature into code under continuous faithfulness pressure — every hop (passage→claim, claim→claim, claim→code) is mechanically checkable.** That continuous-checkability property, not any single mechanism, is the axis.

---

## 2. The best concept / strategy the literature supports

### 2.1 Concept statement

> A **context compiler for domain-semantic correctness**: a local, file-based corpus of atomic verified claims, each with separated provenance/identity/contested facets and a status lifecycle, fed into code generation per-unit under a mechanical cite-or-flag gate — positioned as the *semantic-grounding complement* to automated numerical validation, not its replacement.

Every clause is forced by `domain-intrinsic` convergence:

- **"atomic verified claims, separated facets, status lifecycle"** — directly from the established atom in the literature (nanopublications: assertion / provenance / publicationInfo + 2025 knowledge-provenance graph for supporting+conflicting evidence). RF-010. The novelty is *not* the atom.
- **"two-kind origin + lower confidence on interpretation"** — Kosmos's SOTA store: every statement → publication OR notebook; interpretation tier is the least reliable (57.9% vs 85.5% data). RF-008. This justifies a synthesis-confidence cap as *empirical*, not tidy.
- **"insufficient information is a first-class output"** — PaperQA2 abstains on 21.9% and thereby beats human precision (85.2%). RF-004. Mapped: missing evidence → an explicit `assumption` with a risk tag, never a confident fabricated claim. This is the same calibration discipline as cite-or-flag, one stage upstream.
- **"per-unit routing, cite-or-flag gate"** — error accumulation (26% subproblem → 4.6% main, a 5.7× gap, RF-003) means a wrong claim in an early unit cascades; routing must be per-unit, not per-session. The gate makes confabulation *structurally detectable*. RF-009.
- **"semantic complement to numerical validation"** — RF-013/RF-012 honest framing: numerical validation already gets 42%→1.5% on the numerical sub-class with no knowledge layer; the knowledge layer's defensible job is the sub-class numerical validation *cannot* see.

### 2.2 Where the moat actually is (and where it is not)

The literature is unusually explicit here, and it is the place where naive framing is most likely to be wrong. RF-009 (domain-intrinsic, so **not** down-weighted) re-scores six mechanisms across 2026 prior art:

- cite-or-flag for hard-domain code — **exists** (GROUNDING.md, 2026, on mass-spec proteomics — caramel's own beachhead class).
- atomic claim + provenance + contradiction representation — **exists** (nanopublications + 2025 extension).
- per-claim traceability — **exists** (Kosmos).
- per-stage repository grounding — **exists** (Spec Kit Agents).
- versioned shared specs — **exists** (Tessl).

No single mechanism is novel. **The defensible surface is the bundle, applied per-slice at build time:** atomic + verified + status-lifecycled claims, with claim-level locators + excerpt-hash faithfulness checks, routed by per-slice dependency closure, gated by mechanical cite-or-flag at code-generation time. RF-005 (the `user-example-specific` finding) states this too, but I down-weight it and rest the conclusion on RF-009, which reaches the same place from the literature matrix. The convergence of a down-weighted finding and a domain-intrinsic one on the same axis is itself reassuring.

**Strategic consequence the research forces:** the build surface is small. Almost everything is borrow-or-integrate (RF-015): the evidence-acquisition machinery is a self-hostable library (PaperQA2, Apache-2.0); the atom/lifecycle/contradiction designs are borrowed from nanopublications/Kosmos/GROUNDING.md; the numerical-validation arm is *out of scope* (someone else's mechanism). What must be *built* is exactly the integration that is the moat — the verified-knowledge layer + per-slice routing + the cite-or-flag gate — and nothing else. The narrowness is a feature: heavy delegation *sharpens* the moat by leaving only the un-commoditized bundle.

### 2.3 Storage format: markdown-frontmatter is the correct call, and the rejection of RDF is now informed

The atom's canonical serialization in the literature is RDF (nanopublications). The research nonetheless supports markdown-frontmatter, on three grounds (RF-010): (a) findings are local, single-project, dual human+LLM — RDF's global-interop overhead (IRIs, ontology alignment) buys nothing at 10²–10³ nodes with no server; (b) the hard part is semantic typing, pushed to LLM judges + human adjudication, where RDF/SHACL add no leverage; (c) the field's lighter peers (GROUNDING.md) and even the SOTA store (Kosmos) are non-RDF. Caramel sits between: **atomic like nanopubs, markdown like GROUNDING.md.** The borrow: keep nanopubs' explicit *separation of concerns* and *versioning/retraction* semantics. This aligns cleanly with the constitution's "no OWL/RDF/SHACL" and "files + git only" locks.

---

## 3. Core assumptions a correct solution must make

These are what the research implies a solution must *assume* — several of them are non-obvious to a newcomer.

1. **The danger is silent, not loud.** A correct solution does not target "the model can't do it." It targets "the model does it, convincingly, and is wrong on the domain." Design effort goes into *making wrongness visible*, not into raising raw capability. (RF-012, RF-011.)

2. **Convergence/compilation is not a correctness signal for the semantic sub-class.** Any gate that trusts "it ran and converged" is vacuous for the exact errors that matter (V2=149 L converged). Ground truth must be specific numerical values / equation variants / bounds carried in the claim itself. (RF-003 Impl 2, RF-006.)

3. **Faithfulness must be checkable at every hop, mechanically — not by judgment.** Passage→claim needs an excerpt hash + locator (so "does the source actually say this?" is a check, not an opinion); claim→code needs an enforced `implemented_by` link. Without the hash, `supported_by` is unfalsifiable (PaperQA2's WikiCrow: 24.9% cited-and-unsupported when not checked). (RF-005/RF-009 mechanism (3); RF-001 RCS.)

4. **Absence of evidence is a first-class state.** "The literature doesn't say" must be representable as a flagged assumption with a risk level — forcing a confident claim where evidence is absent *manufactures* the silent failure. (RF-004.)

5. **Contradiction is normal and must be representable, but never auto-resolved.** ~2.34 contradictions/paper in biology (RF-002); the SOTA stores (Kosmos/PaperQA3) have *no* contradiction representation, so this is genuinely additive — but ContraCrow agrees with experts only 60.4% vs human-human 75.5%, so machines *propose* edges, humans *adjudicate*. A draft-edge state is required from day one to avoid a later schema migration. (RF-002, RF-008.)

6. **Interpretation is the least-reliable tier and must be confidence-capped.** Computed/synthesis claims (57.9% accuracy in Kosmos) cannot inherit the confidence of the evidence they derive from. (RF-008.)

7. **Errors cascade, so grounding must be per-unit, not per-session.** A 5.7× subproblem→main-problem accuracy gap means one wrong early claim poisons everything downstream; routing the *exact* dependency closure per slice is structurally required, not an optimization. (RF-003 Impl 3.)

8. **The knowledge layer is a *complement* to numerical validation, and must be positioned and tested as such.** Assuming the layer is the sole or dominant lever is contradicted by RF-013. (See §4.)

---

## 4. Where the literature disagrees (contested concepts, with the stronger side)

The corpus contains an honest disconfirming pass (RF-013, domain-intrinsic) that I am required to surface, not bury. Each is a genuine fault line.

| Contested concept | Disconfirming evidence | Which side the evidence favors |
|---|---|---|
| **The knowledge layer is *the* lever for hard-domain correctness** | Judge-Agent gets 42%→1.5% with **automated classical validation and no knowledge layer** (RF-012/013). The cheap post-hoc validator may capture most of the value. | **Split.** Validation dominates the *numerical* sub-class. The knowledge layer's defensible territory is the *semantic* sub-class with no convergence signal (V2=149 L). Evidence favors **complementary**, not dominant. Unresolved at 2026 capability — needs measurement. |
| **Atomic findings (c) beat a prose research dump (b)** | SciCode's "scientist-written background" *is* structured prose, *already* lifts models, with no atomicity/locators/hashes — and its authors warn it "may over-specify." Nothing in the literature shows atomic > prose. (RF-013 Challenge 4.) | **Genuinely unproven.** This is the highest-stakes open question; the whole concept's marginal value over a prose dump rests on it. |
| **Per-slice routing is *required*** | ~1M-token windows + context-aware compression (91% info at 68% context) erode "you must route." Lost-in-the-middle (11/13 LLMs <50% by 32K) still kills *naive whole-dump*. (RF-013 Challenge 2.) | **Routing favored for quality-at-the-margin, not feasibility.** The justification shifts from "you can't dump" to "dumping degrades precision on the load-bearing claims." Weaker than 2024, still real. |
| **The background/knowledge lift is large** | 2024 lift was +167%; the 2026 with-vs-without delta is **unpublished** and plausibly smaller at ~58% base capability. (RF-011/013 Challenge 3.) | **Magnitude unknown.** The direction holds (background still lifts all models); the size is the question. |
| **Markdown-frontmatter is the right store** | Nanopublications (RDF) are the established atom; markdown forgoes global machine interop. (RF-010.) | **Markdown favored** for a single-project, no-server, dual-audience tool — but the rejection is now *informed*, not reflexive. |

The unifying observation: every fault line resolves on **one experiment** — does atomic-claim grounding (c) beat a structured-prose dump (b), on 2026 frontier models, on a domain with objective numerical ground truth? That experiment also settles the lift magnitude and the routing-necessity question as side effects.

---

## 5. What the research cannot determine (needs measurement / the expert)

1. **(c) > (b) at 2026 capability.** The decisive question. The literature gives the prose-dump analog (SciCode background) and shows it lifts, but no source isolates the marginal value of *atomicity + locators + hashes + routing* over good prose. This is empirical and currently unanswered. *Resolution: the 3-arm ablation on a domain with objective ground truth.*

2. **The complementarity boundary with numerical validation.** How much of the 42% silent-failure rate is semantic (knowledge-layer territory) vs numerical (validation territory)? The research asserts the split exists but does not size the partition. *Resolution: classify the failure cases; measure the knowledge layer on the semantic subset specifically.*

3. **The 2026 background-lift magnitude.** Unpublished. *Resolution: measure in the ablation.*

4. **Dependency-closure scale ceiling.** Plain-file frontmatter traversal is supported by the literature for 10²–10³ nodes; the scale at which it becomes a bottleneck is not derivable from any source. *Resolution: architect's call (Stage 04); the shared-store concurrency pattern (Kosmos) is the documented latent upgrade, not a Phase-1 need.*

5. **RCS retrieval depth vs cost.** PaperQA2 saturates at depth 20–30 at ~$4.48/article; the cost-quality curve at caramel's deployment scale and price point is unpublished. *Resolution: tune at Stage 02.*

6. **Domain selection for the ablation beyond the obvious.** The corpus names candidate domains (Ising/Metropolis; popPK), but that finding (RF-007) is `user-example-specific` and down-weighted; the *structural* criteria are what matter and they are derivable: a qualifying domain needs (a) objective numerical/conservation-law ground truth, (b) reliable model production of compile-but-wrong code, (c) public literature sufficient to author verified claims. Any domain meeting those three serves; the specific choice is the expert's. (RF-003 Impl 1.)

---

## The structure the research implies (3-bullet sharp statement)

- **The axis is the silent semantic residual, split from the numerical residual.** Frontier models produce hard-domain code that compiles and converges while being domain-wrong; that residual divides into a *numerical* sub-class (catchable by automated validation, already solved 42%→1.5% without any knowledge layer) and a *domain-semantic* sub-class (wrong threshold/variant/bound, **no convergence signal**) — and the latter is the only territory a knowledge layer uniquely owns. A correct solution targets the semantic sub-class and positions itself as the *complement* to numerical validation, never its replacement.

- **The atom and every mechanism are established prior art; the only defensible novelty is the bundle enforced per-slice at build time.** Atomic verified claims with separated provenance/identity/contested facets and a status lifecycle (nanopublications), two-kind origin with interpretation confidence-capped (Kosmos), cite-or-flag (GROUNDING.md), per-claim traceability and per-stage grounding all exist independently. The structure to honor is *continuous mechanical faithfulness*: every hop — passage→claim (excerpt-hash + locator), claim→claim (contradiction edges, human-adjudicated, never auto-resolved), claim→code (enforced cite-or-flag with assumption as a first-class state) — is checkable, and the claims are routed as a per-unit dependency closure because errors cascade (5.7× accumulation gap).

- **The whole value proposition reduces to one unproven empirical bet:** that atomic-claim grounding (arm c) beats a structured-prose research dump (arm b) on 2026 frontier models. The literature supports the prose dump's lift but isolates *nothing* about the marginal value of atomicity/locators/hashes/routing over good prose — and explicitly warns curated background "may over-specify." This must be *measured* on a domain with objective numerical ground truth before the architecture is trusted; it is a real kill-condition, not a formality.
