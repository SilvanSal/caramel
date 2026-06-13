# Research Paper Digest: SciCode — A Research Coding Benchmark Curated by Scientists

_ID: RP-scicode-huang-2024 · Digested: 2026-06-12 · Stage 01 (Domain Research)_

> **R2 integrity fix:** lead author is **Minyang Tian et al.** (30 authors), NOT "Huang." The ID slug `-huang-` is retained only for link stability; cite the paper as **Tian et al. (2024)**. The 4.6%/12.3% numbers are the **2024 baseline**; 2026 SOTA is ~56-60% — see RF-2026-06-12-011.

## Citation
Tian et al. (2024). "SciCode: A Research Coding Benchmark Curated by Scientists." arXiv:2407.13168. NeurIPS 2024 Datasets & Benchmarks Track. https://arxiv.org/abs/2407.13168
(Note: o1-preview reached 7.7% in the most realistic setting; Claude 3.5-Sonnet 4.6%. All models benefit from scientist-written background.)
Website: https://scicode-bench.github.io/
Accessed: 2026-06-12. Full HTML version read: https://arxiv.org/html/2407.13168v1

## Problem & motivation
Standard code generation benchmarks (HumanEval, MBPP) test algorithmic coding skills but not domain knowledge integration. A model can achieve high scores by pattern-matching known programming tasks while failing completely on problems requiring specific scientific knowledge. SciCode addresses this gap: it tests LLMs on real scientific research problems where domain knowledge is load-bearing, not peripheral. The central question: can LLMs serve as research coding assistants for scientists?

## Method / approach

**Benchmark construction (scientist-curated):**
- 80 main problems across 16 scientific subfields (physics, chemistry, biology, materials science, mathematics)
- Each main problem decomposed into 338 subproblems (average ~4-5 subproblems per main problem)
- Designed by practicing scientists from the relevant fields
- Each problem requires: (1) knowledge recall, (2) multi-step reasoning, (3) code synthesis — all integrated

**Evaluation modes:**
1. **Subproblem with gold solutions:** Each subproblem solved independently, using gold (human-authored) solutions for preceding subproblems — tests isolated problem-solving ability
2. **Main problem end-to-end:** All subproblems solved sequentially using model-generated solutions from prior steps — tests error accumulation in realistic deployment
3. **With vs. without background:** Optional scientist-written background descriptions provided (tests how well models use domain context)

**Test case design:**
Test cases authored by scientists to catch *silent incorrectness*, not just syntax errors:
- Reproduce results published in academic papers (Ising model phase transition at kT/J ≈ 2.269)
- Match analytical solutions from theoretical models (surface plasmon modes)
- Verify conservation laws (energy, momentum)
- Check physically meaningful ranges (not just "runs without error")

**Scientific subfields (hard examples):**
- Condensed matter: Haldane model (Chern numbers, U(1) gauge, discretized Brillouin zone)
- Statistical mechanics: 2D Ising model (Metropolis, exact Onsager solution at kT/J = 2.269)
- Chemistry: DFT (SCF convergence, Kohn-Sham equations)
- Particle physics: PMNS matrix (neutrino oscillation parameterization)
- Biophysics: Optical tweezers (microscopic thermodynamics)

## Key results

**Main problem performance (most realistic, gold-standard-required subproblems):**
| Model | Pass@1 (no bg) | Pass@1 (with bg) |
|---|---|---|
| Claude 3.5-Sonnet | **4.6%** | **12.3%** |
| GPT-4o | ~1.5% | ~10% |
| Claude 3-Opus | ~1.5% | — |
| Llama-3-70B | 0% | — |
| Mixtral | 0% | — |

**Subproblem performance (Claude 3.5-Sonnet, no background):**
- Isolated subproblem pass@1: 26.0%
- Main problem pass@1: 4.6%
- Gap: 5.7x — error accumulation across 4-5 subproblems explains this (0.26^4.5 ≈ 3.6%, close to 4.6%)

