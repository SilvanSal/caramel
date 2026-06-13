# Research Paper Digest: Fact or Fiction — Verifying Scientific Claims (SciFact)

_ID: RP-scifact-wadden-2020 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: abstract + pipeline (verified metadata; full-text locators pending)._

## Citation (verified)
Wadden, Lin, Lo, Wang, van Zuylen, Cohan, Hajishirzi (2020). "Fact or Fiction: Verifying Scientific Claims." arXiv:2004.14974. EMNLP 2020. https://arxiv.org/abs/2004.14974 · Accessed 2026-06-13.
(Cluster: SciFact-Open, arXiv:2210.13777, extends the evidence corpus to ~500K abstracts.)

## What it is
The SciFact task + dataset (1.4K expert-written biomedical claims with evidence abstracts). The reference pipeline: **abstract retrieval → rationale (sentence) selection → label**, where the label is **SUPPORT / REFUTE / NOINFO (NEI)**.

## Key finding (verified)
Scientific claim verification decomposes into retrieval + sentence-selection + **textual entailment**, and **NEI ("not enough info") is a first-class verdict** — a verified system must be able to say "the evidence is insufficient," not force SUPPORT/REFUTE.

## Relevance to caramel / FINDINGS-SPEC
- **Surfaces: passage→claim** (the entailment label) **and abstention.** The SUPPORT/REFUTE/NEI structure maps onto caramel's `support|partial|neutral|contradict`; **NEI ⇒ keep `draft` / evidence-gap**, not silently `verified`.
- **Delta rows 1 & 3** (entailment verdict; `neutral`/NEI handling). Grounds the rule that retrieval failure must NOT become a confident claim.

## Tier / cost
LLM-judge / local NLI (entailment label). Free/local.

→ Feeds **RF-2026-06-13-016** (entailment) and **RF-2026-06-13-018** (abstention).
