# MVP Viability Proof

_Purpose: the fixed proof checklist for practical customer-traction benchmarks. As of 2026-06-16,
the active proof target is construction invoice checking against private contract documents._

> **2026-07-04 override (`specs/current-decisions.md` §0):** this checklist is **no longer the
> gating step**. Watertight benchmark experiments are deferred — the priority is making a real
> project work end-to-end first. This document becomes the *later scientific validation* plan,
> kept intact for when benchmarking returns. Audit-trail criteria (§7) are promoted: audit is
> now a first-class product pillar, not a byproduct.

## 2026-06-16 Practical Priority Override

Manual Phase 0 science-demo work is retired as the active priority. The next MVP proof should use
construction contracts, invoices, amendments, schedules of values, change orders, and payment terms.

The benchmark question is:

> Given the same construction invoice-checking task, does an agent using Caramel make fewer
> unsupported or contract-wrong decisions than a vanilla/prose/RAG-style agent, while producing a
> clearer audit trail?

SciCode may return later as a technical credibility benchmark. It is not the immediate product proof.

## Position

The MVP is viable only if Caramel proves it is a warrant engine, not just a knowledge schema.

The proof must show that verified claims, routing, staleness handling, and cite-or-flag change the behavior of a coding task in a hard domain. A passing validator is necessary, but not enough. A pretty graph is useful, but not enough. The question is:

> Given the same hard-domain task and roughly the same coding agent, does Caramel prevent, expose, or make reviewable a domain-wrong implementation that would otherwise look plausible?

## When To Run This

Run this immediately after the P1-P3 core is complete:

1. P1: schema, deterministic validation, confidence derivation, hash floor, non-vacuity, `gate verify`.
2. P2: dependency-closure routing and stale/dirty propagation.
3. P3: cite-or-flag over declared domain-critical code.

Do not wait for P4 semantic judges. P4 may make authoring easier, but the MVP viability proof should first validate the deterministic core.

## Hard Pass Criteria

The MVP must satisfy all hard criteria before the project shifts into ingestion expansion or product broadening.

### 1. Deterministic Core Is Trustworthy

Pass conditions:

- All P1-P3 tests and golden cases pass from a clean checkout.
- Tier-1 and Tier-2 paths make zero LLM calls and zero network calls.
- `validate` on 1000 synthetic findings stays under the current performance budget.
- `route` and `propagate` on 1000 synthetic findings stay under the current performance budget.
- A finding with broken local evidence is not routable.
- A finding with unlicensed confidence is rejected.
- A confirmed contradiction or dirty support blocks eligibility/routing where intended.

Why this matters:

If the deterministic core is soft, every later layer will launder uncertainty into theater.

### 2. One Practical Contract Trap Is Demonstrated End-To-End

Pass conditions:

- There is one concrete construction invoice-checking trap where the wrong decision looks plausible.
- The trap has local source excerpts with locators and hashes from contracts, invoices, amendments,
  schedules of values, change orders, or payment terms.
- The trap has atomic findings for the decisive contract rules.
- At least one finding is generative and at least one is invariant/constraint.
- There is a wrong baseline decision or checker output.
- There is a corrected decision or checker output.
- At least one invoice-checking assertion fails on the wrong output and passes on the corrected output.
- At least one difficult or ambiguous source case is surfaced as `review_required` rather than green-washed.

Why this matters:

The first proof should be vivid to a buyer. One prevented overbilling, underbilling, stale-clause use,
or unsupported invoice approval is more valuable than a large abstract corpus.

### 3. Same-Agent Before/After Demo Works

Pass conditions:

- Same task, same repo slice, same or comparable coding agent.
- Without Caramel, the agent either produces or accepts plausible domain-wrong logic.
- With Caramel, the agent receives a routed packet of eligible claims and assumptions.
- The generated code/tests cite or implement the relevant findings, or the gate flags the missing citation.
- The final audit explains which claim, source, invariant, or assumption prevented or exposed the error.
- The demo can be explained in under five minutes once prepared.

Why this matters:

This is the product's magic moment. If this is not clear, more infrastructure will not save the story.

### 4. Baseline Comparison Is Run, Even If Small

Minimum arms:

1. Vanilla agent: task plus repo only.
2. Prose/RAG-style context: task plus strong unstructured retrieved contract context or summary.
3. Atomic findings only: findings given as context, no gate.
4. Caramel route + gate: routed eligible claims, assumptions, invariants/tests, cite-or-flag.

Minimum pass conditions:

- Caramel route + gate reduces unsupported or contract-wrong invoice decisions versus vanilla.
- Caramel route + gate is at least visibly more reviewable than prose.
- If atomic findings do not beat prose on correctness in the tiny test, the next step is not more infrastructure; it is diagnosis.
- Results are recorded with the exact task, model, prompt/context, run date, outputs, gate verdicts, and audit notes.

Why this matters:

The central unproven thesis is not "knowledge helps." The thesis is that atomic, routed, warranted knowledge earns its distillation cost over prose.

Tooling rule:

- The first benchmark score is a deterministic business answer key: invoice-line verdict, required
  citation, stale-clause suppression, unsupported-assumption flag, false accepts, and false flags.
