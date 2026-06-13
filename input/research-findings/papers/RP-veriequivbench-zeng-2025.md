# Research Paper Digest: VeriEquivBench — Equivalence Score for Ground-Truth-Free Evaluation of Formally Verifiable Code

_ID: RP-veriequivbench-zeng-2025 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: abstract (verified metadata; full-text locators pending). **Indirect evidence** — formal-methods setting, not Python LLM-judging._

## Citation (verified)
Zeng, Che, Xuhan Huang, Ye, Xu, Yuan, Fu (2025). "VeriEquivBench: An Equivalence Score for Ground-Truth-Free Evaluation of Formally Verifiable Code." arXiv:2510.06296. https://arxiv.org/abs/2510.06296 · Accessed 2026-06-13.

## What it is
A benchmark (2,389 algorithmic problems) and an **equivalence score** measuring mutual equivalence between generated code and its specification, checked by a formal verifier (Dafny-class), **without** a ground-truth reference.

## Key finding (verified)
Generating formally verifiable code is "a profound challenge" for SOTA LLMs. Crucially: **passing verification does not guarantee specification quality** — a model can satisfy a *trivial or flawed* spec. The fix is bidirectional **code⟺spec equivalence**.

## Relevance to caramel / FINDINGS-SPEC
- **Surface: claim→code & invariant→test.** This is the **formal-methods analog of the excerpt-hash hole**: an `implemented_by` edge (or a passing invariant test) can be *vacuous* the same way a trivial spec is. Motivates a **non-vacuity** requirement and a claim↔code **honor** check.
- **Delta rows 6 & 7.** BUT honestly: caramel targets ordinary Python with no Dafny/Lean verifier, so this is **indirect** evidence — it justifies the *concern* (vacuity), not a transferable mechanism. caramel's claim→code check is **review-assist in v1**, not a formal gate.

## Tier / cost
Indirect. Non-vacuity/mutation check = deterministic (free); honor-verdict = LLM-judge mini-eval (deferred). Formal verifier path is **not** free/general → out of scope.

→ Feeds **RF-2026-06-13-021** (claim→code & invariant→test non-vacuity), tagged indirect.
