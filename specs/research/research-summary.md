# Research Summary — Jacquard v2 (Caramel)

> 🟡 **FROZEN — Stage-01 milestone (closed 2026-06-13).** Historical approval-gate record. The living synthesis is [domain.md](domain.md); the current direction is [current-decisions.md](../current-decisions.md). Do not edit. See [KNOWLEDGE-MAP](../../KNOWLEDGE-MAP.md).

_Stage 01 Domain Research · Approval-gate artifact · 2026-06-12 (closed 2026-06-13)_
_Status: **APPROVED — Stage 01 closed; passed an adversarial Opus 4.8 concept/moat critique (PASS-WITH-CONDITIONS, conditions resolved in §6).** Four rounds: R0 (sonnet, thin/2024) → opus critique → R2 (deep, 2025-26) → R3 (build-vs-integrate) → Opus-4.8 critic gate. Resolved under two new operator pillars: **caramel must be free for every user**, and **cost-democratization** (cheap models reaching frontier-grade domain correctness). See §6._

---

## 1. What We Now Understand About the Domain

### The core problem is real but must be reframed for 2026 capability

Two things are simultaneously true. (1) The failure pattern is real and now **quantified across domains**: a 2026 study (Yang, arXiv:2603.25780) finds **42% of LLM-generated scientific-simulation code is silently wrong across 12 domains** — it compiles, runs, appears to converge, and is fundamentally incorrect (e.g. a CFL violation makes stress predictions wrong by 3x). PKGPT (2026) shows a clinical instance: tobramycin V2 = 149 L, ~10-fold too high, passing NONMEM convergence. (2) **Base models have leaped since 2024.** SciCode, the load-bearing benchmark, went from **4.6%** (Claude 3.5-Sonnet, 2024 historical baseline) to **~56-60% in June 2026** (Claude Fable 5 60.2%, Gemini 3.1 Pro 58.9%, GPT-5.4 56.6%).

So the honest 2026 thesis is **not** "LLMs catastrophically fail hard-domain code" — at ~58% that's false. It is: **frontier models are now good enough to be trusted, and therefore dangerous — they are silently wrong on the residual ~40%, and those failures are domain-correctness errors that compile and pass generic tests.** Scientist-written background still lifts every model on SciCode (the knowledge-lift *lever* survives the capability jump), but the **2026 magnitude of that lift is unpublished** — and whether *atomic* findings beat a *prose dump* at 58% capability is unproven. That is exactly what Phase-0 must measure, and it is now the whole experiment.

### The state of the art for knowledge assembly is no longer PaperQA2 — it's PaperQA3 + Kosmos

PaperQA2 (2024, 85.2% precision / 66.0% accuracy vs human 64.3%/63.1% on LitQA2) remains a sound *architectural* reference — dynamic tool ordering beats fixed, RCS reranking determines accuracy more than the embedding model, citation traversal adds orthogonal signal. But it is superseded: **PaperQA3** (Edison, live 2026-02-18) is multimodal across 150M+ papers/patents; **Kosmos** (FutureHouse/Edison, Nov 2025) moved from a single agentic loop to a **multi-agent system over a shared structured world model** (≈200 rollouts, 1,500 papers, 42,000 LOC/run; 79.4% statement accuracy). ContraCrow's contradiction finding (2.34/paper, 70% expert-validated) still stands.

### How SOTA actually stores scientific knowledge (operator ask (c) — feeds FINDINGS-SPEC)

Three reference points, now characterized (Round-1 never read this layer):
- **Kosmos world model:** the atom is a *report statement*; **every statement cites either a literature publication OR a specific Jupyter notebook** (two-kind provenance: source vs computed). Interpretation statements are the least reliable tier (57.9% vs 85.5% for data statements). The internal schema is unpublished — notably **not RDF** — and there is **no contradiction/uncertainty representation** in the store.
- **PaperQA2 record model:** contextual-summary + citation-key (`pqac-…`) → source passage. Not an atomic typed claim per file — a summary-with-key, which is the contrast that most informs FINDINGS-SPEC.
- **Nanopublications:** the 20-year RDF standard for caramel's exact atom — **assertion graph + provenance graph + publicationInfo graph**, plus a **2025 knowledge-provenance extension** that publishes a citable schema for an assertion supported by **multiple, possibly conflicting** sources (i.e. caramel's `contradicts`/`contested`). A 2025 survey catalogues 23 such ontologies.

