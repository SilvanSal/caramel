# Caramel TODO / Operating Map

_Purpose: one human-facing overview. Keep detailed acceptance criteria in linked source docs instead
of duplicating every detail here._

## Current State

- **LIVE CROSS-WINDOW TRACKER: `specs/EXECUTION-TRACKER.md`** — status of every open work
  item; any agent starting/finishing an item updates it. Read it first in any new window.
- **Built core:** knowledge-core P1-P3 deterministic warrant core is complete.
- **Latest generated build status:** see `specs/knowledge-core/STATUS.md`.
- **Current strategic goal:** make one real-world project work end-to-end (construction invoice
  checking); scientific benchmarking deferred until after that.
- **Mode:** ship mode — doc freeze except as a side effect of shipped work
  (`specs/current-decisions.md` §0).
- **Gap-filling loop** (detect missing knowledge → targeted re-read → ask expert → opt-in
  external research; meta-deduction idea recorded with its warning): design + status in
  `specs/knowledge-core/gap-filling.md`. Gap specs emit via `caramel packet --gaps-out` (P3-S04).
- **Next-corpus decisions (2026-07-04, operator):** flagship candidate = hardware/MCU register
  config with errata (public docs, emulator gold); tasks qualify only if plain RAG AND Graph-RAG
  both fail (pre-registered gate). Loop-completeness, contradiction-authority ladder, and
  temporal validity (`valid_from`/`valid_to`, v0.3 candidate) recorded in
  `specs/knowledge-core/gap-filling.md`.
- **Candidate hunt done (2026-07-04):** primary = Microchip SAM E70 (42-page errata, ~49
  workarounds, Renode-supported, vendor-HAL gold path); second = Renesas RA6M5/RA8M1; GD32
  demoted (no emulator). Shortlist + design constraints + build order:
  `demo/EXPERIMENT-MCU-ERRATA.md`. Baseline infra (RAG + Graph-RAG arms) is the next build.

## Operator Override - 2026-07-04

Supersedes the 2026-06-16 override below where they conflict.

1. **Closed source for now** — constitution non-negotiable #8 suspended.
2. **Audit trails are first-class product**, not a byproduct.
3. **Real-world first, science later** — watertight A/B/C benchmark experiments are retired as
   the gating activity; the priority is a working real-world project judged by results. The
   benchmark harness in `MVP-VIABILITY.md` becomes later validation, not the next step.
4. **Ship mode** — no new meta-docs (indexes, maps, cascades) until a real-world demo works.

## Operator Override - 2026-06-16 (superseded in part)

Manual Phase 0 science-demo work is retired as the active priority. Caramel should now be driven by
super practical business cases where private documents define the correct answer. SciCode and similar
technical benchmarks are deferred. _(The four-arm benchmark framing from this override is itself now
deferred per the 2026-07-04 override — build the working tool first.)_

## What To Do Next

1. **Operator: re-read/understand Caramel** (suggested path: `docs/how-it-works.md` →
   `input/FINDINGS-SPEC.md` → `specs/knowledge-core/design.md` → `src/caramel/cli.py` + one golden
   test → `demo/haldane/` for the end-to-end feel). Then decide the open framing question in
   `specs/current-decisions.md` §0.
2. Gather or redact the construction invoice-checking contract packet.
3. Build `demo/construction_invoice/` as a **working end-to-end tool run**, not a benchmark
   harness: sources with hashed excerpts → atomic findings → slice manifest → routed packet →
   agent decision → gate verdict → audit report a construction PM could read.
4. Judge by results ("does it catch what the contract says it should?"); record informal
   observations in `demo/construction_invoice/results.md`.
5. Use what breaks to decide which ingestion/extraction feature to build next.
6. Later, when the tool works: return to `MVP-VIABILITY.md` for the scientific four-arm
   benchmark (vanilla / strong prose / packet / packet+gate) and optional tooling
   (Phoenix, DeepEval, Lynx).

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
