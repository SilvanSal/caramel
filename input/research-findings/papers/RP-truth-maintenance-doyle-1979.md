# Research Paper Digest: Truth-Maintenance Systems (JTMS) — foundational

_ID: RP-truth-maintenance-doyle-1979 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: **foundational concept** (classic CS, cited from established knowledge; labeled background per plan §2)._

## Citation
Doyle, J. (1979). "A Truth Maintenance System." *Artificial Intelligence* 12(3): 231–272.
Related: de Kleer, J. (1986). "An Assumption-Based TMS (ATMS)." *Artificial Intelligence* 28(2). See also Wikipedia: *Reason maintenance*.
_(Foundational definitions, not recent literature — included to ground caramel's propagation in established theory, per plan §2's "foundational only" allowance.)_

## What it is
A **justification-based truth-maintenance system (JTMS)** records, for each belief, the **justifications** (supporting beliefs) it rests on. When a belief is retracted or contradicted, the TMS **propagates** the change: any belief whose justifications no longer hold is marked OUT (invalidated). It maintains KB consistency under revision without recomputing everything.

## Key concept (relevance to caramel)
This is **exactly caramel's dirty-propagation**, named and formalized: `supported_by`/`derived_from`/`implements`/`constrains` edges are **justifications**; `disputed`/`superseded`/`integrity:red`/confirmed-`contradicts` is a **retraction** that deterministically marks transitive dependents **dirty**. caramel's Level-2 NetworkX propagation IS a JTMS over the findings graph.

## Relevance to FINDINGS-SPEC
- **Surface: claim→claim / lifecycle.** Frames the status lifecycle + propagation rules as a JTMS — gives the deterministic engine a principled name and correctness criterion (no belief stays `verified` if a justification is retracted).
- **Delta rows 8 & 9** (`contradicts` lifecycle; `verified` checklist). Belief revision (AGM / model-editing, see RP cluster S17) governs `supersedes`: revise when the new belief is more reliable.

## Tier / cost
Deterministic, Level-2, **free/offline** (NetworkX traversal). No model needed.

→ Feeds **RF-2026-06-13-020** (contradiction lifecycle / JTMS dirty-propagation).