**Net for FINDINGS-SPEC:** caramel's atom and contradiction edge are *established prior art*, not inventions; the novelty is the routing + gate. The markdown-over-RDF choice is **defensible but must be recorded as informed** (see §2).

### The moat must be restated — cite-or-flag is no longer unique

Round-1's "no competitor combines cite-or-flag + excerpt-hashes + status-lifecycle" was **stale**. **GROUNDING.md** (Palmblad et al., arXiv:2604.21744, Apr 2026) already does **cite-or-flag** (refuse-and-cite the Hard Constraint), **versioned provenance** (commit-SHA), and **domain-constraints-over-user-intent** for hard-domain code — with a mass-spec proteomics case study, exactly caramel's beachhead. Nanopublications cover the atom + contradiction; Kosmos covers per-claim traceability; Spec Kit Agents (arXiv:2604.05278) covers per-stage repo grounding; Tessl Registry covers versioned shared specs. The defensible claim is narrower and stands: **caramel is the first to bundle these for per-slice, build-time grounding of code against verified domain claims, with a mechanical gate.**

### v1 is a richer foundation than initially characterized — v2 is an evolution (unchanged from R1)

v1 already has status, confidence, provenance tags, source chains, and a maintained INDEX. v2 adds the mechanical layer: claim-level locators, excerpt hashes, `contradicts` edges, computed dependency-closure routing, cite-or-flag at the gate. (This correction is an operator self-report — tagged `decision`/`asserted`, not "established" evidence.)

---

## 2. Architectural Implications

The Architect (Stage 04) must incorporate or explicitly reject each.

**Agentic research loop is required — and it stays a relay loop in Phase 1.** Dynamic > fixed (PaperQA2). The relay/round-file mechanism is the correct implementation at caramel's bounded scale. Kosmos's multi-agent-over-shared-store is the **scale upgrade**, not a Phase-1 rewrite — and caramel's on-disk findings corpus already plays the world-model role, so the upgrade is "the relay loop with concurrency," not a new architecture. (RF-014)

**RCS-before-`supported_by` is a confirmed Phase-1 constraint** (unchanged). An LLM must evaluate passage relevance/faithfulness before a passage is accepted as `supported_by`.

**Per-slice dependency-closure routing is required — but for quality, not feasibility.** SciCode error accumulation (subproblem→main gap) grounds per-slice routing over whole-dump; long-context evals confirm naive dumping degrades (lost-in-the-middle). Caveat (RF-013): ~1M-token windows weaken the "must route, can't dump" framing — routing wins at the margin.

**Knowledge storage = markdown-frontmatter, now an informed choice (NEW).** FINDINGS-SPEC must state the markdown-over-RDF rationale citing nanopublications; keep assertion/provenance/identity/contested-ness as explicitly separated facets (mirroring nanopubs); reuse nanopub versioning/retraction as the reference for `superseded`/`retracted`. Two-kind provenance (source vs computed/synthesis) is SOTA-validated by Kosmos; `kind: synthesis` should default to lower confidence (interpretation = least reliable tier). (RF-008, RF-010)

**The moat is the per-slice integration, not any single mechanism (RESTATED).** Positioning must say "first to bundle [atomic+verified+locator-hashed+per-slice-routed+cite-or-flag-gate] for build-time grounding," never "no one has cite-or-flag." Consider borrowing GROUNDING.md's HC/CP error-vs-warning split. (RF-005 restated, RF-009)

**Domain-specific test cases are required — doubly confirmed.** SciCode + PKGPT + the Judge-Agent study all show generic compile/run tests miss silent failures; domain-specific assertions (known constants, conservation laws, plausibility bounds, well-posedness/convergence) are required. Numerical-stability/regime violations (CFL) are a concrete hallucination-trap class. (RF-012)

**Position caramel as complementary to automated validation, not a replacement (NEW).** The Judge-Agent result (42%→1.5% via automated classical validation, no knowledge layer) is the strongest challenge to the necessity of curation. The defensible framing pairs caramel's *semantic* grounding (catches wrong-threshold/variant where there's no convergence signal — e.g. V2=149 L) with numerical validation. Phase-0 must show curation earns its tax. (RF-013)

