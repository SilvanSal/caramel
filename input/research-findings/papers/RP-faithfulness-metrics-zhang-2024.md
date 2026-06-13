# Research Paper Digest: A Comparative Analysis of Faithfulness Metrics and Humans in Citation Evaluation

_ID: RP-faithfulness-metrics-zhang-2024 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: abstract + findings (verified metadata; full-text locators pending)._

## Citation (verified)
Zhang, Aliannejadi, Pei, Yuan, Jia-Hong Huang, Kanoulas (2024). "A Comparative Analysis of Faithfulness Metrics and Humans in Citation Evaluation." arXiv:2408.12398. LLM4Eval @ SIGIR 2024. https://arxiv.org/abs/2408.12398 · Accessed 2026-06-13.

## What it is
A head-to-head comparison of automatic faithfulness/attribution metrics (including NLI-based) against human judgement in citation evaluation, across fine-grained support levels (full / partial / no support).

## Key finding (verified)
**No single metric consistently excels**, and the top-performing metrics **struggle specifically to distinguish *partial* support from full or no support.** Fine-grained citation faithfulness is genuinely hard for current automatic methods.

## Relevance to caramel / FINDINGS-SPEC
- **Surface: passage→claim.** Directly justifies caramel's design choice: the entailment judge is a **proposer, not a silent autogate** — and the `partial` verdict must be a **first-class** outcome (route to split/refine or keep `draft`), because that is exactly where automatic metrics are weakest.
- **Delta row 1.** Argues for human adjudication on the `partial`/contested boundary; the deterministic excerpt-hash stays as the cheap floor.

## Tier / cost
LLM-judge-now (proposer) + human-adjudication on partial/contested. Free/local-runnable.

→ Feeds **RF-2026-06-13-016** (passage→claim entailment); the "partial is hard" caveat.
