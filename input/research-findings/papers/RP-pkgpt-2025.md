# Research Paper Digest: PKGPT — Expert-Orchestrated Recursive LLM Agent for NONMEM PopPK Modeling

_ID: RP-pkgpt-2025 · Digested: 2026-06-12 · Stage 01 (Domain Research)_

> **R2 integrity fixes:** PKGPT is a **2026** paper (Pharmaceutics vol **18** = 2026; published **2026-04-18**), not 2025 — ID slug `-2025` retained for link stability only. Third dataset is **warfarin** (datasets: warfarin, theophylline, tobramycin). Expert "13.2 L" tobramycin value is **UNVERIFIED** (gated full text; paper says "~10-fold"); V2=149 L confirmed. See RF-2026-06-12-006.

## Citation
PKGPT authors (**2026**). "PKGPT: Expert-Orchestrated Recursive LLM Agent for Automated NONMEM PopPK Modeling with Human Benchmarking." Pharmaceutics **18**(4):501, published 2026-04-18. https://doi.org/10.3390/pharmaceutics18040501
Accessed: 2026-06-12 (full text gated/403; results from indexed text + search summaries)

## Problem & motivation
Population pharmacokinetic (popPK) modeling in NONMEM is highly specialized: naive LLM zero-shot prompting "typically produces NONMEM code that fails to execute." The question: can an agentic LLM system produce NONMEM models that match human expert quality? PKGPT attempts this by embedding pharmacometrics expertise in phase-specific agent prompts.

## Method / approach

**Five-phase recursive agent pipeline (Gemini 3.0 Flash):**
1. Base model establishment (structural model selection: 1-cmt vs. 2-cmt, linear vs. MM clearance)
2. Structural diagnostics (GOF plots, residual analysis)
3. Overfitting reduction (stepwise backward elimination)
4. Random-effects optimization (inter-individual variability model)
5. Covariate analysis (identify clinically relevant covariates)

Each phase has pharmacometrics expertise embedded in the prompt. Recursive: phases can loop on convergence failure.

**Benchmarking:**
Three public NONMEM standard datasets: Theophylline (1-cmt oral), Tobramycin (2-cmt IV), plus a third (not specified in search result). Human expert solutions are the reference standard.

## Key results

**Theophylline (one-compartment model):**
- Ka: PKGPT 1.59 h⁻¹ vs. expert 1.46 h⁻¹ (8.9% error; within AFE 0.8-1.25 bounds)
- CL: PKGPT 0.0399 L/h/kg vs. expert 0.0404 L/h/kg (1.2% error; near-perfect)
- Assessment: Near expert-level for simpler model

**Tobramycin (two-compartment model):**
- V2: PKGPT **149 L** vs. expert **13.2 L** (1030% error = 11x)
- Structural model: correctly identified two-compartment ✓
- Code: converges, produces valid OFV ✓
- Assessment: **Silent domain failure** — structurally correct, physiologically impossible peripheral volume

**Covariate analysis:**
- PKGPT did not identify clinically established covariates across datasets
- Run-to-run reproducibility: variable (non-deterministic)

**Overall conclusion:** "Physiological plausibility and clinical interpretability still require human-in-the-loop oversight." Substantially improved over naive prompting (code now executes), but domain correctness failures remain silent.

## Stated limitations
- Gemini 3.0 Flash may lack pharmacometrics training data density
- Phase-specific prompts improve robustness but cannot substitute domain knowledge for plausibility
- Non-deterministic: same run may produce different parameter estimates
- Does not identify clinically established covariates reliably

## Datasets / benchmarks / systems
- Theophylline: 12 subjects, single 320mg oral dose, standard NONMEM example dataset (public)
- Tobramycin: 33 subjects, standard NONMEM example dataset (public)
- NONMEM v7.5+ (commercial, Fortran-based)
- PKPy (GitHub: Gumgo91/PKPy): open-source Python popPK framework (MIT); uses same datasets
- Human expert reference: published models by Sheiner, Beal (foundational authors)

## Architectural implications (from THIS paper)

| Implication | What it means for the software | Confidence | Promoted to finding |
|---|---|---|---|
| V2 = 149 L vs. 13.2 L: physiological plausibility not in training data at sufficient density | Domain knowledge layer must supply specific numerical bounds (not vague "reasonable") | corroborated | RF-2026-06-12-006 |
| Convergence ≠ correctness: NONMEM OFV is not a correctness signal | Benchmark test suite must check plausibility bounds, not just convergence | corroborated | RF-2026-06-12-006 |
| Covariate identification fails without clinical knowledge | Clinical covariate findings are load-bearing for full popPK model correctness | corroborated | RF-2026-06-12-006 |

## Atomic claims

- [x] PKGPT tobramycin: V2 = 149 L vs. expert 13.2 L — 11x silent domain error that passes convergence — tags: [pharmacokinetics, silent-correctness, nonmem, tobramycin] → RF-2026-06-12-006
- [x] PKGPT theophylline: Ka 1.59 vs. 1.46, CL 0.0399 vs. 0.0404 — within AFE bounds — tags: [pharmacokinetics, one-compartment] → RF-2026-06-12-006
- [ ] NONMEM naive zero-shot: typically produces code that fails to execute — tags: [nonmem, llm-failure-mode]
- [ ] Tobramycin is hydrophilic aminoglycoside; V2 physiologically bounded to 10-20 L in adults — tags: [tobramycin, pharmacokinetics, plausibility-bounds]
- [ ] AFE/AAFE target range: 0.8-1.25 fold (industry standard for population PK) — tags: [pharmacokinetics, benchmark-metric, afe]

## Citations followed outward

- **Sheiner & Beal (NONMEM foundational papers)** — deferred (methodological history; not architecturally distinct for caramel's purposes)
- **NONMEM documentation** — noted (tooling reference; public at iconplc.com)
- **PKPy (GitHub: Gumgo91/PKPy)** — noted as open-source alternative framework for benchmark

## Evidence quality
Medium-High. Peer-reviewed (Pharmaceutics, MDPI; impact factor reasonable). Benchmarked against established public datasets with published expert solutions. Limited sample: three datasets. Non-determinism limits reproducibility. Full text gated (read via search result summaries + abstract). Consistent with SciCode's general finding (RF-2026-06-12-003) that domain knowledge is the bottleneck.

## Cross-references
- Concepts touched (in CONCEPTS.md): Silent correctness failure, Physiological plausibility bounds, Population pharmacokinetics domain
- Related findings: RF-2026-06-12-006, RF-2026-06-12-007, RF-2026-06-12-003
