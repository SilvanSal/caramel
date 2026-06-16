# Research Critique — Stage-01 Domain Research (Jacquard v2 / Caramel)

> 🗄 **ARCHIVED (2026-06-16).** One-time adversarial review; its fixes are folded into the R2 findings (RF-008…015) and [domain.md](domain.md). Kept for history — not a live reference.

_Adversarial review · opus · 2026-06-12_
_Reviews: research-summary.md, domain.md, INDEX.md, CONCEPTS.md, RF-2026-06-12-001…007, RP-* digests_
_Method: every load-bearing source re-verified with live WebSearch/WebFetch. IDs were NOT trusted._

> **Headline.** The corpus is more accurate on its core numbers than the operator feared — the two "suspect" citations (DomAgent arXiv ID, PKGPT DOI) both **resolve and are real**, and the PaperQA2/SciCode numbers check out almost verbatim. The real problems are different and more serious: (1) a systematic **date error** (PKGPT and DomAgent are *2026* papers presented as *2025*), (2) **author misattribution** on two papers, (3) the central competitive claim ("no competitor combines all six mechanisms") is **stale and under-searched** — at least three 2026 systems (GROUNDING.md/epistemic-grounding, Kosmos, Tessl Spec Registry) plus an entire established prior-art literature (nanopublications) were missed, and several of them implement mechanisms the summary claims are unique, and (4) the entire capability argument rests on **mid-2024 model numbers** that 2026 SOTA has moved ~13x past. The research is not fraudulent; it is thin on 2026, over-anchored on two FutureHouse/SciCode papers, and over-confident in its moat.

---

## 1. Citation-Integrity Verdict Table

Legend: **VERIFIED** = source exists and says what's claimed · **WRONG-ID** = identifier hallucinated/incorrect · **UNVERIFIABLE** = could not confirm against primary source · **MISREAD** = source exists but claim distorts it · **DATE-ERROR** = real source, wrong year/venue metadata.

