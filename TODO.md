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

1. Review the **Pivot work-plan** section at the end of this file (merged from the former `Update_TODO.md`).
2. Gather or redact the construction invoice-checking contract packet.
3. Review `docs/practical-use-cases.md` and choose the first benchmark scenario.
4. Generate `INDEX.md` for all Markdown files in the project.
5. Create `demo/construction_invoice/` with:
   - source documents or safe excerpts;
   - task descriptions;
   - human answer keys;
   - deterministic benchmark runner/scorer;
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
7. Add optional tooling only after the exact scorer exists:
   - Phoenix after there are real traces to inspect;
   - DeepEval after the benchmark can be wrapped for regression/CI/reporting;
   - Lynx only later as advisory faithfulness judging.
8. Use the results to decide which ingestion/extraction feature to build next.

## Source-Of-Truth Map

| Need | Read this |
|---|---|
| New practical pivot and implementation plan | *Pivot work-plan* section at the end of this file |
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
- `demo/construction_invoice/run_benchmark.py`
- `demo/construction_invoice/cases/*.yaml`
- `demo/construction_invoice/tasks/*.md`
- `demo/construction_invoice/expected/*.yaml`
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
- Do not install DeepEval, Phoenix, Lynx, or similar tools globally for Caramel. Use repo-scoped
  `uv` groups only after the benchmark has a concrete need for them.
- Do not let generic LLM-judge metrics become the core score. The first score is the human answer
  key: invoice verdict, required citation, stale-clause suppression, and unsupported-assumption flag.

---

## Pivot work-plan (merged from `Update_TODO.md`, 2026-06-16)

_The detailed implementation plan behind the construction-invoice pivot. Previously a separate
`Update_TODO.md`; consolidated here so there is one TODO. Source of truth for the pivot decision itself
is `specs/current-decisions.md`._

### 1. Concrete use-case catalogue — `docs/practical-use-cases.md` (done)
Practical catalogue business users recognise; concrete enough to become demos, sales collateral, and
benchmark scenarios. Per use case: business setting; document types; function/workflow; likely
vanilla-agent silent failure; Caramel findings created; route packet; gate behaviour; measurable
outcome; what Caramel does not yet prove. Acceptance: ≥10 use cases; ≥3 with example findings; ≥2 with
a vanilla-vs-Caramel-gated failure; construction invoice checking first and deepest.

### 2. Markdown repository index (done — `KNOWLEDGE-MAP.md` + the file map)
Index every `.md` in the active Caramel repo only (exclude the sibling `jacquard`, parents, venv,
caches). Record per file: relative path, role/comment, link relationships. See `KNOWLEDGE-MAP.md` for
the curated structure and the doc-maintenance cascade.

### 3. Practical contract benchmark (next)
Replace abstract Phase-0 work with construction invoice checking from real/redacted contract artifacts.
Document set: prime contract, subcontract, change orders, schedule of values, payment application,
invoice PDFs, line-item backup, retainage clauses, escalation clauses, unit-price tables, POs,
amendments. Arms: (1) vanilla; (2) strong prose/RAG baseline; (3) Caramel routed packet; (4) Caramel
packet + gate/audit. Metrics: correctness vs human key; false accepts; false flags; cited clauses per
decision; audit clarity; finding-setup time; gate catches unsupported assumptions; stale terms
suppressed. Acceptance: ≥5 tasks from real/redacted materials; human answer key before runs; ≥1 task
with an amendment/change-order conflict; ≥1 with a stale/superseded term; ≥1 requiring a visible
assumption; results recorded in a benchmark report.

Tooling sequence: build the deterministic runner/scorer first. Add Phoenix only once traces exist,
DeepEval only once there is an exact scorer to wrap, and Lynx only as an optional advisory judge.
Do not make any of them a core dependency or global install requirement.

### 4. Keep planning docs in sync
`specs/current-decisions.md`, `MVP-VIABILITY.md`, and this file must all carry the same message:
practical customer traction beats abstract benchmark elegance; construction invoice checking is the
next benchmark; SciCode is deferred, not deleted. (This is now enforced by the cascade in
`KNOWLEDGE-MAP.md` §4.)

### Immediate next actions
1. Redact or create a safe sample construction-contract packet.
2. Define 5 invoice-checking tasks + answer keys.
3. Build `demo/construction_invoice/run_benchmark.py` and exact YAML/JSON expected outputs.
4. Author the first 20-40 atomic findings from the packet.
5. Run one vanilla agent and one Caramel-packet agent on the same task.
6. Record failures in `demo/construction_invoice/results.md`.
