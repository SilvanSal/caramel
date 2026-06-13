# Research Paper Digest: Entropy Alone is Insufficient for Safe Selective Prediction in LLMs

_ID: RP-entropy-insufficient-phillips-2026 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: abstract (verified metadata; full-text locators pending)._

## Citation (verified)
Phillips, Gustafsson, Wu, Thakur, Clifton (2026). "Entropy Alone is Insufficient for Safe Selective Prediction in LLMs." arXiv:2603.21172. https://arxiv.org/abs/2603.21172 · Accessed 2026-06-13.

## What it is
Studies abstention/selective prediction driven by uncertainty (token-/semantic-entropy). Finds entropy-only uncertainty has a **model-dependent failure mode** producing unreliable abstention, and proposes **combining entropy with a correctness probe**.

## Key finding (verified) — the binding caveat
**Uncertainty/entropy alone is not a safe trust signal.** A model can be confidently wrong (low entropy, incorrect) — precisely caramel's *silent residual*. Safe abstention needs a signal tied to **correctness/grounding**, not the model's own confidence.

## Relevance to caramel / FINDINGS-SPEC
- **Surface: confidence/abstention.** Directly justifies the operator's rule: **`confidence` must NOT be a model self-report.** It must derive from the **evidence record** (`confidence_basis`: entailment verdict, source integrity, evidence count, contradiction scan, parent floor, human signoff).
- **Delta row 4** (`confidence_basis`). This paper is independent literature confirming the core thesis: trust source-entailment, not model confidence.

## Tier / cost
Schema-now (`confidence_basis` fields); optional conformal/probe calibration deferred. Free/local.

→ Feeds **RF-2026-06-13-018** (evidence-based confidence & abstention).
