# Research Paper Digest: Molecular Facts — Desiderata for Decontextualization in LLM Fact Verification

_ID: RP-molecular-facts-gunjal-2024 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: abstract + thesis (verified metadata; full-text locators pending)._

## Citation (verified)
Gunjal, Durrett (2024). "Molecular Facts: Desiderata for Decontextualization in LLM Fact Verification." arXiv:2406.20079. Findings of EMNLP 2024. https://arxiv.org/abs/2406.20079 · Accessed 2026-06-13.

## What it is
Studies how to decompose text into checkable facts. Argues that **fully atomic** facts are *not* the ideal unit: a good unit balances **decontextuality** (stands alone intelligibly) and **minimality** (carries only the context needed). They call this a "molecular fact."

## Key finding (verified)
Over-decontextualization adds errors; under-decontextualization leaves ambiguous claims. The right granularity is **atomic + minimally self-contained** — one checkable proposition carrying its necessary qualifiers (population, unit, scope), no more.

## Relevance to caramel / FINDINGS-SPEC
- **Surface: claim definition (atomicity).** Directly grounds caramel's "one atomic claim per file" — but corrects it: a `claim` must be **decontextualized with required qualifiers**, not maximally split. This is exactly the operator's Tier-1 rule (one checkable predicate + required qualifiers; flag bare conjunctions).
- **Delta row 2** (atomicity/decontextualization/`verifiable`). Prevents both multi-claim files (break routing) and context-stripped claims that can't be entailment-checked.

## Tier / cost
Deterministic validator (atomicity heuristics) + optional LLM-judge for decontextualization quality. Free/local.

→ Feeds **RF-2026-06-13-017** (atomicity / decontextualization / verifiability).
