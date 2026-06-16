# Research Round R1 — Domain Research: Jacquard v2 (Caramel)

> 🗄 **ARCHIVED (2026-06-16).** Round log. Durable content lives in `input/research-findings/` (RF-*) and [domain.md](domain.md). Kept for history.

_Round: 1 of N · Date: 2026-06-12 · Researcher: Domain-Researcher (inline relay mode)_

**What this round covered:**
- Deep study of Jacquard v1 vs. all named competitors — characterizing the seam precisely
- Full reading of PaperQA2 / ContraCrow (FutureHouse) including engineering blog and GitHub
- SciCode NeurIPS 2024 benchmark — scientific computing failure modes
- PKGPT pharmacokinetics LLM benchmark — tobramycin silent correctness failure
- DomAgent, GraphRAG, Graphify — closest prior art to caramel's routing mechanism
- Benchmark domain candidate research per Directive 3

**Findings to confirm (operator: please verify these are correct before I go deeper):**

- **F1.** PaperQA2's agentic loop achieves superhuman scientific QA (85.2% precision, 66.0% accuracy vs. human 64.3%/63.1%) primarily through dynamic tool ordering and LLM-based reranking (RCS), not through embedding quality. The embedding model choice becomes secondary when RCS is applied at depth ≥20 chunks. *(Source: arXiv:2409.13740)*

- **F2.** ContraCrow finds 2.34 contradictions per paper in random biology papers (70% expert-validated), with 88% precision at confidence threshold ≥8 on an 11-point Likert scale. System-human agreement (60.4%) is lower than human-human agreement (75.5%) — confirming no auto-resolution. *(Source: same)*

- **F3.** SciCode shows Claude 3.5-Sonnet solves only 4.6% of main scientific coding problems without background context; 12.3% with scientist-written background. Conclusion: domain knowledge deficits drive failure, not coding skill gaps. *(Source: arXiv:2407.13168, NeurIPS 2024)*

- **F4.** PKGPT produces V2 = 149 L vs. expert 13.2 L for tobramycin — code converges in NONMEM, produces a valid OFV, but is physiologically implausible by 11x. This is the prototypical silent correctness failure. *(Source: Pharmaceutics 2025, doi:10.3390/pharmaceutics18040501)*

- **F5.** No surveyed system (DomAgent, GraphRAG, Graphify, Superpowers, GSD, Spec Kit, OpenSpec, PaperQA2) combines all six components of caramel's verified knowledge layer: (1) atomic claim-per-file, (2) status lifecycle, (3) excerpt hashes, (4) routing closure, (5) cite-or-flag, (6) contradiction detection. DomAgent is closest on (1) and (4) but missing (2), (3), (5), (6).

---

## Open Questions — Round 1

_Please answer A/B/C/D or provide free text. Blank = deferred. The researcher will go deeper on your answers in Round 2 (if needed)._

---

### Q-R1-A: Benchmark domain selection — Population Pharmacokinetics (NONMEM/Python)

The research found PKGPT's tobramycin example (V2 = 149 L vs. 13.2 L) is a concrete case of the silent correctness failure pattern caramel exists to fix. Population pharmacokinetics (popPK) meets all three benchmark criteria: deep domain reasoning required, measurable objective ground truth (AFE/AAFE bounds + physiological plausibility), and sufficient public data (Theophylline and Tobramycin NONMEM datasets; open-source PKPy Python framework).

**The blocker:** Arm (c) of the benchmark requires a human to author FINDINGS-SPEC-quality atomic findings specifying the domain claims needed for a correct popPK model (structural model selection rules, physiological plausibility bounds per drug class, NONMEM ADVAN/TRANS parameter constraints). This requires NONMEM expertise.

**Question:** Do you have sufficient population pharmacokinetics / NONMEM expertise to author arm (c) findings for the benchmark?

A. **Yes — full NONMEM expertise.** I can author findings for structural model selection (1-cmt vs. 2-cmt), physiological plausibility bounds, and covariate identification.
B. **Yes — Python-based PK only (PKPy framework, not NONMEM).** I can author findings for a Python popPK implementation; NONMEM syntax constraints would require research.
C. **Partial — I know PK concepts but not NONMEM specifics.** Research would be needed to author NONMEM-specific findings; some domain knowledge available.
D. **No — different domain.** I don't have PK/NONMEM background; this domain should be replaced.