**Background knowledge effect:**
- All models benefit substantially from scientist-written background (Claude: 4.6% → 12.3% = +7.7pp absolute, +167% relative)
- Conclusion: "Knowledge deficits, not just coding ability, drive failures"
- Even with background, best model achieves only 12.3% — domain reasoning required beyond what brief context provides

**Error accumulation:**
Llama-3-70B and Mixtral solve some subproblems correctly but fail every main problem (cascading failure). Shows that partial correctness is insufficient for correctness-critical domain software.

## Stated limitations
- Test cases are static (cannot dynamically test all possible failure modes)
- Benchmark covers known problems (models may have seen some in training data)
- Domain diversity limited to 16 subfields (though these represent the hardest categories)
- Background descriptions written by scientists may over-specify (in practice, models won't have this quality of context unless a system provides it)

## Datasets / benchmarks / systems
- 80 main problems, 338 subproblems (public: GitHub scicode-bench/SciCode)
- Scientist-annotated gold solutions with test cases (public)
- Background knowledge descriptions by scientist annotators (public)
- Evaluated: Claude 3.5-Sonnet, Claude 3-Opus, GPT-4o, Llama-3-70B, Mixtral, others

## Architectural implications (from THIS paper)

| Implication | What it means for the software | Confidence | Promoted to finding |
|---|---|---|---|
| 4.6% base → 12.3% with background: knowledge is the bottleneck | Domain knowledge in context = caramel's thesis; atomic findings serve as the "background" but per-slice | established | RF-2026-06-12-003 |
| Silent incorrectness requires domain-specific test cases | Deferred benchmark must use domain-specific assertions (known results), not just compile/run | established | RF-2026-06-12-003 |
| Error accumulation: 26% subproblem → 4.6% main | Routing must be per-slice; a wrong finding in slice 3 propagates through all downstream | established | RF-2026-06-12-003 |
| All models benefit from explicit knowledge context | Confirms context-compiler thesis empirically | established | RF-2026-06-12-003 |

## Atomic claims

- [x] Claude 3.5-Sonnet: 4.6% pass@1 on SciCode main problems, no background — tags: [benchmark, silent-correctness, domain-knowledge] → RF-2026-06-12-003
- [x] Providing scientist-written background: 4.6% → 12.3% (+167% relative) — tags: [knowledge-context, domain-knowledge] → RF-2026-06-12-003
- [x] Domain knowledge deficits, not coding skill, drive failures (all models benefit from background) — tags: [domain-knowledge, failure-mode] → RF-2026-06-12-003
- [x] Silent incorrectness: code runs but produces wrong physical result (requires domain-specific test cases) — tags: [silent-correctness, testing] → RF-2026-06-12-003
- [ ] 2D Ising model: exact solution at kT/J ≈ 2.269 — standard SciCode test case — tags: [ising-model, phase-transition, scientific-computing]
- [ ] Error accumulation: 26% subproblem accuracy → 4.6% main accuracy (5.7x gap) — tags: [error-accumulation, cascading-failure]
- [ ] Haldane model requires: U(1) gauge fields, Berry phase, Chern number — tags: [condensed-matter, quantum-computing, domain-knowledge]

## Citations followed outward

- **HumanEval benchmark** — followed (foundational coding benchmark; confirmed SciCode is categorically different from existing benchmarks) → noted, no separate finding needed
- **MBPP benchmark** — deferred (same conclusion as HumanEval; not architecturally distinct)
- **Physics Reasoner (knowledge-augmented physics QA)** — deferred (same theme but narrower scope; SciCode covers it more broadly)
- **Grobid / PDF parsing tools** — not referenced in this paper

## Evidence quality
High. NeurIPS 2024 Datasets & Benchmarks Track (peer-reviewed). Curated by practicing scientists from the domains. Test cases validated against known physical/chemical results. Multiple model families tested. Generalization validated across 16 subfields. Known limitation: static benchmark (cannot cover all failure modes).

## Cross-references
- Concepts touched (in CONCEPTS.md): Silent correctness failure, Domain knowledge bottleneck, Domain-specific test case design
- Related findings: RF-2026-06-12-003, RF-2026-06-12-006, RF-2026-06-12-007
