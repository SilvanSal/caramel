# Research Paper Digest: VeriCite — Towards Reliable Citations in RAG via Rigorous Verification

_ID: RP-vericite-qian-2025 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: abstract (verified metadata; full-text locators pending)._

## Citation (verified)
Qian, Fan, Guo, Zhang, Chen, Yin, Cheng (2025). "VeriCite: Towards Reliable Citations in Retrieval-Augmented Generation via Rigorous Verification." arXiv:2510.11394. SIGIR-AP 2025. https://arxiv.org/abs/2510.11394 · Accessed 2026-06-13.

## What it is
A recent (2025) system for producing reliable citations in RAG via a **three-stage** process: **claim verification → evidence selection → answer refinement**, raising citation quality while preserving answer accuracy.

## Key finding (verified)
Rigorous, staged verification of supporting evidence (verify the claim against candidate evidence, select the supporting span, then refine) yields higher-quality citations than post-hoc citation. Confirms the **verification-before-finalize** ordering on recent (2025) systems.

## Relevance to caramel / FINDINGS-SPEC
- **Surface: passage→claim.** A current, system-level instance of caramel's "verification-first, post-hoc citation is vacuous" agreement (AG-5). The 3 stages map to caramel's locate-passage → entailment-judge → write-finding flow.
- **Delta row 1.** Evidence that the entailment-verdict approach is live SOTA, not just a 2023 idea.

## Tier / cost
LLM-judge-now; free/BYOK/local-runnable.

→ Feeds **RF-2026-06-13-016** (passage→claim entailment).
