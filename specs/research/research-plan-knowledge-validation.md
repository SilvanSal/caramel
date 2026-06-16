# Research Plan — Knowledge-Validation Science (Stage 01, deep round)

> 🗄 **ARCHIVED (2026-06-16).** Stage-01 deep-round plan; executed. Outcomes are in RF-2026-06-13-016…021 and [verification-mechanism.md](verification-mechanism.md). Kept for history.

_Created 2026-06-13 · Status: **IN PROGRESS** · Resumable: yes (update the tracker in §6 as findings land)_

## 0. Research agent brief

Run this round in Claude Code / an Opus research agent so the agent can read the repo context directly and write incremental findings as it goes.

Before web research, read the canonical project context:

- `input/FINDINGS-SPEC.md` — v0.1 baseline schema under revision; harden toward v0.2.
- `specs/current-decisions.md` — canonical operator decisions; wins over older artifacts.
- `input/caramel.md` — project thesis, knowledge ontology, and build-time context-compiler mechanism.
- `specs/knowledge-core/concept.md` — canonical knowledge-core concept and problem model.
- `specs/knowledge-core/conception-decisions.md` — operator-resolved architecture decisions.
- `input/research-findings/INDEX.md` and `input/research-findings/CONCEPTS.md` — existing Stage-01 research; do not duplicate.
- `specs/constitution.md` — non-negotiables, especially free/BYOK/local-friendly constraints and anti-ontology-maximalism.

First produce a short context check before searching: summarize caramel's moat and schema in 8-10 bullets. If the summary drifts into generic RAG/fact-checking instead of knowledge-code routing, cite-or-flag, and build-time claim grounding, stop and re-read the context files.

This is not a general fact-checking, RAG, or citation-literature review. The output must harden the project's **knowledge-code ontology** and FINDINGS-SPEC schema/architecture:

- finding/source/decision/assumption/artifact/trap node model
- `supported_by` / `derived_from` / `contradicts` / `implements` / `supersedes` / `constrains` edges
- one atomic claim per file
- evidence vs synthesis vs decision vs assumption vs convention provenance kinds
- generative claims that ground code
- invariant/constraint claims that ground tests
- `implemented_by` as the claim-to-code link
- explicit bidirectional edge semantics: `implemented_by` is finding -> artifact/code, while `implements` is artifact/code -> finding
- cite-or-flag gate: code must cite a verified claim or surface an assumption
- per-slice routing via dependency closure
- status lifecycle: `draft -> verified -> disputed -> superseded/retired`

Research target: harden the verification mechanism so excerpt hashes are replaced or augmented with real entailment / attribution / faithfulness checks: does the claim actually follow from the cited passage, do synthesis parents justify the derived claim, and does code/test behavior actually honor the cited claim?

For every useful source, answer:

- What concrete FINDINGS-SPEC v0.2 field, rule, status, validator, edge, or gate behavior should change?
- Does it affect passage->claim, claim->claim, claim->code, or claim->test validation?
- Is it schema-now, deterministic-validator-now, LLM-judge-later, or human-adjudication-only?
- What failure mode does it prevent?
- What is the cost/complexity, and can it run free/BYOK/local-friendly?

Required synthesis deliverable: a **FINDINGS-SPEC v0.2 delta table**:

`current field/rule -> problem -> evidence from literature -> proposed schema/rule -> deferred engine behavior -> failure mode prevented`

First-run write scope:

- Write `specs/research/verification-mechanism.md`.
- Include a source table and FINDINGS-SPEC v0.2 delta table inside that artifact.
- Update this plan's §6 tracker.
- Do not yet write full `RF-*` findings, paper digests, `INDEX.md`, or `CONCEPTS.md`; those are integrated after the synthesis is reviewed.

## 1. Why this round exists

caramel's entire moat and only un-delegatable build is the **verified-knowledge layer**. The Stage-01 corpus (8 papers, 15 findings) is deep on *landscape*, the *problem*, the *retrieval engine* (PaperQA2/Kosmos), and *storage* — but **thin on the actual science of validating a claim.** The verification mechanism currently collapses to `excerpt_sha256` (proves the quoted sentence *exists*, not that the claim *follows from it*) — the circularity hole the critic flagged. This round closes that gap so the layer is genuinely world-class.

## 2. The bar (calibrated ambition)