**Inline draft edges on `contradicts`, excerpt-hash split by source accessibility, v2-as-evolution** — all unchanged from R1 (Q-R1-D/G/F).

---

## 3. Load-Bearing Sources Behind Each Major Finding

**Historical baseline (2024) — keep, labeled as baseline:**

**SciCode** (**Tian et al.** [R2 author fix, was "Huang"], arXiv:2407.13168, NeurIPS 2024)
- 2024 baseline: Claude 3.5-Sonnet **4.6%** no-bg → **12.3%** with scientist background (+167%); o1-preview 7.7% realistic setting. Source: paper Tables. **VERIFIED.**
- "Knowledge deficits drive failures"; 5.7x subproblem→main error accumulation. Source: §4. VERIFIED / internally consistent.

**PaperQA2 / ContraCrow** (Skarlinski et al., arXiv:2409.13740, 2024)
- 85.2% precision / 66.0% accuracy vs human 64.3%/63.1%; 21.9% abstention; ContraCrow 2.34±1.99/paper, 70% validated. **VERIFIED verbatim.**
- Dynamic vs fixed: 54%→60% acc, 71%→79% recall. Source: **FutureHouse engineering blog** (not arXiv §4). **[R2 fix: the "p=0.015" was a transplant — the only p-value here is p=0.014 for the depth-1→10 RCS ablation; removed from the dynamic-vs-fixed claim.]** "~95% recall at depth 20" is a blog gloss — softened.

**Current (2025-26) — added this round:**

**SciCode 2026 SOTA** (Artificial Analysis leaderboard, accessed 2026-06-12): Claude Fable 5 **60.2%**, Gemini 3.1 Pro **58.9%**, GPT-5.4 **56.6%**. With-vs-without-background 2026 delta **NOT separately published — UNVERIFIED, flagged.** (RF-011)

**Kosmos** (arXiv:2511.02824, Nov 2025): shared world model; per-statement provenance to publication OR notebook; 79.4% statement accuracy (85.5% data / 57.9% interpretation); no contradiction store. (RF-008)

**PaperQA3** (edisonscientific.com, live 2026-02-18): multimodal, 150M+ papers/patents, LABBench2-leading. (RF-008)

**GROUNDING.md** (Palmblad et al., arXiv:2604.21744, Apr 2026): HC/CP; refuse-and-cite; commit-SHA provenance; markdown, document-scoped. **VERIFIED.** (RF-009)

**Nanopublications + 2025 knowledge-provenance** (nanopub.net; doi:10.1007/s00799-025-00431-x + CEUR Vol-3937; survey PMC12376154, 23 ontologies): RDF assertion/provenance/pubinfo + 4th knowledge-provenance graph for supporting+conflicting evidence. Structural facts confirmed via two independent summaries; exact predicate IRIs **UNVERIFIED** (Springer gated, CEUR PDF unparsed). (RF-010)

**Judge Agent** (Yang, arXiv:2603.25780, Mar 2026): 42%→1.5% silent failure, 134 cases / 12 domains; CFL → 3x stress; clinical CT n=200 → 99% expert quality. **VERIFIED via PDF.** (RF-012)

**Spec Kit Agents** (arXiv:2604.05278, Apr 2026): per-stage context-grounding hooks; +0.15/5, p<0.05. (RF-009)

**PKGPT** (**2026** [R2 date fix, was "2025"], Pharmaceutics **18**(4):501, 2026-04-18): three datasets = **warfarin, theophylline, tobramycin** [R2: third was "unspecified"]; tobramycin **V2=149 L (~10-fold)** confirmed; expert **"13.2 L" UNVERIFIED** (gated); 149 L subject to non-determinism. (RF-006)

**DomAgent** (**2026** [R2 date fix], arXiv:2603.21430, AAMAS 2026 EA; Wang et al.): DS-1000 58.6% / +7.6pp — the paper's own claim, not re-derived. (RF-005)

