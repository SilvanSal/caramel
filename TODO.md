# Caramel TODO / Operating Map

_Purpose: one human-facing overview. Keep detailed acceptance criteria in the linked source
docs instead of duplicating them here._

## Current State

- **Active build:** knowledge-core Phase P1.
- **Current slice:** S03 - Tier-1 structural validators for evidence, entailment verdicts,
  verifiable/evidence routing, assumptions, and status inference.
- **Latest generated build status:** see `specs/knowledge-core/STATUS.md`.
- **Current strategic goal:** Base44-level speed and product clarity, but for a private
  warrant layer that makes hard-domain coding agents safer.

## ⛔ HUMAN GATE — read before anything else

**No further ablations, builds, or experiments until I (Silvan, the human) have personally read and
fully understood the testing logic in [`demo/TESTING-CARAMEL.md`](demo/TESTING-CARAMEL.md). This gate
applies to agents too: do not proceed past it without explicit human go-ahead.**

**The thing I must resolve for myself — "ablation was absolutely necessary, and now somehow it
isn't":** it is *not* deprecated, it is **sequenced**. The ablations were necessary and they did their
job. They showed that **C1 "knowledge helps" is trivially true**, and — by repeatedly collapsing onto
C1 or the curation trap — they **revealed that Caramel's distinctive claim (C3: produce + verify the
decisive facts from messy evidence) is not implemented yet** (`route.py` does closure over a hand-named
manifest; extraction is manual). You cannot know an ablation collapses here until you run it and watch
it collapse — the collapse *is* the finding. So another ablation right now is premature: it would only
re-prove C1 or spring the curation trap. **Ablation becomes necessary again — this time against
model+GraphRAG, on the verification seam — *after* the extraction + cite-or-flag front-end exists.**
Necessary → ran → told us what to build → resumes after the build. Nothing was wasted; the order is now
fixed. **Understand this fully before approving the next step.**

## What To Do Next

> **Before designing ANY Caramel experiment, read [`demo/TESTING-CARAMEL.md`](demo/TESTING-CARAMEL.md).**
> Hard lesson (2026-06-15): every test we ran proved either "knowledge helps" (already known) or
> sprang the "human curated the facts" trap. The decisive product claim — Caramel produces/selects the
> right facts from messy evidence — is **not yet implemented** (route.py does closure over a
> hand-named manifest; extraction is manual). **The next build that can actually prove or kill the
> value prop is the extraction + relevance-selection layer, not another benchmark arm.**

1. Finish P1 S03 without expanding scope into difficult-source extraction metadata.
2. Continue P1 slices S04-S07 until the local deterministic core is real.
3. After P1, build P2 routing/staleness, then P3 cite-or-flag.
4. Build the five-minute magic demo corpus:
   - one hard-domain trap
   - 3-5 local source excerpts
   - 3-8 atomic findings
   - wrong baseline implementation
   - corrected implementation
   - one test/invariant that fails on the wrong version
   - one difficult-source example that is escalated for human checking
5. Run the fixed MVP viability proof in `MVP-VIABILITY.md`.
6. If the proof passes, use `input/update_memo/memo_research.md` to design the staged ingestion layer.
7. Start the founder learning phase before broad pitching or architecture delegation.
8. Keep caramel private; publish proof and positioning only when the demo/benchmark evidence is sharp.

## Source-Of-Truth Map

| Need | Read this |
|---|---|
| **How to validly test whether Caramel works (and why most tests don't)** | **`demo/TESTING-CARAMEL.md`** |
| What is happening right now? | `specs/knowledge-core/STATUS.md` |
| Technical phase roadmap | `specs/knowledge-core/phase-plan.md` |
| Current P1 slice breakdown | `specs/knowledge-core/slice-plan.md` |
| Fixed MVP viability proof after P1-P3 | `MVP-VIABILITY.md` |
| Memo ingestion research plan | `input/update_memo/memo_research.md` |
| Product/startup shipping roadmap | `reports/startup-strategy.md#shipping-roadmap` |
| Founder learning phase | `reports/startup-strategy.md#founder-learning-phase` |
| Startup/IP/product strategy | `reports/startup-strategy.md` |
| Competitive landscape | `input/landscape-report.md` |
| Canonical operator decisions | `specs/current-decisions.md` |
| Knowledge-core requirements | `specs/knowledge-core/requirements.md` |
| Knowledge-core architecture | `specs/knowledge-core/design.md` |

## Document Roles

- `TODO.md` is the overview and next-action map.
- `STATUS.md` is a generated snapshot of build progress. Do not edit by hand.
- `phase-plan.md` says which user-visible phases exist.
- `slice-plan.md` says how the active phase is built.
- `MVP-VIABILITY.md` is the fixed proof checklist to run after P1-P3 before ingestion or product expansion.
- `startup-strategy.md` says why the product should exist, how fast to ship, what stays private,
  and what proof is needed to play with serious competitors.
- `landscape-report.md` tracks competitors and positioning risks.

## Near-Term Benchmark Targets

- P1 deterministic validation: 1000 findings under 2 seconds, zero network/LLM calls.
- P2 routing/propagation: 1000 findings under 1 second per route/propagate operation.
- P3 cite-or-flag: blocks uncited or dirty domain logic on declared critical surfaces.
- Demo benchmark: vanilla/prose/atomic/caramel comparison on one hard-domain trap.
  **Caveat (see `demo/TESTING-CARAMEL.md`): on a single-formula trap this only proves "knowledge
  helps" or springs the curation trap. A valid version needs a messy real corpus, an automated
  extract+route step, and a naive-RAG baseline — not a hand-authored packet.**
- Product benchmark later: SciCode or comparable hard-domain coding benchmark with saved audits.

## Founder Learning Topics

1. FINDINGS-SPEC: findings, sources, evidence, status, confidence, assumptions.
2. Evidence mechanics: excerpt hashes, locators, local material, parser limits, difficult files.
3. Entailment: why related text is weaker than source support.
4. Confidence derivation: why confidence is computed, not self-reported.
5. Routing: generative vs invariant route packets, eligibility, dirty/flagged claims.
6. Gates: `verified`, cite-or-flag, non-vacuity, stale-use prevention.
7. Benchmarks: vanilla/prose/atomic/caramel arms and silent-domain-error rate.
8. Product strategy: what is exposed, what stays private, and why the magic demo matters.

## Open Strategic Guardrails

- Do not turn caramel into generic GraphRAG, generic workflow, or generic memory.
- Do not expose the full ontology/routing/gating internals publicly now.
- Do not mistake human-check escalation for weakness; hard domains need honest uncertainty.
- Do not launch broadly before the five-minute magic demo and benchmark evidence are strong.
