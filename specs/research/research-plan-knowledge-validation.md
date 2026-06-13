# Research Plan — Knowledge-Validation Science (Stage 01, deep round)

_Created 2026-06-13 · Status: **IN PROGRESS** · Resumable: yes (update the tracker in §6 as findings land)_

## 1. Why this round exists

caramel's entire moat and only un-delegatable build is the **verified-knowledge layer**. The Stage-01 corpus (8 papers, 15 findings) is deep on *landscape*, the *problem*, the *retrieval engine* (PaperQA2/Kosmos), and *storage* — but **thin on the actual science of validating a claim.** The verification mechanism currently collapses to `excerpt_sha256` (proves the quoted sentence *exists*, not that the claim *follows from it*) — the circularity hole the critic flagged. This round closes that gap so the layer is genuinely world-class.

## 2. The bar (calibrated ambition)

- **Excellent, not infinite.** Prioritize the highest-leverage papers; ~20–30 quality sources, not an exhaustive survey. We are not a funded think tank.
- **Free for every user** (constitution #8) — favor techniques runnable on BYOK/local models; flag anything that needs a paid/heavy dependency as optional.
- **Beat the field.** The target is to be **decisively better than any open-source agentic pipeline** (Superpowers, GSD, Spec Kit, OpenSpec) on knowledge validation — they have *no* validation layer, so the bar is "rigorously grounded," not "matching a competitor."

## 3. Success criteria (what "done" produces)

1. A hardened **verification mechanism** recommendation for FINDINGS-SPEC: replace/augment the excerpt-hash with a real **entailment/attribution faithfulness check** (does the claim follow from the cited passage?), specified concretely enough for the Architect.
2. Principled definitions for **atomicity** (what makes a claim atomic & independently checkable), **abstention/`assumption`** (calibration-grounded, not a flat rate), and **`contradicts`/contested** handling (beyond one ContraCrow number).
3. New `RF-2026-06-13-0XX` findings + paper digests, with `INDEX.md` and `CONCEPTS.md` updated.

## 4. Scope — five literatures (seeds, not limits)

1. **Atomic claim extraction & decontextualization** — FActScore, Claimify, SAFE, VeriScore, Factcheck-GPT, RARR, decontextualization. *Makes "one atomic claim per file" rigorous.*
2. **Attribution & faithfulness (the excerpt-hash fix)** — ALCE "Enabling LLMs to cite", AIS "Attributable to Identified Sources", AutoAIS, TRUE (NLI faithfulness), RAGAS faithfulness, citation-faithfulness, NLI/entailment-based attribution verification.
3. **Automated fact / scientific-claim verification** — FEVER, SciFact, MultiVerS/LongChecker, evidence-retrieval→verdict pipelines.
4. **Confidence calibration & selective prediction** — LLM confidence calibration, semantic entropy (Farquhar/Kuhn, Nature 2024), selective prediction/abstention, conformal prediction for LLMs.
5. **KB consistency, contradiction & belief revision** — truth maintenance, belief revision, provenance-aware update, contradiction detection beyond ContraCrow.

## 5. Method

- Opus research agent, following `jacquard/pipeline/01-research-domain.md` round conventions (WebSearch/WebFetch; full-text where possible; claim-level locators; honest "the literature doesn't say").
- Reads (don't duplicate): this plan, `input/FINDINGS-SPEC.md` (what to harden), existing `input/research-findings/INDEX.md` + `CONCEPTS.md`, constitution non-negotiables. Does NOT redo the landscape.
- Writes findings + digests **incrementally** (so partial progress survives a session limit), and updates the §6 tracker.
- Output: `input/research-findings/RF-2026-06-13-0XX.md`, `papers/RP-*.md`, updated `INDEX.md`/`CONCEPTS.md`, and a `verification-mechanism.md` recommendation under `specs/research/`.

## 6. Progress tracker (update as you go — this is the resume point)

| Literature | Status | Findings produced | Notes |
|---|---|---|---|
| 1. Atomic claim extraction | not started | — | |
| 2. Attribution / faithfulness | not started | — | **highest leverage** |
| 3. Fact / claim verification | not started | — | |
| 4. Calibration / selective prediction | not started | — | |
| 5. KB consistency / belief revision | not started | — | |
| **Synthesis: FINDINGS-SPEC verification hardening** | not started | — | the deliverable |

_If this session ends mid-round: resume by reading this plan + the tracker, then continue the first `not started`/`in progress` literature._