**Landscape facts [R2 fixes]:** Superpowers ~**147-150k** stars (was "174k"); GSD = **gsd-build/get-shit-done** (was fabricated `jellysquid3/gsd`); Snyk ToxicSkills = **36% ecosystem-wide over ClawHub+skills.sh (~3,984 skills)**, **not** "36.8% of Superpowers skills."

---

## 4. What's Still Uncertain / Deferred

- **Does atomic (c) beat prose (b) on 2026 models?** The whole Phase-0 question; unproven (RF-013). → R2 operator question.
- **2026 magnitude of the background lift.** Unpublished; may have diminished at ~58% capability (RF-011). → measure in Phase-0.
- **Curation vs automated validation.** Likely complementary (semantic vs numerical), but caramel hasn't shown curation beats validation+strong-base-model (RF-013).
- **Relay vs shared-store loop** for Stage-01 if research becomes data-heavy (RF-014). → R2 operator question (confirm direction).
- **Markdown vs richer schema** for FINDINGS-SPEC — recommendation is markdown, informed (RF-010). → R2 operator question (confirm + the two borrowings).
- **Benchmark domain final lock** (SciCode-Ising primary, popPK/PKPy stretch); **Phase-2 caps 5-9**; **RCS depth vs cost**; **dependency-closure at scale**; **localization mini-eval** — all unchanged from R1.

---

## 5. Citation Coverage

**Split by era (R2):**

**2024 historical baseline:** PaperQA2/ContraCrow (2409.13740), SciCode/Tian (2407.13168), GraphRAG (2404.16130) — kept, relabelled as baseline where superseded.

**2025-26 current:** Kosmos (2511.02824), PaperQA3 (Edison), GROUNDING.md (2604.21744), nanopublications + 2025 knowledge-provenance (s00799-025-00431-x, CEUR Vol-3937, survey PMC12376154), Judge Agent (2603.25780), Spec Kit Agents (2604.05278), PaperArena (2510.10909), SciCode 2026 leaderboard, Tessl Registry, PKGPT-2026 (18040501), DomAgent-2026 (2603.21430), long-context-vs-RAG evals (2501.01880 + 2025-26 reviews).

**Papers given:** 5 baseline + **~12 new current** = 17 · **Followed (read full/HTML/PDF):** PaperQA2, SciCode, Kosmos, GROUNDING.md, Judge Agent, SciCode-2026 leaderboard, plus R1's 8 outward citations · **Deferred:** nanopub exact predicate IRIs (gated), Tessl deep internals, PaperArena/SciNetBench full eval tables (directional only), R1's 6 deferred · **Digests written:** **11** total — 4 R1 (RP-paperqa2, RP-scicode, RP-pkgpt, RP-domagent; all R2-corrected in place) + **3 new R2** (RP-kosmos-edison-2025, RP-grounding-md-palmblad-2026, RP-nanopublications-knowledge-provenance-2025) + RP-spec-kit-agents-2026.

**Findings:** 7 R1 (001-004/007 corrected in place; 005/006 updated; 003 author+baseline fixed) + **7 new R2** (008-014) = **14**.

---

---

## 6. Round-3 — Build-vs-Integrate & the Free-for-Everyone Constraint (Stage-01 close)

Round 3 (`build-vs-integrate.md`) asked, component by component: build it, integrate it, or borrow the design? The result is the most consequential architectural finding of the stage — **the research engine mostly doesn't need building, it needs driving** — and it was then re-decided under the operator's hard rule that **caramel must cost the user nothing**.

### The free-for-every-user constraint (operator hard rule, 2026-06-13 → constitution non-negotiable #8)

caramel the software is free and open-source; **no paid dependency may be required to run the core.** The honest implication: "self-host PaperQA2" is *cheaper*, not *free* — RCS reranking is real LLM inference (~$4–5/deep question on an Opus-class model). So "free" resolves to **BYOK** (the tool is free; the user runs it on their own LLM credentials) with a **local-model (Ollama/llama.cpp) path designed-for now and shipped later** for true $0. Every paid service is opt-in only.

### Resolved component verdicts

