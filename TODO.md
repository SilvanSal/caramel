# Caramel TODO / Operating Map

_Purpose: one human-facing overview. Keep detailed acceptance criteria in linked source docs instead
of duplicating every detail here._

## Current State

- **Built core:** knowledge-core P1-P3 deterministic warrant core is complete.
- **Latest generated build status:** see `specs/knowledge-core/STATUS.md`.
- **Current strategic goal:** customer traction through practical contract and invoice-checking work.
- **Current benchmark direction:** construction invoice checking from real or realistically redacted
  contracts, invoices, amendments, schedules of values, and change orders.

## Operator Override - 2026-06-16

Manual Phase 0 science-demo work is retired as the active priority. Caramel should now be driven by
super practical business cases where private documents define the correct answer.

The next benchmark is:

> Vanilla agent vs agent + Caramel on construction-industry invoice checking.

SciCode and similar technical benchmarks are deferred. They may return later for public technical
credibility, but the immediate product proof is customer-facing contract work.

## What To Do Next

1. Read `Update_TODO.md`.
2. Gather or redact the construction invoice-checking contract packet.
3. Review `docs/practical-use-cases.md` and choose the first benchmark scenario.
4. Generate `INDEX.md` for all Markdown files in the project.
5. Create `demo/construction_invoice/` with:
   - source documents or safe excerpts;
   - task descriptions;
   - human answer keys;
   - atomic findings;
   - slice manifests;
   - vanilla/prose/Caramel run outputs;
   - gate verdicts;
   - results report.
6. Run the first practical benchmark:
   - vanilla agent;
   - strong prose/RAG-style baseline;
   - Caramel routed packet;
   - Caramel routed packet plus gate/audit.
7. Use the results to decide which ingestion/extraction feature to build next.

## Source-Of-Truth Map

| Need | Read this |
|---|---|
| New practical pivot and implementation plan | `Update_TODO.md` |
| Concrete business use cases | `docs/practical-use-cases.md` |
| Canonical operator decisions | `specs/current-decisions.md` |
| Knowledge-core build status | `specs/knowledge-core/STATUS.md` |
| Current MVP proof checklist | `MVP-VIABILITY.md` |
| Why old tests were insufficient | `demo/TESTING-CARAMEL.md` |
| Knowledge-core requirements | `specs/knowledge-core/requirements.md` |
| Knowledge-core architecture | `specs/knowledge-core/design.md` |
| Product/startup strategy | `reports/startup-strategy.md` |
| Competitive landscape | `input/landscape-report.md` |

## Immediate Practical Benchmark

Domain:

- construction invoice checking.

Questions the benchmark should answer:

- Does Caramel reduce false acceptance of invalid invoices?
- Does Caramel reduce unsupported contract interpretation?
- Does Caramel produce a clearer audit trail than prose/RAG context?
- Does cite-or-flag catch missing or stale contract support?
- Is the finding-authoring burden tolerable for a real customer workflow?

Minimum first task set:

- one invoice line item overbilling check;
- one retainage/retention rule check;
- one change-order authorization check;
- one unit-rate or quantity-basis check;
- one stale amendment or superseded clause check.

## Near-Term Deliverables

- `docs/practical-use-cases.md`
- `INDEX.md`
- `demo/construction_invoice/README.md`
- `demo/construction_invoice/tasks/*.md`
- `demo/construction_invoice/findings/F-*.md`
- `demo/construction_invoice/sources/S-*.md`
- `demo/construction_invoice/manifests/*.md`
- `demo/construction_invoice/results.md`

## Guardrails

- Do not ask models to guess hidden facts. The business value is making private facts usable and
  auditable.
- Do not make another single-formula toy benchmark the center of gravity.
- Do not claim Caramel proves code or invoice decisions are universally correct.
- Do claim Caramel can make private contract rules explicit, routed, cited, stale-aware, and
  reviewable.
- Keep SciCode as a later credibility benchmark, not the current traction plan.