- Build the exact scorer before adding external eval tools.
- Phoenix may be added after real agent traces exist, to explain failures and make demos inspectable.
- DeepEval may be added after the exact scorer exists, to wrap runs for regression/CI/reporting.
- Lynx or similar hallucination judges may be added only as optional advisory faithfulness checks.
- None of these tools decide correctness for the MVP; the human answer key and Caramel gates decide.

### 5. Cite-Or-Flag Actually Bites

Pass conditions:

- A changed declared domain-critical symbol with no `implemented_by` link fails.
- A changed domain-critical symbol linked to a dirty/disputed finding fails.
- A changed domain-critical symbol linked to a verified finding passes.
- A flagged assumption is allowed but visible in the verdict and audit.
- `honor_verdict` remains review-assist only in v1 and does not silently become a hard semantic verifier.

Why this matters:

The gate is the product's hard edge. It must be annoying exactly when the agent invents domain logic.

### 6. Stale Knowledge Is Suppressed At Use Time

Pass conditions:

- A source integrity flip, missing local passage, disputed finding, superseded finding, or confirmed contradiction dirties downstream dependents.
- Dirty findings are excluded from route packets.
- Excluded-but-relevant findings appear in `flagged`, not silently dropped.
- A route/gate invocation reruns the relevant checks instead of trusting an old route packet.

Why this matters:

Long-running agents make stale knowledge dangerous. Caramel must be a live warrant check, not a snapshot generator.

### 7. Audit Is Legible To A Serious Reviewer

Pass conditions:

- The audit answers:
  - Which task/slice was checked?
  - Which findings were routed?
  - Which sources supported them?
  - Which assumptions were introduced?
  - Which claims were dirty, disputed, missing evidence, or review-required?
  - Which code symbols implemented or cited which findings?
  - Which gate checks passed or failed?
- A technical reviewer can understand the verdict without reading the ontology internals.
- A domain expert can identify what they would need to inspect next.

Why this matters:

If the audit is not reviewable, Caramel is a developer toy, not a trust layer.

### 8. Friction Is Tolerable

Pass conditions:

- Preparing the tiny demo corpus is painful but finite, not open-ended ontology gardening.
- Running validate -> route -> gate is a short local workflow.
- False blocks are understood and fixable.
- The gate does not require line-level provenance or universal semantic scanning.
- The authoring burden is small enough that a serious developer would keep the gate on for hard-domain surfaces.

Why this matters:

Correctness that nobody can afford to use is not a product.

### 9. Founder Can Explain The Trust Model

Pass conditions:

- The founder can explain:
  - why atomic claims exist;
  - why hashes are not entailment;
  - why confidence is derived;
  - why routing matters even with long context;
  - what cite-or-flag checks;
  - where humans remain in the loop;
  - what the MVP proves and does not prove.
- The founder can answer the skeptical question: "Why is this not just GraphRAG plus citations?"

Why this matters:

This product cannot be sold, scoped, or defended if the trust model is fuzzy.

## Decision Rules

### Proceed To Memo Ingestion Layer If

- All hard pass criteria above are satisfied.
- The demo shows at least one silent hard-domain error prevented or exposed.
- The route/gate output is more reviewable than a prose dump.
- The remaining pain is mostly authoring/ingestion friction, not a broken warrant model.

Next natural step:

- Design the staged ingestion layer from `input/update_memo/memo_research.md`.
- Add domain map, project scope, research questions, source metadata, paper clusters, and candidate findings as upstream artifacts.
- Keep FINDINGS-SPEC stable unless the proof reveals a concrete schema gap.

### Add Graphify If

- P2 produces meaningful route/propagation graphs that are hard to inspect in text.
- Visualization/debugging would make the demo or audit clearer.
- Graphify remains a generated artifact/export layer, not the canonical store.

### Add Generated SQLite / DuckDB / Vector Indexes If

- Corpus size or search friction becomes a bottleneck after the warrant proof.
- The indexes are generated views over markdown, never canonical truth.
- The route/gate semantics stay deterministic and file-grounded.

### Pause And Diagnose If

- Atomic findings do not outperform prose on the tiny benchmark.
- The gate blocks too much legitimate work.
- The audit is unreadable to a domain expert or senior engineer.
- The demo only proves documentation value, not safer coding.
- Maintaining findings feels like an unbounded ontology project.
- The same result could be achieved with a short prose checklist and normal tests.

## Minimum Evidence Package

The viability run should leave behind:

- task description;
- model/agent used;
- prompts/context for each baseline arm;
- source excerpts and hashes;
- findings and route packet;
- wrong invoice decision or checker output;
- corrected invoice decision or checker output;
- generated or handwritten invoice-checking assertions;
- gate verdicts;
- audit report;
- short narrative: what failed without Caramel, what changed with Caramel, and what remains unproven.

## What This Does Not Prove

Passing this checklist does not prove:

- broad market demand;
- full automation of literature ingestion;
- expert-grade truth;
- local model parity with frontier models;
- generality across all hard domains;
- that SQLite/vector/Graphify/Neo4j are unnecessary forever.

It proves the only thing the MVP must prove first:

> Caramel's deterministic warrant core can make a hard-domain coding task safer or more reviewable than ordinary context alone.