- **Excellent, not infinite.** Check roughly **35–50 candidate sources** and deeply use **~20–30 high-quality sources**, not an exhaustive survey. Every included source must inform a concrete schema/rule/gate decision or be clearly marked as foundation/background.
- **Depth over breadth.** For each of the five literatures, aim for **3–5 strong sources** where available, with a bias toward recent empirical/system/evaluation work. A thin but decisive source is better than a broad pile of vaguely related RAG papers.
- **Freshness where it matters.** Primary window: **Dec 2025–Jun 2026**. Fallback: **Jun 2025–Jun 2026** if a subtopic is sparse. Pre-Jun-2025 work is allowed only for foundational definitions, benchmark origins, or necessary baselines, and must be labeled as such.
- **Free for every user** (constitution #8) — favor techniques runnable on BYOK/local models; flag anything that needs a paid/heavy dependency as optional.
- **Beat the field.** The target is to be **decisively better than any open-source agentic pipeline** (Superpowers, GSD, Spec Kit, OpenSpec) on knowledge validation — they have *no* validation layer, so the bar is "rigorously grounded," not "matching a competitor."

## 3. Success criteria (what "done" produces)

1. A hardened **verification mechanism** recommendation for FINDINGS-SPEC: replace/augment the excerpt-hash with a real **entailment/attribution faithfulness check** (does the claim follow from the cited passage?), specified concretely enough for the Architect.
2. Principled definitions for **atomicity** (what makes a claim atomic & independently checkable), **abstention/`assumption`** (calibration-grounded, not a flat rate), and **`contradicts`/contested** handling (beyond one ContraCrow number).
3. A **FINDINGS-SPEC v0.2 delta table**: current field/rule -> problem -> evidence -> proposed schema/rule -> deferred engine behavior -> failure mode prevented.
4. Explicit coverage of **passage->claim**, **claim->claim/synthesis**, **claim->code (`implemented_by`)**, and **invariant/constraint claim->test** validation. Passage faithfulness alone is insufficient for the knowledge-code moat.
5. New `RF-2026-06-13-0XX` findings + paper digests, with `INDEX.md` and `CONCEPTS.md` updated.

## 4. Scope — five literatures (seeds, not limits)

1. **Atomic claim extraction & decontextualization** — FActScore, Claimify, SAFE, VeriScore, Factcheck-GPT, RARR, decontextualization. *Makes "one atomic claim per file" rigorous.*
2. **Attribution & faithfulness (the excerpt-hash fix)** — ALCE "Enabling LLMs to cite", AIS "Attributable to Identified Sources", AutoAIS, TRUE (NLI faithfulness), RAGAS faithfulness, citation-faithfulness, NLI/entailment-based attribution verification.
3. **Automated fact / scientific-claim verification** — FEVER, SciFact, MultiVerS/LongChecker, evidence-retrieval→verdict pipelines.
4. **Confidence calibration & selective prediction** — LLM confidence calibration, semantic entropy (Farquhar/Kuhn, Nature 2024), selective prediction/abstention, conformal prediction for LLMs.
5. **KB consistency, contradiction & belief revision** — truth maintenance, belief revision, provenance-aware update, contradiction detection beyond ContraCrow.

## 5. Method

- Opus research agent, following `jacquard/pipeline/01-research-domain.md` round conventions (WebSearch/WebFetch; full-text where possible; claim-level locators; honest "the literature doesn't say").
- Reads (don't duplicate): this plan, `input/FINDINGS-SPEC.md` (what to harden), existing `input/research-findings/INDEX.md` + `CONCEPTS.md`, constitution non-negotiables. Does NOT redo the landscape.
- First output: `specs/research/verification-mechanism.md`, containing the source table, FINDINGS-SPEC v0.2 delta table, and recommended verification mechanism.
- After review/acceptance, integrate durable findings as `input/research-findings/RF-2026-06-13-0XX.md`, `papers/RP-*.md`, and updates to `INDEX.md`/`CONCEPTS.md`.

## 6. Progress tracker (update as you go — this is the resume point)

| Literature | Status | Sources (in verification-mechanism.md) | Notes |
|---|---|---|---|
| 1. Atomic claim extraction | **synthesized** | S5–S9 (FActScore, SAFE, VeriScore, Molecular Facts, Claimify/VeriFact) | atomicity + decontextualization + verifiable/unverifiable rules |
| 2. Attribution / faithfulness | **synthesized** | S1–S4 (AIS, AutoAIS/TRUE, faithfulness-vs-humans, VeriCite) | **the excerpt-hash fix = entailment verdict**; NLI high-precision/low-recall → judge+human |
| 3. Fact / claim verification | **synthesized** | S10–S11 (SciFact/-Open, SciClaims, Matter-of-Fact, ClimateCheck'26) | retrieval→sentence-select→entailment; `NEI`→assumption |
| 4. Calibration / selective prediction | **synthesized** | S12–S15 (semantic entropy, **Entropy-Insufficient**, SConU/conformal, UQ survey) | confidence from structured evidence record, not model self-confidence or entropy alone |
| 5. KB consistency / belief revision | **synthesized** | S16–S19 (JTMS/reason-maintenance, rational belief revision, KG+human-in-loop, contradiction-graph) | grounds dirty-propagation as a JTMS; agent-proposes/human-adjudicates |
| (+) claim→code / invariant→test | **synthesized** | S20–S21 (VeriEquivBench, CLEVER, VERINA) | indirect but useful evidence: spec/code links can be vacuous; v1 should record honor/non-vacuity checks and mini-evaluate hard gates |
| **Synthesis: FINDINGS-SPEC v0.2 delta** | **DONE (first-run)** | `specs/research/verification-mechanism.md` | 21 sources, 9-row delta table, 3-tier mechanism |

**First-run write scope COMPLETE** (2026-06-13): `verification-mechanism.md` written, then operator-refined.

**INTEGRATION COMPLETE** (2026-06-13, after operator review/refinement): per §7 of verification-mechanism.md —
- **9 paper digests** written (metadata verified via arXiv fetch; section-locator depth flagged where full-text not read): RP-ais-attribution-rashkin-2021, RP-faithfulness-metrics-zhang-2024, RP-vericite-qian-2025, RP-molecular-facts-gunjal-2024, RP-scifact-wadden-2020, RP-entropy-insufficient-phillips-2026, RP-truth-maintenance-doyle-1979, RP-veriequivbench-zeng-2025, RP-verifiable-codegen-clever-verina-2025.
- **6 cluster findings** written: RF-2026-06-13-016 (passage→claim entailment), -017 (atomicity/decontext/verifiable), -018 (evidence-based confidence), -019 (derivation entailment), -020 (JTMS + contradiction lifecycle), -021 (claim→code/invariant→test non-vacuity).
- **INDEX.md + CONCEPTS.md** updated (21 findings total; 6 new verification concepts).

_Round complete. Next: the Architect (Stage 04) consumes `verification-mechanism.md` §4 delta table to harden FINDINGS-SPEC v0.2._