**Answer:** **C (partial — operator doesn't know it yet but can learn).** popPK kept as the *second / stretch* hard domain via the **PKPy Python framework** (NONMEM dropped — proprietary syntax = too much learning cost). Final inclusion confirmed at benchmark-planning time. Orchestrator decision (operator delegated: "you decide for now").

---

### Q-R1-B: Benchmark domain selection — Scientific Numerical Computing (SciCode subfield)

SciCode (NeurIPS 2024) benchmarks LLMs on 16 scientific subfields. The benchmark provides: public test harness (GitHub: scicode-bench/SciCode), scientist-written background knowledge descriptions (usable as FINDINGS-SPEC source material), and gold solutions. Candidate benchmark tasks for caramel:

- **Ising model (statistical mechanics):** 2D Ising model simulation; exact solution at kT/J ≈ 2.269; Metropolis algorithm. Tractable, well-documented, known exact result for test case.
- **Haldane model (condensed matter):** Chern numbers on hexagonal lattice; U(1) gauge fields; Berry phase. Harder to author findings for (more specialized).
- **DFT self-consistent field (chemistry):** Kohn-Sham equations; SCF convergence; mixing parameters. Requires chemistry domain knowledge.

**Question:** Which SciCode domain is tractable for you to author arm (c) findings? (Pick the hardest one you're confident in.)

A. **2D Ising model / Metropolis algorithm.** I can author findings for: Metropolis acceptance criterion, boundary condition choice, correct phase transition temperature (kT/J ≈ 2.269), and magnetization measurement.
B. **Haldane model / topological insulators.** I can author findings for: hexagonal lattice vectors, Chern number calculation, Brillouin zone discretization, U(1) gauge transformation.
C. **DFT / density functional theory.** I can author findings for: Kohn-Sham equations, SCF convergence criteria, exchange-correlation functional choice, basis set selection.
D. **None of these — different subfield preferred.** Which subfield? _______
E. **SciCode subdomain is not tractable for me; use a different benchmark domain entirely.** What instead? _______

**Answer:** **A — 2D Ising / Metropolis.** Chosen as the *primary* hard domain: SciCode ships a full public test harness + gold solutions + scientist-written background (ready arm-(c) source material), and the exact answer kT/J ≈ 2.269 makes correctness unambiguous. Lowest learning curve + lowest infra cost. Orchestrator decision (operator delegated; will learn the statistical-mechanics needed).

---

### Q-R1-C: Benchmark structure — one domain deeply vs. two domains spread

The benchmark (deferred from Phase 0) uses real operator tasks (IfcOracle, Nemos) plus ~2 hard public domains. Q2's answer specified "two hard domains" to test whether the mechanism generalizes across domain boundaries.

**Question:** Given Q-R1-A and Q-R1-B answers, should the benchmark use:

A. **Both domains (popPK + SciCode subfield)** — 2 tasks each across two different hard domains; best generalizability signal.
B. **One domain, 3-5 tasks** — deeper within one domain the operator knows well; more controlled experiment; Q2 option A.
C. **Swap one domain** — if popPK or SciCode isn't tractable, replace with a different domain. Which? _______
D. **Defer domain selection** — resolve in a later stage once Phase 1 is built and benchmark planning has dedicated time.

**Answer:** **A provisionally (both), final lock deferred.** Primary = SciCode-Ising (confirmed tractable); second = popPK via PKPy (stretch). Final domain set + task count locked at benchmark-planning time (benchmark is deferred, not a gate). Operator may later drop popPK and run Ising-only.

---

### Q-R1-D: FINDINGS-SPEC adjudication queue schema

ContraCrow's design (and caramel's Level-3 contradiction detection, Appendix B) requires that contradiction detection agents propose edges with `status: draft` for human adjudication. FINDINGS-SPEC already has `contradicts: []` as an edge type. The question is how to represent the draft/pending state of a proposed contradiction:

**Question:** For the `contradicts` edge in a FINDINGS-SPEC finding, how should the adjudication queue state be represented?

A. **Inline on the `contradicts` edge:** `contradicts: [{id: F-XXX, status: draft, proposed_by: agent-name}]` — the draft status lives in the finding's frontmatter; gate validator enforces that `draft` contradictions surface to the human before the finding advances to `verified`.
B. **Separate adjudication queue file** (e.g., `knowledge/decisions/ADJUDICATION-QUEUE.md`) — contradictions proposed by agents are written there with `status: pending`; the gate validator blocks advancement if the queue is non-empty for relevant findings.
C. **Use existing `decision` node type** (a new `D-*.md` decision file is created for each proposed contradiction; the finding's frontmatter only links `decision_ref`). Most schema-consistent with FINDINGS-SPEC v0.1.
D. **Defer this design decision to Stage 04 (Architect)** — the schema question is architectural; the research has characterized the requirement but not the mechanism.

**Answer:** **A** — inline draft status on the `contradicts` edge (`status: draft, proposed_by`); the gate surfaces draft contradictions before a finding advances to `verified`. Draft-edge support lands in the Phase-1 schema even though the LLM judge agents are Phase 2 — avoids a Phase-2 schema migration; consistent with Q10=B ("bake the contract in").

---

### Q-R1-E: Phase 1 research capabilities — confirm scope or revise

Q9 was answered provisionally as **B**: capabilities 1-4 (agentic iterative retrieval, full-text ingestion, citation-graph traversal, citations-before-synthesis) in Phase 1; capabilities 5-9 deferred to Phase 2. The research has confirmed that PaperQA2's primary accuracy gains come from exactly capabilities 1-4, and that capability 5 (contradiction detection) requires LLM judge agents (ContraCrow-level infrastructure).

However, capability 4 requires clarification: "citations assembled before synthesis" in PaperQA2's framework means the RCS summaries are assembled *before* the final answer is generated — the agent cannot add citations post-hoc. In caramel's terms: `supported_by` must be populated before the `claim:` is written, using the RCS-pattern (LLM evaluate passage relevance/faithfulness first).

**Question:** Does this elaboration of capability 4 change your Phase 1 scope decision?

A. **No change — Q9=B stands.** Capabilities 1-4 in Phase 1, including the RCS pattern for `supported_by` validation. This is the right scope. ← **SELECTED**
B. **Narrow Phase 1 scope** — drop capability 3 (citation-graph traversal) from Phase 1; basic retrieval + full-text ingestion + citations-before-synthesis is sufficient for Phase 1; traversal in Phase 2. This is Q9 option C.
C. **Expand Phase 1 scope** — add capability 5 (contradiction detection, manual version using `contradicts` edges without LLM agents). Human-authored `contradicts` edges in Phase 1; LLM agents in Phase 2.
D. **No change needed — but clarify:** the RCS pattern for Phase 1 should be a simplified version (LLM evaluate the top passage, not full k=20 reranking). Elaborate: _______

**Answer:** **A** — Q9=B stands. Capabilities 1–4 in Phase 1, including the RCS pattern (an LLM evaluates a passage's relevance/faithfulness before it is accepted into `supported_by`). Research confirmed these four are PaperQA2's actual accuracy drivers.

---

### Q-R1-F: Jacquard v1 knowledge handling — confirm characterization

The research has characterized v1's knowledge handling as:
- Findings written by Domain-Researcher and Step-Researcher, accumulated in `input/research-findings/`
- No claim-level locators (no `supported_by.locator` or `excerpt_sha256`)
- No `contradicts` edge tracking
- No status lifecycle (draft/verified/disputed) on findings
- Step-Researcher grep-based surfacing (manual, not computed dependency closure)
- `knowledge.md` is per-slice research notes (not a typed finding format)
- No cite-or-flag enforcement at code review

**Question:** Is this characterization accurate? Is there anything v1 does for knowledge handling that's different or that caramel v2 should keep exactly?

A. **Accurate — v1 has no verified knowledge layer, just structured research notes.** v2 must build the layer from scratch.
B. **Mostly accurate — but v1 does [something I want to carry forward].** What? _______
C. **Not accurate — v1 actually has [capability I missed].** Describe: _______

**Answer:** **B — mostly accurate, with a correction.** v1 already has a status field (`active/superseded/retracted/pending-review`), confidence levels, provenance tags, source chains, and a maintained INDEX — richer than "just notes." v1 genuinely lacks (and v2 adds): claim-level locators + excerpt hashes, `contradicts` edges, *computed* dependency-closure routing (v1 is grep-based), and cite-or-flag enforced at code review. **Direction (operator):** build v2's knowledge layer fresh (no code fork, per Q3) but design FINDINGS-SPEC as an *evolution* of v1's findings schema — keep v1's strengths, add the six missing mechanisms; v1's research→findings preprocessing is studied and improved, not discarded.

---

### Q-R1-G: Excerpt hashes — strictness for Phase 1

FINDINGS-SPEC v0.1 includes `excerpt_sha256` in `supported_by`. The research confirms this is load-bearing: without it, the faithfulness check ("does the source actually say this?") is a judgment call, not a mechanical gate.

However, generating excerpt hashes requires: fetch full text → locate specific passage at the `locator` → hash the passage → write the hash. This is non-trivial for the research agent — especially if sources are PDFs (Grobid-level parsing required for section-based locators).

**Question:** Should `excerpt_sha256` be required (gating `kind: evidence` acceptance) in Phase 1, or optional (present when feasible, not gating)?

A. **Required in Phase 1 — strict.** If we can't hash the excerpt, the claim can't be `kind: evidence`. It must be `type: assumption` until a hash is present. This is the correct bar for a faithfulness-checkable layer.
B. **Optional in Phase 1, required in Phase 2.** Phase 1 builds the schema plumbing; Phase 2 enforces the hash requirement when the research engine is fully implemented. This avoids blocking Phase 1 on PDF parsing infrastructure.
C. **Required for online/arXiv sources (HTML parseable); optional for paywalled PDFs (Grobid required).** A pragmatic split based on source accessibility.
D. **Skip excerpt hashes entirely — the locator (section + table reference) is sufficient for a human to verify.** Trade mechanical faithfulness check for simpler implementation.

**Answer:** **C** — `excerpt_sha256` required for parseable web/arXiv (HTML) sources (gates `kind: evidence` acceptance), optional for paywalled PDFs (Grobid-level parsing is not a Phase-1 blocker). Keeps the faithfulness gate real where it's cheap. (B = optional-everywhere is the fallback.)

---

_When you've answered the above, the orchestrator will record your answers here and re-dispatch the Domain-Researcher for Round 2 (or forward to the research-summary gate if understanding is sufficient after your answers)._

_Round-1 answers recorded: 2026-06-12 by orchestrator (operator confirmed "okay, perfect"). Understanding judged sufficient — converge to research-summary, no Round 2 needed._
