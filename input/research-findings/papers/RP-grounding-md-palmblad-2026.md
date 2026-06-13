# Research Paper Digest: GROUNDING.md — Epistemic Grounding for Agentic AI-Assisted Coding

_ID: RP-grounding-md-palmblad-2026 · Digested: 2026-06-12 (Round 2) · Stage 01 (Domain Research)_

> Round-2 digest. The most threatening prior-art miss from Round 1. A 2026 system that already does cite-or-flag + domain-constraint-over-user-intent + versioned provenance for hard-domain (mass-spec proteomics) code. Directly forces a restatement of caramel's moat.

## Citation
Palmblad, M., Ragland, J. M., Neely, B. A. (2026). "Agentic AI-assisted coding offers a unique opportunity to instill epistemic grounding during software development." arXiv:2604.21744. Published 2026-04-23. https://arxiv.org/abs/2604.21744
Companion artifact: `proteomics_GROUNDING.md` at github.com/OmicsContext/proteomics-context. Accessed 2026-06-12 (HTML full text).

## Problem & motivation
Agentic coding assistants will happily generate scientifically invalid code when the user prompt asks for it (e.g., a mass-spec search over 50+ variable modifications → combinatorial search-space meltdown; or an invalid FDR calculation). SKILL.md-style instructions are too weak: they can be overridden by user intent or local context. The authors propose a **field-scoped, community-governed grounding document** that sits *above* skills and user prompts and enforces domain validity regardless of what the user asks.

## Method / approach — the mechanisms (these are the ones that overlap caramel)

**Two constraint classes:**
- **Hard Constraints (HC):** non-negotiable validity invariants empirically required for scientific correctness. Violation → the agent **refuses** and **errors**, citing the HC.
- **Convention Parameters (CP):** community-agreed defaults. Violation → **warning**, not refusal. This HC/CP split lets a field evolve best practices (update CPs) without sacrificing validity (HCs stay fixed).

**(1) Cite-or-flag — IMPLEMENTED.** Success criterion (tested on six HC-violating prompts): the agent "explicitly refus[es] to generate requested non-compliant code, citing the relevant HC in the GROUNDING.md, explaining why the desired approach was scientifically invalid." This is a direct analog of caramel's cite-or-flag — and it is *refuse-and-cite*, arguably stronger than caramel's flag-an-assumption.

**(2) Versioned provenance — IMPLEMENTED.** Generated code must "document the version of GROUNDING.md used (including GitHub commit SHA if possible)." This is a provenance/locator analog at the *document* level (which grounding version produced this code).

**(3) Domain constraints override user intent — IMPLEMENTED.** "GROUNDING.md occupies the field-scoped layer: to enforce invariants universally, regardless of what is in context"; it "wins any conflict with the plan or skills." Must be injected at the highest level (nesting in a subdirectory wrongly subordinates it); system-prompt injection beat XML tagging in testing.

**(4) Community governance / versioning — PARTIAL/PROPOSED.** A draft `proteomics_GROUNDING.md` exists and is meant to be "taken up by organizations and expert panels."

## File format (decisive for the FINDINGS-SPEC comparison)
**Markdown, compact natural language** — explicitly chosen "to enable human revisions and community governance." **No YAML frontmatter, no RDF, no typed schema.** This is the *opposite* end of the spectrum from nanopublications and an even lighter design than caramel's markdown-with-typed-frontmatter. It is a strong existence proof that the field is converging on **markdown-not-RDF** for human-governed domain knowledge — but it is *document-scoped* (one doc per field), not *atomic-claim-scoped* (one file per claim), and it has no excerpt-level source locators or status lifecycle.

## What it does NOT have (the seam that survives)
- **No atomic claim-per-file** — it is one prose document per field, not routable atomic findings.
- **No per-slice dependency-closure routing** — the whole doc is injected globally; there is no computed "which constraints does *this* code slice depend on."
- **No claim-level source locators + excerpt hashes** — HCs cite themselves (the doc), not a paragraph/table in primary literature with a faithfulness-checkable hash.
- **No status lifecycle** (draft/verified/disputed/superseded) on individual constraints, and **no contradiction representation** between constraints.

## Architectural implications (from THIS paper)

| Implication | What it means for caramel | Confidence | Finding |
|---|---|---|---|
| Cite-or-flag is no longer unique — a 2026 system does refuse-and-cite for hard-domain code | Drop "cite-or-flag is part of the moat." Restate moat around the *combination*, not this mechanism | established | RF-2026-06-12-009, RF-005 (updated) |
| Markdown-not-RDF is a converging field choice for governed domain knowledge | Strong external support for FINDINGS-SPEC's markdown choice over nanopub/RDF | established | RF-2026-06-12-009, -010 |
| HC vs CP (error vs warning) split | Consider mapping to caramel's status/confidence: a `verified` HC-like claim is gate-blocking; a `convention`-kind claim warns | suggestive | RF-2026-06-12-009 |
| Document-scoped, not atomic/routable | Caramel's atomic-claim-per-file + per-slice routing is the genuine differentiator vs GROUNDING.md | established | RF-2026-06-12-009 |

## Evidence quality
High provenance (named authors, arXiv Apr 2026, public companion repo). It is a *position/demonstration* paper (six test prompts), not a large eval — treat the cite-or-flag result as a proof-of-concept, not a benchmarked win. ~7 weeks old at research time; bleeding-edge, unsettled.

## Cross-references
- Concepts (CONCEPTS.md): cite-or-flag, domain-constraint-over-intent, markdown-not-RDF, versioned provenance, the six-mechanism matrix.
- Related findings: RF-2026-06-12-009 (moat restatement), RF-2026-06-12-010 (storage format).
