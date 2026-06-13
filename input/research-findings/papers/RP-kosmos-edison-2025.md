# Research Paper Digest: Kosmos — An AI Scientist for Autonomous Discovery

_ID: RP-kosmos-edison-2025 · Digested: 2026-06-12 (Round 2) · Stage 01 (Domain Research)_

> Round-2 digest. The current reference design for "multi-agent over a shared structured store with per-claim traceability." Directly feeds the storage-format question (FINDINGS-SPEC) and the agentic-loop fork.

## Citation
FutureHouse / Edison Scientific (2025). "Kosmos: An AI Scientist for Autonomous Discovery." arXiv:2511.02824. https://arxiv.org/abs/2511.02824
Announced 2025-11-07 (FutureHouse spin-out Edison Scientific). Accessed 2026-06-12 (abstract + HTML body).

## Problem & motivation
PaperQA2-style single agentic loops do not sustain coherence across long, data-heavy investigations: context windows fill, and a single agent cannot both run extensive data analysis and exhaustively survey literature while keeping its conclusions mutually consistent. Kosmos asks whether a *shared structured world model* can let many parallel agents pursue one objective coherently over hundreds of rollouts.

## Method / approach — the architecture that matters for caramel

**Two agent families over one shared store:**
- A **data-analysis agent** family (writes/executes code in Jupyter notebooks) and a **literature-search agent** family (reads papers). Across a run: ~166 data-analysis rollouts, ~36 literature rollouts.
- They do **not** message each other directly. They coordinate by reading from and writing to a **structured world model**.

**The world model (the "structured store"):**
- At each cycle Kosmos executes up to ten literature/analysis tasks and then **updates the world model with summaries of the task outputs**. The world model is the carry-over state that survives across ~200 rollouts; individual agent contexts are disposable.
- The paper is explicit about *traceability* but deliberately thin on the *internal schema*: it does not state whether the store is a graph, a typed-record list, JSON, or a DB. The load-bearing, stated property is **per-statement provenance**, not a particular serialization.

**Per-claim traceability (the load-bearing design fact):**
- "Each statement and figure in the report cites either a publication found by the literature search agent or a Jupyter notebook created by the data analysis agent."
- "Every claim in a Kosmos scientific report [is] directly linked to the data analysis or source from which it originated."
- So the **atom** is a *report statement*, and its provenance is a pointer to **either a literature source or a specific code artifact (a notebook)**. This is a two-kind provenance model (literature vs. computed) — a close analog of caramel's `kind: evidence` (source-backed) vs. `kind: synthesis`/computed.

## Key results
- One run: ~**1,500 full-length papers** read, ~**42,000 lines of code** executed, up to **12 hours** wall-clock; users estimate ~6 months of human work.
- **Statement accuracy (independent scientists): 79.4%** overall — **85.5%** for data-analysis statements, **57.9%** for interpretation statements. (The interpretation/extrapolation tier is markedly less reliable — a caution for any "synthesis"-kind claim.)
- 7 reported discoveries in testing: 3 reproduced known results, 4 novel hypotheses (genetics, ageing, disease).

## Contradiction / uncertainty handling
**Not described.** The paper gives no explicit mechanism for representing conflicting evidence or uncertainty *inside* the world model. Traceability is per-statement; there is no stated `contradicts`-style edge or supporting-vs-conflicting evidence structure. This is a gap relative to nanopublication knowledge-provenance and relative to caramel's `contradicts` edge — i.e., Kosmos is a strong traceability reference but **not** a contradiction-representation reference.

## Architectural implications (from THIS paper)

| Implication | What it means for caramel | Confidence | Finding |
|---|---|---|---|
| Multi-agent-over-shared-store sustains coherence at a scale a single loop cannot | The relay loop is right at caramel's *scale*; the shared-store pattern is the upgrade path if research grows data-heavy. The world model is the analog of caramel's on-disk findings corpus | established | RF-2026-06-12-008, -011 |
| Two-kind provenance (literature OR computed-notebook) per statement | Validates `kind: evidence` (source-backed) vs computed/synthesis split; every claim must point at its origin | established | RF-2026-06-12-008 |
| Interpretation statements are far less accurate (57.9%) than data statements (85.5%) | `kind: synthesis` claims need *lower* default confidence and tighter review than `kind: evidence` — supports the synthesis-confidence ≤ min(parent) invariant | established | RF-2026-06-12-008 |
| No contradiction representation in the store | Caramel's `contradicts` edge is genuinely additive over the current SOTA store; do not assume Kosmos solved it | established | RF-2026-06-12-008 |

## Evidence quality
High provenance (FutureHouse/Edison, named team, arXiv Nov 2025), but the world-model *schema* is under-specified in the public paper — claims about its internal data model are necessarily inferential. The 79.4%/85.5%/57.9% accuracy split is the most reusable hard number.

## Cross-references
- Concepts (CONCEPTS.md): per-claim traceability, multi-agent-over-shared-store, knowledge storage model, synthesis-confidence.
- Related findings: RF-2026-06-12-008 (storage model), RF-2026-06-12-011 (agentic-loop fork).
