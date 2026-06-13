# Research Paper Digest: Verifiable Code Generation — CLEVER & VERINA

_ID: RP-verifiable-codegen-clever-verina-2025 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: abstracts (verified metadata; full-text locators pending). **Indirect evidence** — Lean formal-methods setting._

## Citations (verified)
- Thakur, Lee, Tsoukalas, Sistla, Zhao, Zetzsche, Durrett, Yue, Chaudhuri (2025). "CLEVER: A Curated Benchmark for Formally Verified Code Generation." arXiv:2505.13938. https://arxiv.org/abs/2505.13938
- Ye, Yan, He, Kasriel, Yang, Song (2025). "VERINA: Benchmarking Verifiable Code Generation." arXiv:2505.23135. https://arxiv.org/abs/2505.23135
Accessed 2026-06-13.

## What they are
Two 2025 benchmarks for **verifiable code generation** in Lean. **CLEVER**: two-stage — (1) generate a spec that matches a held-out ground-truth spec, (2) generate a Lean implementation that *provably* satisfies it; both proven by Lean's type checker. **VERINA**: evaluates **code, specification, and proof** quality **separately** across 189 Lean tasks.

## Key finding (verified)
Code↔spec correctness and **spec quality are distinct axes** that must be evaluated separately — a passing proof against a weak spec proves little. Reinforces VeriEquivBench's "trivial spec" lesson.

## Relevance to caramel / FINDINGS-SPEC
- **Surface: claim→code & invariant→test.** Confirms the structural point: caramel must separate "is there an `implemented_by` edge?" from "does the code **honor** the cited claim?" and must guard against **vacuous** invariant tests.
- **Honest scope:** Lean/formal — **indirect** for caramel's Python/LLM-judge setting. Justifies the concern + the separate `honor_verdict` field, not a formal mechanism.

## Tier / cost
Indirect. Honor-verdict = LLM-judge (deferred, needs a mini-eval); non-vacuity = deterministic mutation check (free where feasible). Formal verification path out of scope (not free/general).

→ Feeds **RF-2026-06-13-021** (claim→code & invariant→test non-vacuity), tagged indirect.