| Component | Verdict (free-rule-adjusted) |
|---|---|
| Literature discovery | **Default = free Semantic Scholar + arXiv** (works for everyone, $0). |
| **FutureHouse CROW/FALCON** (life-sci/chem discovery) | **Opt-in accelerator, off by default.** caramel prompts the user *"have a FutureHouse API key?"* / *"are you an academic (free tier)?"*; enabled only if supplied. Reproducing its life-sci edge in pure OSS is hard, so we expose it rather than rebuild it. **Does not shrink the moat** (the moat is the verified-knowledge layer, not discovery) and **stays free-rule-compliant** (never required). |
| **PaperQA2** (agentic retrieval + RCS rerank + grounded QA = caps 1–4) | **INTEGRATE-lib, self-hosted, BYOK backend.** `pip install paper-qa` (Apache-2.0), driven on whatever model the user supplies; backend abstracted for the later local path. Caramel does **not** rebuild retrieval/full-text/RCS/citation traversal. |
| ContraCrow (contradiction detection) | **INTEGRATE-lib when unlocked (Phase 2)** — it's a PaperQA2 config, not a separate engine. Caramel builds only the schema (`contradicts` edge + adjudication gate, Phase 1). |
| Storage/provenance (nanopublications) | **BORROW design only** — markdown-frontmatter; borrow facet-split + versioning/retraction semantics. No RDF, no paid network. |
| Multi-agent shared store (Kosmos) | **BORROW only** — $200/run violates the free rule; the on-disk findings corpus already plays the world-model role. Relay loop now; shared-store = documented scale upgrade. |
| Numerical validation (SciCode harness) | **INTEGRATE** (Apache-2.0); caramel's semantic grounding is *complementary* to it, not a replacement. |
| **Verified-knowledge core** | **BUILD — the only un-delegatable part.** |

### What caramel must build itself (none of it costs anything to run beyond BYOK tokens)

1. **FINDINGS-SPEC + its validator** — status lifecycle (nothing builds on `disputed`), excerpt-hash faithfulness check, `contradicts` adjudication.
2. **Per-slice dependency-closure routing** — hand each code slice exactly its verified claims.
3. **The cite-or-flag gate** at code-generation time.
4. **Thin stage-glue** driving PaperQA2 (on a BYOK/local model) and shaping its prose output into typed atomic findings.

### Future options (researcher-facing tier — deferred, explicitly NOT killed)

nanopublications and Kosmos are borrow-only in v1 because they're hard to integrate (like FutureHouse) and/or costly (Kosmos = $200/run), and the free rule forbids requiring them. But they are **kept as documented future upgrades, not written off** — if caramel proves out, real researchers / domain experts may want:
- **nanopublication RDF export** — emit findings in the 20-year scholarly-knowledge-graph standard so caramel's verified claims interoperate with the wider research ecosystem (Phase-4 export byproduct; opt-in).
- **Kosmos-style concurrent research tier** — a multi-agent-over-shared-world-model upgrade for genuinely data-heavy literature corpora, when the relay loop hits its ceiling.

Both are gated behind *"caramel performs well AND a user actually needs them"* — a paid/heavyweight tier layered on top of the free core, never a requirement for it.

### Source flexibility — not just academic papers (operator concern, 2026-06-13)

The knowledge layer is **source-agnostic**. A finding's evidence is `source + locator + excerpt-hash`, which works for *any* full-text document: **industry spec reports, ISO/IEEE standards, regulatory texts, client requirement docs** — not only journal papers. PaperQA2 ingests arbitrary PDFs/text, not just academic. The *only* academic-specific piece is the **discovery** layer (SemScholar/arXiv/FutureHouse *find* papers); for industry/non-academic work the user **supplies the documents directly** as input materials and caramel ingests / types / routes them identically. A domain expert dropping a complex industrial spec report is a **first-class supported path**, not a special case. (This is the difference between *finding* sources and *grounding against* them — caramel's value is the latter, which is domain-neutral.)

### Performance measurement — SciCode *is already* the ablation (operator, 2026-06-13)

caramel's correctness is **measurable with hard numbers**, and the key realization: **SciCode already IS a 2-arm ablation.** Its headline result is precisely vanilla (a) vs **with-scientist-written-background (b)** — the background *is* the prose dump. It's public (Apache-2.0, GitHub) and ships the full test harness + gold solutions + that background. So:

- **Arms (a) and (b) come free** from SciCode — no authoring.
- **Arm (c) — atomic findings — is machine-distilled** by caramel's own research engine from the *same* scientist background. **The operator authors nothing** and needs no deep-research expertise; the pipeline produces arm (c).
- **The model axis doubles as the cost-democratization proof** (see below): run arm (c) on a *cheap* model vs arm (a) on an *expensive* one. Exact-known-answer subproblems (2D-Ising kT/J≈2.269) make "correct or not" unambiguous.

Net: the Phase-0 ablation the critic demanded is **cheap (tens of $, a few subproblems), automated, and dual-purpose** — not the hundreds-of-dollars, expert-authored burden it first appeared to be. It runs as an early **Phase-0 step driven by the pipeline**, before Phase-1 product code.

### Cost-democratization thesis (operator, 2026-06-13 — a second value pillar)

Even if the best frontier model builds hard-domain software as well or better than caramel, **not everyone can afford frontier inference.** Most users are on a ~$25/mo Claude Pro / ChatGPT Plus subscription; throwing a complex hard-domain build at a top model burns time and heavy metered API spend. caramel's knowledge layer lets a **cheaper/smaller model punch above its weight** — frontier-grade *domain correctness* on a budget.

This **answers the model-trend risk** (critic risk #2): caramel is **not** betting against scaling. It's betting that *affordable access* to frontier-grade domain correctness will always lag raw frontier capability, and the knowledge layer closes that gap cheaply. The pitch widens from "catch the silent residual 40%" to **"democratize hard-domain correctness — frontier-quality grounding without frontier-cost inference."** Survives even as base models improve, and ties directly to the free-for-every-user rule ([[caramel-free-for-every-user]]) and the v1 Ollama path.

### Critic gate (Opus 4.8, honest critique) — resolutions (2026-06-13)

The Stage-01 concept/moat survived an adversarial Opus 4.8 critique: **PASS-WITH-CONDITIONS**. Resolutions:

- **Risk #1 (un-gated ablation, HIGH):** reinstated as a **cheap, automated, SciCode-native Phase-0 step before Phase 1** (see above). A strongly-negative result (c ≤ b) is a real redirect to a structured-research-docs product. The budget objection is dissolved by SciCode-as-ablation + machine-distilled arm (c).
- **Risk #2 (model-trend bet, MED-HIGH):** answered by the **cost-democratization thesis** above — the value survives rising base capability.
- **Risk #3/#4 (moat is a head-start, not a fortress):** accepted honestly. The moat is **execution + beachhead-trust + the cost-democratization wedge**, not a defensible bundle. The only asset with network-effect potential (a shared, contested-aware domain-knowledge corpus, Appendix F) stays deferred but is named as the *eventual* moat-builder.
- **Risk #4 (circularity) — `verified` semantics DECIDED:** **tiered, human tier optional.** Default free/automated path: agent produces findings as `verified` via LLM-judge + excerpt-hash — claim scoped honestly to *"no source-less invention"* (kills confabulation), **not** *"beats the base model on correctness."* An **optional** human/expert sign-off tier (`expert-verified`) is available for regulated/critical work — opt-in, never required (preserves free + automated). _(Architect formalizes the status level at Stage 04.)_
- **Risk #5 (free path vs strong-model):** turned into a *feature* — running the knowledge layer on cheaper/local models is the **point** of the cost thesis, and the ablation's model axis measures exactly how far it closes the gap.

### License / cost summary

Zero Apache-2.0 conflicts (PaperQA2, futurehouse-client, nanopub-py, SciCode all Apache-2.0). No paid service is load-bearing: default path = free OSS + the user's own (or local) LLM. The free-rule sharpens rather than dissolves the **integration moat** — delegating the borrowable machinery leaves caramel owning exactly the verified-knowledge-layer + per-slice-gate bundle that nothing else integrates.

_Full detail: `build-vs-integrate.md`. R2 decisions (Phase-0 kept dropped, integration-moat positioning, relay loop, markdown+borrow storage) are recorded in `research-round-R2.md`._

---

_Approval gate: **CLOSED 2026-06-13.** Operator approved after resolving the free-for-every-user constraint and the build-vs-integrate component verdicts (§6). Integrity fixes and disconfirming evidence are applied across all artifacts._
