# Update TODO - Practical Contract Benchmark Pivot

_Created: 2026-06-16._

## Operator Override

Phase 0 science-demo work is no longer the active priority. The immediate product benchmark is
real-world contract and invoice-checking work from the construction industry. SciCode and similar
scientific-code benchmarks may return later as supporting evidence, but they are not the customer
traction path right now.

Current product question:

> Given messy construction contracts, invoice rules, amendments, rate schedules, and project-specific
> billing terms, does an agent using Caramel outperform a vanilla coding/checking agent on real
> invoice-review work?

## 1. Concrete Use-Case Examples List

Create and maintain a practical catalog of Caramel use cases that business users immediately
recognize. The catalog should be concrete enough to become demos, sales collateral, and benchmark
scenarios.

Deliverable:

- `project/docs/practical-use-cases.md`

Required structure per use case:

- business setting;
- document types involved;
- function or workflow being automated;
- silent failure a vanilla agent is likely to make;
- Caramel findings that would be created;
- route packet the agent would receive;
- gate behavior;
- measurable business outcome;
- what Caramel does not prove or automate yet.

Initial examples to include:

- construction invoice checking against contract payment terms;
- freight or logistics contract-specific billing;
- insurance policy rider claim handling;
- procurement quote compliance against supplier agreements;
- clinical protocol eligibility and dosing constraints;
- manufacturing tolerance inspection rules;
- tax/accounting treatment memos for internal tools;
- SaaS customer-specific entitlement and pricing logic.

Acceptance criteria:

- At least 10 use cases.
- At least 3 use cases must include exact example findings.
- At least 2 use cases must include a vanilla-agent failure mode and a Caramel-gated failure mode.
- Construction invoice checking must be first and deepest.

## 2. Markdown Repository Index

Create a generated index of every Markdown file inside the active Caramel project repository
(`C:\Users\Admin\Documents\Programming\AGENTIC_PIPELINES\caramel\project`). Do not index the sibling
`jacquard` repository, parent folders, virtualenv files, caches, or any higher-level/defective Git
checkout.

Deliverable:

- `INDEX.md`

Implementation plan:

1. Write a small script, preferably `tools/build_md_index.py`, that scans `**/*.md` from the active
   Caramel repo root.
2. Exclude generated caches and virtualenv content.
3. For each Markdown file, record:
   - path relative to the Caramel repo root;
   - last modified timestamp from the filesystem;
   - short function/comment;
   - whether it links to or is linked from other Markdown files;
   - detected connection hints such as relative links, file mentions, or same slice/demo family.
4. Generate a stable, sorted `INDEX.md`.
5. Mark comments as `TODO classify` when the script cannot infer a useful role.
6. Add a short manual curation pass for high-value files:
   - `TODO.md`;
   - `Update_TODO.md`;
   - `MVP-VIABILITY.md`;
   - `specs/current-decisions.md`;
   - `specs/knowledge-core/STATUS.md`;
   - `demo/TESTING-CARAMEL.md`;
   - construction benchmark docs once created.

Acceptance criteria:

- All current Markdown files inside the active Caramel repo are represented, unless the count changes
  before generation.
- The index is reproducible by rerunning the script.
- Every file has at least one role/comment field, even if initially machine-generated.
- Connection data distinguishes direct links from looser same-folder/same-family relationships.

## 3. Practical Contract Benchmark

Replace abstract Phase 0 attention with a construction invoice-checking benchmark built from real
contract artifacts.

Benchmark objective:

> Compare vanilla agents against agents using Caramel on practical invoice-checking tasks where the
> correct answer depends on private contract terms, amendments, payment schedules, retainage rules,
> change-order language, unit rates, tax treatment, and project-specific exceptions.

First benchmark domain:

- Construction industry invoice checking.

Likely document set:

- prime contract;
- subcontract;
- change orders;
- schedule of values;
- payment application;
- invoice PDFs;
- line-item backup;
- retention/retainage clauses;
- escalation clauses;
- unit-price tables;
- purchase orders;
- amendments or side letters.

Required benchmark arms:

1. Vanilla agent: documents plus task, no Caramel packet.
2. Strong prose/RAG baseline: documents plus unstructured retrieved context or summary.
3. Caramel packet: source-backed atomic findings routed into the checking task.
4. Caramel packet plus gate/audit: routed findings, assumptions, dirty/stale checks, and cite-or-flag.

Task examples:

- identify whether an invoice overbills a contract line item;
- verify retention percentage and release conditions;
- check whether a change order authorizes billed work;
- detect wrong unit rate or quantity basis;
- determine whether tax/fuel/material escalation is allowed;
- flag invoice items requiring backup documentation;
- verify pay-when-paid, payment deadline, or discount terms;
- reconcile payment application totals against schedule of values.

Metrics:

- correctness against a human-authored answer key;
- false accepts of invalid invoices;
- false flags on valid invoices;
- number of cited contract clauses per decision;
- audit clarity for a reviewer;
- time to set up findings;
- whether the gate catches unsupported assumptions;
- whether stale or superseded contract terms are suppressed.

Acceptance criteria for first practical benchmark:

- At least 5 invoice-checking tasks from real or realistically redacted construction materials.
- A human answer key exists before agent runs.
- At least one task has an amendment/change-order conflict.
- At least one task has a stale or superseded term.
- At least one task requires a visible assumption rather than a fake answer.
- Results are recorded in a new benchmark report.

## 4. Update Corresponding Planning Docs

Update the planning documents so they no longer point the active project toward manual Phase 0 or
SciCode-first work.

Docs to update now:

- `project/TODO.md`
- `project/specs/current-decisions.md`
- `project/MVP-VIABILITY.md`

Required message:

- practical customer traction beats abstract benchmark elegance;
- construction invoice checking is the next benchmark;
- SciCode is deferred, not deleted;
- the benchmark must test messy private evidence, extraction, routing, and auditability;
- vanilla-vs-Caramel comparisons should be run on invoice/contract work first.

## Immediate Next Actions

1. Redact or create a safe sample construction-contract packet.
2. Define 5 invoice-checking tasks and answer keys.
3. Author the first 20-40 atomic findings from the contract packet.
4. Run one vanilla agent and one Caramel-packet agent on the same task.
5. Record failures in `demo/construction_invoice/results.md`.
6. Build `docs/practical-use-cases.md`.
7. Generate `INDEX.md`.