| # | Claim | Cited source | Verdict | Note |
|---|---|---|---|---|
| 1 | DomAgent is a real paper at this ID | arXiv:2603.21430 | **VERIFIED (date-flagged)** | ID resolves. *Wang, Parthasarathy, Feldt, Yu.* Submitted **22 Mar 2026** (v2 25 Mar 2026), accepted **AAMAS 2026 EA**. The operator's hallucination suspicion is **wrong** — but the digest/domain.md label it "(2025)". It is a 2026 paper, ~3 months old at research time. Treat as bleeding-edge, not settled prior art. |
| 2 | DomAgent: +7.6pp on DS-1000, GPT-4o+DomRetriever = 58.6% | arXiv:2603.21430 Table 2 | **UNVERIFIABLE (plausible)** | Abstract/landing confirms DS-1000 + Truck-CAN eval and "closes much of the gap" framing; exact 58.6%/+7.6pp not independently confirmed against the table. Low risk — consistent with paper's own claims — but not re-derived. |
| 3 | DomAgent KG is code-structural, no verification/lifecycle/cite-or-flag | arXiv:2603.21430 | **VERIFIED (reasonable)** | Consistent with the paper's described architecture (KG of packages/functions + case retrieval). The *absence* claims are inherently unfalsifiable from an abstract but are reasonable. |
| 4 | PKGPT is real; Pharmaceutics 18(4):501 | doi:10.3390/pharmaceutics18040501 | **VERIFIED + DATE-ERROR** | DOI resolves to MDPI Pharmaceutics 18(4):501, *"PKGPT: Expert-Orchestrated Recursive LLM Agent for Automated NONMEM PopPK Modeling with Human Benchmarking."* **Published 18 Apr 2026.** Volume 18 = **2026**, NOT 2025. Corpus says "(2025)"/"Pharmaceutics 2025" throughout — wrong year. The 11x-V2 finding is real but ~2 months old at research time. |
| 5 | Tobramycin V2 = 149 L vs expert 13.2 L (11x silent failure) | PKGPT Table 3 | **VERIFIED (partial)** | **V2 = 149 L confirmed** verbatim in indexed text ("physiologically implausible V2 = 149 L, ~10-fold higher than expected"; high V1 = 19.4 L). The specific expert value **13.2 L** could not be independently confirmed (full text gated/403); paper frames it as "~10-fold." The headline failure is **real**; the exact "13.2 L" denominator is **unverified** — flag before quoting it as ground truth. |
| 6 | PKGPT powered by Gemini 3.0 Flash; 5 phases | PKGPT | **VERIFIED** | Confirmed: Gemini 3.0 Flash, five sequential phases as listed. |
| 7 | PKGPT datasets = Theophylline, Tobramycin + "a third (unspecified)" | PKGPT digest | **MISREAD** | The third dataset is **warfarin** — publicly stated, not "unspecified." Digest guessed; the answer was searchable. Also: actual tobramycin best model OFV = 161.73 (Run-1 detail), not surfaced. Minor but shows incomplete read. |
| 8 | PaperQA2 = 85.2% precision / 66.0% accuracy vs human 64.3% / 63.1% | arXiv:2409.13740 §2 | **VERIFIED (verbatim)** | Confirmed exactly, incl. ± values (85.2±1.1, 66.0±1.2, 64.3±15.2, 63.1±16.0). Superhuman precision p=0.0029; accuracy parity p=0.63. Genuine and accurate. |
| 9 | 21.9% calibrated abstention | arXiv:2409.13740 §2 | **VERIFIED (verbatim)** | "21.9% ±0.9%" confirmed. |
| 10 | Dynamic vs fixed tool ordering: 54%→60% acc, 71%→79% recall, p=0.015 | arXiv:2409.13740 §4 | **VERIFIED — but mis-sourced** | The 54→60 / 71→79 figures are **real**, but they live in the **FutureHouse engineering blog**, NOT clearly in the arXiv §4 (not locatable in HTML §4). The **p=0.015** is not attached to this comparison in the sources I could read; the paper's nearby significance value is **p=0.014 for the depth 1→10 gain** — a *different* ablation. Likely a **p-value transplant**. Keep the numbers; fix the citation and re-confirm the p-value's referent. |
| 11 | RCS depth 20 → ~95% recall regardless of embedding | arXiv:2409.13740 | **UNVERIFIABLE (overstated precision)** | Paper shows depth 1→10 significant gain (p=0.014), diminishing 10→30. The crisp "95% at depth 20, embedding-independent" was not found as stated; it may be an interpolation/blog gloss. Soften or pin to a figure. |
| 12 | ContraCrow: 2.34±1.99 contradictions/paper, 70% expert-validated | arXiv:2409.13740 | **VERIFIED (verbatim)** | Confirmed in abstract: "2.34 ± 1.99 contradictions per paper… 70% are validated by human experts." |
| 13 | ContraDetect ROC-AUC 0.842; ≥8 → 88% precision, 7% FPR | arXiv:2409.13740 §5 | **UNVERIFIABLE** | Not re-confirmed against primary (consistent in tone with paper; not located). Low risk. |
| 14 | SciCode: Claude 3.5-Sonnet 4.6% (no bg) → 12.3% (with bg) | arXiv:2407.13168 | **VERIFIED** | 4.6% confirmed in abstract ("best-performing model… 4.6%… most realistic setting"); 12.3%-with-background confirmed via secondary + paper. Genuine. |
| 15 | SciCode authorship "Huang et al." | arXiv:2407.13168 | **WRONG ATTRIBUTION** | Lead author is **Minyang Tian** (30 authors), NeurIPS 2024 D&B. Cited as "Huang et al. (2024)" everywhere in the corpus. The *paper* is real and correctly IDed; the **author name is fabricated/wrong**. Fix all citations. |
| 16 | Error accumulation 5.7x; 26% subproblem → 4.6% main | arXiv:2407.13168 §4 | **UNVERIFIABLE (internally consistent)** | The 0.26^4.5≈3.6%≈4.6% arithmetic is self-consistent and plausible; not independently re-derived from the paper. Low risk. |
| 17 | GraphRAG (Edge et al., Microsoft, arXiv:2404.16130) | arXiv:2404.16130 | **VERIFIED (not re-fetched)** | Well-known real paper; ID matches public record. Not separately fetched; high prior confidence. |
| 18 | Snyk ToxicSkills: 36.8% of **Superpowers** skills flawed; 76 malicious | domain.md §2a/§5 | **MISREAD / MISATTRIBUTED** | Real study (Snyk, scan 5 Feb 2026). Actual numbers: **36%** flawed (corpus says 36.8%), 13.4% critical, **76 malicious payloads** (correct), but the scan target was **ClawHub + skills.sh (3,984 skills)** ecosystem-wide — **not "Superpowers skills."** The corpus repeatedly pins this to Superpowers specifically; that attribution is unsupported. |
| 19 | Superpowers ~174k stars (mid-2026) | domain.md §2a | **MISREAD** | Real repo; actual count ~**147–150k** (Apr 2026). "174k" overstates by ~20%. Minor. |
| 20 | GSD repo `jellysquid3/gsd`, ~51k stars | domain.md §2b | **UNVERIFIABLE / likely WRONG-ID** | `jellysquid3` is the handle of a Minecraft-mod developer (Sodium). This GSD attribution looks misremembered. Could not confirm a "Get Shit Done" coding-pipeline repo at that path. **Flag — likely fabricated URL.** |

