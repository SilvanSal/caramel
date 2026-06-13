# Research Paper Digest: Spec Kit Agents — Context-Grounded Agentic Workflows

_ID: RP-spec-kit-agents-2026 · Digested: 2026-06-12 (Round 2) · Stage 01 (Domain Research)_

> Round-2 digest. Adjacent prior art to caramel's per-slice dependency-closure routing: grounds each SDD stage in *repository* evidence via hooks. Not a verified-domain-knowledge layer, but the closest published "ground each stage in evidence" mechanism.

## Citation
Taghavi, P., Bhavani, S. (2026). "Spec Kit Agents: Context-Grounded Agentic Workflows." arXiv:2604.05278. Submitted 2026-04-07. https://arxiv.org/abs/2604.05278
Accessed 2026-06-12 (abstract + HF paper page).

## Problem & motivation
In spec-driven development (SDD), AI coding agents are "context blind" in large evolving repos → hallucinated APIs and architectural violations. Spec Kit Agents adds phase-level grounding so each SDD stage is tied to repository evidence.

## Method / approach
- Multi-agent SDD pipeline (PM + developer roles) over the Spec Kit stages: **Specify → Plan → Tasks → Implement**.
- **Read-only context-grounding hooks** probe and ground each stage in **repository evidence** (what's actually in the codebase).
- **Validation hooks** check intermediate artifacts against the environment (tests, repo state).

## Key results
- 128 runs, 32 features, 5 repositories.
- Context-grounding hooks: **+0.15 on a 1-5 LLM-as-judge composite** (+3.0% of full score; Wilcoxon signed-rank, **p<0.05**), maintaining **99.7-100%** repo-level test compatibility.

## Relevance to caramel (the seam)
- **Adjacent to mechanism (4)** — per-slice/per-stage grounding in evidence. But the evidence is the **repository** (code that exists), NOT **verified domain claims about the physical world**. Spec Kit Agents would not catch tobramycin V2=149 L: the repo has no constraint saying 149 L is implausible.
- **Read-only grounding hooks** are an architectural pattern caramel can borrow for the Step-Researcher → knowledge.md surfacing (ground a slice in the findings closure, read-only, before coding).
- Confirms the 2026 field is converging on "ground each stage in evidence" — caramel's differentiator is *which* evidence (verified domain claims, routed by dependency closure) and the *cite-or-flag gate*, not the grounding idea itself.

## Architectural implications

| Implication | What it means for caramel | Confidence | Finding |
|---|---|---|---|
| Per-stage read-only grounding hooks are a validated pattern | Borrow for Step-Researcher → knowledge.md; ground slice in findings closure | established | RF-2026-06-12-009 |
| Repo-evidence grounding ≠ domain-claim grounding | Caramel's verified-claim layer is the increment over Spec Kit Agents | established | RF-2026-06-12-009 |

## Evidence quality
Solid small eval (128 runs, p<0.05), 2026 preprint, ~9 weeks old. Position is modest (+3% composite) — a grounding *improvement*, not a knowledge layer.

## Cross-references
- Related findings: RF-2026-06-12-009 (moat matrix), RF-2026-06-12-003 (per-slice routing).
