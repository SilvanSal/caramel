# Hallucination Traps

_Project-scoped (Jacquard v2 / Caramel build). Seeded at Stage 01 from documented wrong-pattern/right-pattern pairs found during domain research. Appended by the Coder when a trap is confirmed during execution._

> **Purpose:** a short lookup of specific wrong-pattern → right-pattern pairs that LLMs (including you) reliably get wrong for this domain. Grep before writing code in an unfamiliar area.
>
> **What belongs here:** confirmed cases where the intuitive / memorised / widely-documented-but-wrong pattern produces silently broken code. Must be reproducible, not a one-off.

## Table

| Trap | Wrong pattern | Correct pattern | Source |
|---|---|---|---|
| PKGPT tobramycin V2 overestimation: two-compartment popPK peripheral volume | Accepting V2 = ~150 L for tobramycin as physiologically plausible (NONMEM converges, OFV valid) | Assert V2 ≤ 25 L for tobramycin; values > 50 L signal model misspecification regardless of OFV convergence | https://doi.org/10.3390/pharmaceutics18040501 (PKGPT, Pharmaceutics 2025) — V2 = 149 L vs. expert 13.2 L |
| SciCode Ising model phase transition temperature: wrong critical temperature | Using kT/J ≈ 2.0 or 3.0 as the critical temperature for 2D Ising model (appears in some textbook approximations) | kT/J ≈ 2.269 (exact Onsager solution); code that doesn't reproduce this is silently wrong even if Metropolis algorithm runs without error | https://arxiv.org/html/2407.13168v1 (SciCode, NeurIPS 2024) — benchmark test case verifies this exact value |
| PaperQA2 abstention misread: treating 21.9% abstention as "failure" | Interpreting "insufficient information" responses from research agents as errors to be eliminated (push to always answer) | 21.9% abstention rate enables 85.2% precision; suppressing abstention causes confident hallucinations. Design research stages to permit "the literature doesn't say." | https://arxiv.org/abs/2409.13740 (Skarlinski et al., 2024) — LitQA2 benchmark design intentionally includes unanswerable questions |
| ContraCrow confidence conflation: treating Likert ≥8 as "certain contradiction" | Auto-resolving contradictions when ContraCrow confidence is ≥8 (88% precision means 12% error rate) | Always route to human adjudication; ContraCrow-human agreement is 60.4% vs. human-human 75.5% — system is overconfident relative to expert agreement | https://arxiv.org/abs/2409.13740 (Skarlinski et al., 2024) — ContraCrow validation on 93 biology papers |

## Promotion rules

- A row earns its place only after a confirmed wrong → right swap. Theoretical traps do not belong here.
- If a trap in `error-registry.md` hits its 3rd recurrence, promote it to a row here.
- If a row here has not triggered a prevented-mistake in 6 months AND the underlying library/domain has changed, mark it `[stale: review]` and let the next Step-Researcher decide.

## Links

- Error registry: `specs/error-registry.md`
- Domain research: `specs/research/domain.md`
- Research findings: `input/research-findings/INDEX.md`