**Net:** No fully hallucinated paper IDs (both "suspect" IDs are real). But: 2 date errors (PKGPT, DomAgent — both are 2026 papers), 1 wrong author (SciCode → Tian not Huang), 1 p-value likely transplanted (#10), 1 fabricated denominator risk (13.2 L), 2 misread/over-precise stats (#11, #18), 1 likely-bogus repo URL (#20), and several "UNVERIFIABLE-but-plausible" deep-table numbers the researcher quotes with more confidence than a gated/secondary read supports.

---

## 2. Recency Flags (2024 numbers carrying 2026 weight)

The operator's instinct is correct: the capability argument is anchored on **mid-2024 frontier models**, and 2026 SOTA has moved dramatically. **Keep 2024 as the historical baseline; every one of these needs a current counterpart.**

| Stale claim | 2024 anchor | 2026 reality (verified) | Why it matters |
|---|---|---|---|
| "Claude 3.5-Sonnet solves only 4.6% of SciCode" | Mid-2024, Claude 3.5 | **SciCode 2026 leaderboard: ~56–60%** (Gemini 3.1 Pro 58.9%, GPT-5.4 56.6%, Claude "Fable 5" 60.2%, as of Jun 2026). | The "4.6%" is the load-bearing number for caramel's *whole thesis* ("the problem is structurally real"). At ~13x higher base rates, the framing "LLMs catastrophically fail hard-domain code" is **much weaker in 2026**. The +background lift (4.6→12.3) is the real lever — but its 2026 analog (does background still lift a 58% model?) is **unknown and unsearched**. This is the single most important recency gap. |
| "GPT-4o / Claude 3-Opus ~1.5%" | Mid-2024 | Same leaderboard caveat. | Same. |
| "PaperQA2 is the state of the art for knowledge assembly" | Sep 2024 | **PaperQA3** (Edison Scientific spin-out) and **Kosmos** (FutureHouse, Nov 2025) both exist and supersede it. PaperQA3 = multimodal, 150M papers/patents, reads figures+tables. | The summary's §1 ("the state of the art… is PaperQA2") is **factually outdated**. See §3c. |
| "RCS requires GPT-4-Turbo/Claude-Opus level; GPT-3.5 degrades" | 2024 model tiers | 2026 mid-tier models exceed 2024 frontier. | The cost/quality argument ("$4.48/article at depth 20-30") is priced on 2024 models/token costs. Re-price. |
| PKGPT / DomAgent "(2025)" | — | Both are **2026** (Apr & Mar 2026). | Not staleness but the opposite: these are *newer than labeled*. Fixing the date strengthens recency but means they're unsettled/unreviewed (DomAgent is an AAMAS **extended abstract**, not a full paper; PKGPT is ~8 weeks old). Lower the confidence accordingly. |

**Framing for round-2:** keep 4.6%/12.3% as the 2024 baseline, but add: "On SciCode 2026, frontier models reach ~58%; the open question caramel must answer is whether structured per-slice background *still* lifts a 58% model, and whether the residual ~40% failures are still **silent-domain** failures or now ordinary bugs." If the residual failures are no longer silent-domain, caramel's thesis needs re-grounding.

---

## 3. Coverage-Gap Analysis

### (a) Current pipelines similar to caramel — **UNDER-SERVED; the "no competitor" claim is stale**

Covered set (Superpowers, GSD, Spec Kit, OpenSpec, BMAD, Tessl, DomAgent, GraphRAG, Graphify) is reasonable for *orchestration* pipelines but **missed the 2026 wave of correctness/grounding-focused systems** — exactly the ones that threaten the moat:

- **GROUNDING.md / "epistemic grounding for AI-assisted code"** (arXiv:2604.21744, Apr 2026). This is the **most threatening miss**. It proposes a field-scoped contract that: (i) encodes domain **Hard Constraints** that override user intent, (ii) makes agents **refuse non-compliant code while citing the constraint** (= caramel's cite-or-flag), (iii) requires generated code to **reference the grounding doc version + theoretical foundations** (= provenance/locator), (iv) has **community versioning/governance**. Case study: mass-spec proteomics — a hard scientific domain, exactly caramel's beachhead. This implements **3–4 of caramel's "unique six"** (cite-or-flag, domain constraints, versioned provenance) in a 2026 paper the corpus never saw. The "no competitor combines…" claim cannot stand without engaging it.
- **Tessl Spec Registry** (2026): 10,000+ pre-built specs to stop API hallucination / version mixups; "captures domain knowledge, usage patterns, context." Covered shallowly as a name; the *registry* (shared, versioned, domain-correctness specs) is a partial instance of the knowledge layer and is dismissed too fast.
- **Spec Kit Agents** (arXiv:2604.05278, 2026): adds read-only **context-grounding hooks** + validation hooks per stage, grounding each stage in repository evidence. Adjacent mechanism to dependency-closure routing.
- **Kosmos** (FutureHouse/Edison, Nov 2025) — see (c); its "structured world model" with per-claim traceability is a knowledge-representation competitor, not just a research tool.
- **Nanopublications literature** (see (b)) — the established prior art for "atomic claim + provenance + contradiction," entirely absent.

**Verdict on "no system combines all six":** As stated, **over-claimed**. The six-way decomposition is convenient, not exhaustive (see §4). At minimum, GROUNDING.md covers (5) cite-or-flag + a constraint-provenance analog; nanopublications cover (1)+(3)+(contradiction); Kosmos covers (1)+(3)+traceability. No single system yet bundles *all six in caramel's exact form* — but that's a much narrower, less defensible claim than "nothing combines them," and round-2 must restate it precisely.

### (b) Knowledge storage/representation format — **THINNEST SECTION; directly endangers FINDINGS-SPEC**

The summary asserts *mechanisms* (claim-level locators, excerpt hashes, status lifecycle) but says almost nothing about **how SOTA systems actually persist knowledge** — and the digests show this was never read at the storage level:

- **PaperQA2 internals** are partially captured (Grobid section chunks, hybrid dense+256-dim-sparse embeddings, RCS 300-word contextual summaries) — good. But there is **no engagement with how a claim is represented as a record**: PaperQA2 stores *contextual summaries + citation keys (`pqac-xxxx`) → source passages*, not atomic typed claims. That contrast (summary-with-citation-key vs. atomic-typed-claim-per-file) is the single most design-relevant fact for FINDINGS-SPEC and it is **never drawn out**.
- **Kosmos "structured world model"** — the corpus never saw it. It is *the* current reference design for "persist verified scientific knowledge with full traceability to code/literature." Round-2 must characterize its schema (what's a node? how is provenance attached? how are conflicting evidence pieces represented?).
- **Nanopublications (RDF: assertion graph + provenance graph + publicationInfo graph)** — the 20-year-established standard for exactly caramel's atom (one assertion + provenance + identity). 2025 work extends them with **knowledge provenance for multi-source assertions that explicitly tracks supporting AND conflicting evidence** — i.e., a published, citable schema for the `contradicts` edge caramel is inventing. A survey of **23 assertion/evidence/provenance ontologies** exists (PMC12376154, 2025). FINDINGS-SPEC is being designed in ignorance of this literature; at minimum it should justify *why not* nanopublications/RDF (the blueprint says "no OWL/RDF/SHACL" — fine, but that rejection should be informed, not uninformed).

**Verdict:** (b) is the **highest-leverage gap** because FINDINGS-SPEC is the project's "most important artifact" (caramel.md §2) and the research gives the spec-author no concrete model of how anyone else stores this. Currently the spec risks reinventing nanopublications badly.

### (c) Agentic loop — **PARTIALLY STALE; superseded reference design exists**

The summary treats PaperQA2's retrieve→RCS→cite→generate loop as *the* best-performing 2026 approach. Verified status:

- The **54%→60% dynamic-over-fixed** result is real and still a sound *architectural* argument (keep it). But it is a 2024 result.
- **PaperQA3** (Edison Scientific, late-2025/2026): "highest-performance multimodal deep-research agent," reads figures/tables across 150M papers/patents. Direct successor; the loop evolved (multimodal ingestion, CalVer releases Dec 2025 dropping back-compat).
- **Kosmos** moved from a single agentic loop to a **multi-agent system over a shared structured world model** (166 data-analysis agents + 36 literature agents, parallel, 1,500 papers/run, claimed 79.4% accuracy). This is architecturally *different* from PaperQA2's single loop — it's the "what superseded it" the operator asked about.
- New **evaluation** benchmarks the corpus didn't see: **PaperArena** (tool-augmented agentic reasoning, arXiv:2510.10909), **SciNetBench** (arXiv:2601.03260), open-source agentic hybrid RAG (arXiv:2508.05660). LitQA2 is no longer the only yardstick.

**Verdict:** the agentic-loop *constraint* (dynamic > fixed, relay mechanism) survives — but "PaperQA2 is SOTA" does not, and the relay-vs-shared-world-model question (single agentic loop vs. Kosmos-style multi-agent over a persistent structured store) is a **live architectural fork** caramel's relay mechanism should be benchmarked against.

---

## 4. Overclaims & Logic Gaps

1. **"No competitor combines all six mechanisms" → the six-way framing is convenient, not exhaustive.** The six were chosen to be exactly caramel's feature set, so "no one has all six" is near-tautological — it's the union of caramel's own design decisions. A fair test asks which *mechanisms* (not which bundle) are already solved elsewhere: cite-or-flag (GROUNDING.md), atomic-claim+provenance (nanopublications), contradiction representation (knowledge-provenance nanopubs, ContraCrow), status/traceability (Kosmos). The defensible claim is narrower: *"caramel is the first to apply this specific bundle to per-slice code-generation context with mechanical gate enforcement."* Round-2 must downgrade the language from "nobody has this" to "nobody has assembled this combination for build-time code grounding."

2. **"The moat is (2) status lifecycle + (3) excerpt hashes + (5) cite-or-flag."** Two of the three are **commodity or published**: excerpt hashes are a trivial mechanic (hash a span — no defensibility), and cite-or-flag is already demonstrated by GROUNDING.md (2026). Status lifecycle is the only genuinely under-served piece — and even it has analogs in nanopub retraction/versioning. The moat language over-reaches; the realistic defensible surface is **the per-slice dependency-closure routing of verified claims into code generation + mechanical gate**, which is more about *integration* than any single novel mechanism. The summary itself half-admits this (Implication 7 "None new") then re-inflates it to "moat" in §2.

3. **Convergence theater in CONCEPTS.md.** Every concept row has "Contested by: —" (nothing contests anything). For a project whose entire thesis is that *scientific knowledge is contested and contradiction detection is load-bearing*, a contradiction-free concept matrix is a **methodological red flag** — it means the researcher only sampled corroborating sources. The ContraCrow "2.34 contradictions/paper" finding is ironically undercut by a research corpus that found zero contradictions in its own sources. Real round-2 should actively seek *disconfirming* evidence (e.g., does per-slice context actually beat whole-doc context? SciCode's own "background descriptions may over-specify" limitation hints it might not).

4. **"v1 is a richer foundation" correction rests on operator assertion, not a source.** Fine as a decision, but it's tagged `provenance: user-example-specific` and `confidence: established` simultaneously — an operator self-report is not "established" evidence. Down-rank to `decision`/`asserted`.

5. **Single-instance failures generalized to "structurally real, not speculative."** The whole problem statement leans on **two** data points (SciCode aggregate + one PKGPT tobramycin run). PKGPT's own digest notes run-to-run non-determinism — the 149 L may not even reproduce. One non-deterministic anecdote is thin support for "structurally real." Needs breadth (more silent-failure instances across domains).

6. **"Abstract-only is disqualifying" / excerpt-hash gate presented as PaperQA2-derived.** PaperQA2 supports full-text ingestion, but the specific "excerpt_sha256 gates kind:evidence" mechanic is caramel's invention, not something PaperQA2 validates. Implication 2 slightly launders a design choice as an empirical finding.

7. **"Converged after Round 1 — no Round 2 needed."** Given the gaps above (entire 2026 competitive wave, the storage-representation question, stale model numbers), the convergence declaration is **premature**. The corpus converged because it stopped looking, not because the space was covered.

---

## 5. Prioritized Round-2 Research Agenda

Ordered by how much each would change the design. Items 1–3 are potentially thesis-altering.

1. **Re-baseline the core failure claim on 2026 models.** Pull the current SciCode leaderboard (Gemini 3.1 Pro ~58.9%, GPT-5.4, Claude latest). Then the decisive question: **does scientist-written / structured background still lift a ~58% frontier model, and are the residual ~40% failures still *silent-domain* failures or now ordinary bugs?** If background no longer lifts, or failures are no longer silent-domain, caramel's thesis needs re-grounding. Keep 4.6%/12.3% as the labeled 2024 baseline. *(Changes: the entire problem statement and Phase-0 decision rule.)*

2. **Characterize how SOTA actually STORES knowledge — feed FINDINGS-SPEC.** Three targets: (a) **Kosmos "structured world model"** — node/edge schema, how provenance attaches, how supporting vs. conflicting evidence is represented (read the Kosmos paper directly, FutureHouse/Edison, Nov 2025); (b) **PaperQA2 record model** — contextual-summary + `pqac` citation-key → passage, contrasted explicitly with atomic-typed-claim-per-file; (c) **Nanopublications** (assertion/provenance/pubinfo RDF graphs) + the **2025 knowledge-provenance extension** that tracks supporting+conflicting evidence, + the **23-ontology survey** (PMC12376154). Deliver a one-page "how others persist a verified claim + its contradictions" comparison, and an explicit, *informed* justification for FINDINGS-SPEC's markdown-frontmatter choice over RDF/nanopub. *(Changes: FINDINGS-SPEC schema — the project's most important artifact.)*

3. **Engage the 2026 grounding/correctness coding systems and restate the moat precisely.** Read **GROUNDING.md / epistemic-grounding** (arXiv:2604.21744) closely — it already does cite-or-flag + domain-constraint + versioned provenance for hard-domain code. Then **Tessl Spec Registry** (shared versioned domain specs), **Spec Kit Agents** (arXiv:2604.05278, context-grounding hooks). Produce an honest mechanism-by-mechanism matrix (which 2026 system has which of caramel's six, in what form) and rewrite RF-005's claim from "no competitor has all six" to a defensible "first to bundle X for per-slice build-time grounding." *(Changes: competitive positioning, RF-005, the "moat" framing in summary §2.)*

4. **Verify or retire the soft numbers.** Independently confirm against primary text (not secondary/gated): PKGPT expert **V2 = 13.2 L** (or replace with the paper's actual expert/reference value); the **p=0.015** referent for dynamic-vs-fixed (vs the p=0.014 depth ablation — likely a transplant); the **95%-recall-at-depth-20** claim; ContraDetect's 0.842/88%/7%. Fix author attribution (**SciCode = Minyang Tian et al.**, not Huang) and dates (**PKGPT & DomAgent = 2026**, not 2025) everywhere. *(Changes: citation integrity; cheap, do regardless.)*

5. **Broaden the silent-failure evidence base beyond 2 anecdotes.** Find additional documented silent-domain-failure cases (other SciCode subfields, other PK/clinical/financial/signal-processing instances, LLM-generated-code error studies 2025–2026). Confirm whether PKGPT's 149 L *reproduces* given its stated non-determinism. *(Changes: strength of the problem statement; de-risks a thesis resting on one non-deterministic run.)*

6. **Resolve the agentic-loop architecture fork.** Single agentic relay (caramel's current design, PaperQA2-style) vs. **Kosmos-style multi-agent over a persistent shared structured store**. Pull current eval benchmarks (PaperArena 2510.10909, SciNetBench 2601.03260, RAG-QA Arena science, hybrid-RAG 2508.05660) to see what 2026 research-agent architectures actually win on. *(Changes: Stage-01 research-engine architecture; possibly the relay mechanism.)*

7. **Adversarial / disconfirming pass (fix the convergence theater).** Actively seek evidence *against* the design: does per-slice context beat whole-document context (SciCode notes background "may over-specify")? Is excerpt-hash faithfulness-checking shown to help anywhere, or is it assumed? Populate the "Contested by" column in CONCEPTS.md with real entries; a contradiction-free corpus for a contradiction-centric thesis is not credible. *(Changes: confidence calibration across all findings.)*

8. **Clean up the low-confidence landscape facts.** Re-verify the **GSD repo** (`jellysquid3/gsd` looks wrong — likely fabricated URL), correct Superpowers star count (~150k not 174k), and re-scope the **Snyk ToxicSkills** finding (36% ecosystem-wide over ClawHub/skills.sh, *not* "36.8% of Superpowers skills"). *(Changes: credibility of domain.md §2; low design impact but easy wins.)*

---

_Bottom line: the numbers that survived verification (PaperQA2 85.2/66.0, SciCode 4.6/12.3, ContraCrow 2.34, PKGPT V2=149 L) are genuinely solid — the researcher's core reads were accurate. The failures are at the edges (dates, authors, one p-value, one URL) and, more seriously, in **scope**: the corpus stopped at mid-2024 FutureHouse/SciCode and declared convergence while a 2026 wave of grounding-for-code systems, a superseding research agent (Kosmos/PaperQA3), and a 20-year knowledge-representation literature (nanopublications) sat unexamined — precisely the three areas (competitors, storage format, agentic loop) that most shape FINDINGS-SPEC and the moat. Round-2 is warranted; "no Round 2 needed" should be reversed._
