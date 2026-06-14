# STATUS — knowledge-core (Phase P2 complete → P3 next)

_Derived view, regenerated 2026-06-14. Do not edit by hand — regenerated from slice-plans +
latest handoffs. Source of truth lives in the slice artifacts._

## Where we are right now

**Phases P1 and P2 are complete.** The deterministic validator + `verified` gate (P1) and the
dependency-closure router + JTMS staleness propagation (P2) all work end-to-end, offline and
reproducible. `caramel validate` / `gate verify` / `route` / `propagate` are real commands.
**94/94 tests green.** Next: **P3 — cite-or-flag** (block uncited/dirty domain-critical code).

## Phases

| Phase | Capability | State |
|---|---|---|
| **P1** | schema + Tier-1 validator + `verified`-eligibility gate (7 slices) | ✅ complete |
| **P2** | closure router (`route`) + JTMS dirty propagation (`propagate`) (3 slices) | ✅ complete |
| **P3** | cite-or-flag gate over generated code (US-06) | ⬜ next |
| **P4** | Tier-3 semantic judges (BYOK/Ollama proposers) | ⬜ later |

## Graph-semantics contract P3 relies on (P2 deliverable)

- `route.build_corpus_graph(findings)` — typed justification graph (derived_from / supported_by /
  constrains / contradicts / supersedes / implements).
- `route.route(graph, seeds, dirty)` — closure split into generative / invariant / `flagged`.
- `propagate.compute_dirty(findings, sources, sources_dir)` — a finding is **dirty** if it is
  disputed/superseded, supported by a red source, carries a confirmed contradiction, has broken
  local evidence, or transitively depends (`derived_from`) on any dirty finding.
- **P3 uses these directly:** an `implemented_by`/`implements` edge is gate-blocking when its target
  finding is not `verified` **or** is in the dirty set.

## Health

- Tests: **94/94 green** (P1 75 + P2 19). All P1 + P2 eval criteria satisfied.
- Last review: P2-S03 — code PASS, security PASS.
- `route` + `propagate` < 1 s / 1000 findings; zero network/LLM (asserted). R-01 P1 goldens stable.
- Carried (non-blocking): reciprocal-contradiction one-sided dirtying; `compute_dirty` O(n²) fixpoint
  (worklist if scale demands); prose conjunctions → Tier-3 (P4); G-04 expert bound (TBD).
- After P3: run `MVP-VIABILITY.md` proof; then the five-minute demo corpus (TODO §4).
