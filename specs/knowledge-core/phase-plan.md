# Phase Plan: Knowledge-Core (FINDINGS-SPEC v0.2 + Validator + Router + Gate)

_Feature ID: `knowledge-core` · Created: 2026-06-13_

> **Phases are user-visible milestones**, each independently shippable. Slices are implementation chunks within a phase.
> The user approves this plan and selects which phase to build before slice planning begins.

## Selected phase

- **Active phase ID:** **P2** — JTMS Propagation + Per-Slice Dependency-Closure Router
- **Selected by:** operator (full 4-phase plan approved; advance to P2 per operator instruction)
- **Date selected:** 2026-06-14 (P1 selected 2026-06-13)
- **P1 status:** ✅ complete — 75/75 tests green, all P1 eval criteria satisfied (`slices/01-07/handoff.md`).

## Phases

### P1: Schema + Tier-1 Deterministic Validator + `verified` Checklist Gate

- **User outcome:** A researcher can run `caramel validate <path>` (and `caramel gate verify <id>`) against any finding file and get a machine-readable pass/fail verdict that enforces the FINDINGS-SPEC v0.2 schema, atomicity, hash-floor, non-vacuity obligations, deterministic confidence derivation, and the full `verified`-eligibility checklist — all offline, no LLM, with golden-case corpus tests passing.
- **Requirements satisfied:** US-01, US-02, US-04
- **Acceptance criteria:**
  - `caramel validate <path>` exits non-zero with a structured error list on any Tier-1 rule failure and exits zero only when all pass (E-01.1).
  - All 11 Tier-1 unit tests pass (E-01.1 through E-01.11): evidence/supported_by check, entailment-verdict block, hash required/optional split, atomicity conjunction rejection, verifiable/evidence conflict, invariant non-vacuity rules, ontology cap enforcement, assumption field rules, local-evidence-material recompute (no network), rationale-only review_required surfacing.
  - `caramel gate verify <id>` returns the computed checklist with failing items; the verdict is produced by code, not a prompt (E-02.3).
  - All 4 `verified`-checklist tests pass (E-02.1 through E-02.4): full-checklist integration, entailment-verdict-drives-status, gate returns failing items, stored-confidence-must-match-derived.
  - All 4 confidence-derivation tests pass (E-04.1 through E-04.4): derivation rule, high-requires-count, neutral-abstains, aggregate-fold.
  - Golden cases G-01, G-02, G-03, G-05, G-08 pass (schema/hash/atomicity/non-vacuity/confidence fixture cases; all deterministic, no LLM required).
  - Performance: `validate` on a 1000-finding synthetic corpus completes in < 2 s with zero network/LLM calls (eval-spec performance budget, security check: Tier-1/2 network == 0).
  - YAML parsed with `safe_load` only; no secrets committed; Apache-2.0 dependencies only.
- **Estimated slice count:** L (6–8)
- **Dependencies:** none (this is the MVP)

---

### P2: JTMS Propagation + Per-Slice Dependency-Closure Router

- **User outcome:** A coder stage can run `caramel route --slice <manifest>` and receive exactly the transitive closure of verified claims the slice depends on — split into generative and invariant sets, with dirty/unverified findings surfaced in a `flagged` list rather than silently dropped — and `caramel propagate` deterministically marks every dependent dirty when a justification is retracted, all offline with no LLM.
- **Requirements satisfied:** US-03, US-05
- **Acceptance criteria:**
  - All 4 closure-router tests pass (E-03.1 through E-03.4): transitive closure over typed edges, excludes unverified/dirty and surfaces flagged, separates generative vs invariant sets, produces byte-identical output for identical inputs.
  - All 6 JTMS propagation tests pass (E-05.1 through E-05.6): disputed/superseded finding dirties transitive dependents, red-integrity source dirties supported findings, confirmed-contradiction is gate-blocking, synthesis confidence-floor enforced, cycle rejected, no verified finding survives a retracted justification.
  - Golden cases G-04, G-06, G-07, G-09, G-12, G-13 pass (non-vacuity routing, JTMS retraction, confirmed-contradiction block, dual-set routing, flagged exclusion, Kage-style stale-evidence suppression).
  - `route` on a 1000-finding corpus completes in < 1 s; `propagate` dirty-set computation completes in < 1 s; both with zero network/LLM calls.
  - Slice manifest contract (intake Q10=B: inputs/outputs/affected-node-types) is honored without modification to P1 artifacts.
  - Regression: golden cases G-01, G-02, G-03, G-05, G-08 (from P1) remain deterministically unchanged (R-01).
- **Estimated slice count:** M (3–5)
- **Dependencies:** P1

---

### P3: Cite-or-Flag Gate over Generated Code

- **User outcome:** A build gate can run `caramel gate cite-or-flag <diff-or-paths>` and block merges where any declared domain-critical symbol has neither an `implemented_by` link to a `verified` finding nor a flagged assumption; it emits a deterministic, machine-readable verdict file the reviewer and orchestrator consume, and surfaces `honor_verdict` annotations as review notes without hard-blocking.
- **Requirements satisfied:** US-06
- **Acceptance criteria:**
  - All 5 cite-or-flag gate tests pass (E-06.1 through E-06.5): uncited domain symbol fails, implements-to-dirty finding blocks, honor_verdict is review-assist not gate, deterministic verdict file emitted, gate uses declared domain-critical symbols from manifest/annotation/touched-refs only (no hidden semantic scanner).
  - Golden cases G-10, G-11 pass (uncited block, honor_verdict surfaced as review note without blocking).
  - Gate verdict file is machine-readable and consumed correctly by the reviewer (Stage 08) interface contract.
  - An `implements` edge pointing at a `dirty` or `disputed` finding is gate-blocking (E-06.2).
  - Regression: all prior golden cases (G-01 through G-13) remain deterministically unchanged (R-01).
- **Estimated slice count:** M (3–5)
- **Dependencies:** P1, P2

---

### P4: Tier-3 Semantic Judges as Proposers (Local/BYOK, Graceful Degradation)

- **User outcome:** A researcher can run `caramel judge <path>` (or have it invoked as part of validate) to get passage→claim entailment verdicts written as draft proposals into `supported_by[].entailment`, run end-to-end against a local Ollama model at zero paid cost; and the system degrades gracefully — findings stay `draft`, the deterministic floor still runs — when no judge is configured or available.
- **Requirements satisfied:** US-07
- **Acceptance criteria:**
  - All 5 Tier-3 judge tests/evals pass (E-07.1 through E-07.5): entailment object is schema-valid (100% over N=20), judge runs end-to-end on local Ollama at \$0 external cost (N=5), verdict agreement with gold NLI mini-set ≥ 0.75 (N=40), absent judge degrades gracefully with findings staying draft and deterministic floor intact, contradiction proposer never auto-confirms.
  - All LLM calls go through the LiteLLM-class abstracted backend; no provider is hardcoded; a user with only a local Ollama model and no paid key runs the whole flow (non-negotiable #8).
  - When `honor_verdict` is optionally populated on `implemented_by[]` entries, it is surfaced for review by the gate but does not hard-block (carried forward from P3).
  - Regression: all deterministic golden cases (G-01 through G-13) remain byte-identical (R-01); Tier-3 verdicts are additive proposals, never overwriting confirmed human decisions.
- **Estimated slice count:** M (3–5)
- **Dependencies:** P1, P2, P3

---

## Not in scope for any phase

Requirements explicitly deferred to future work (per requirements.md explicit non-requirements and current-decisions §8 deferred list):

- **Research engine / PaperQA2 driver** — findings are an input to this feature; their production is Stage-01 (separate feature).
- **Automated contradiction-detection engine** — schema carries the `contradicts` lifecycle and a Tier-3 proposer hook (P4); the reliable detection engine (ContraCrow-class) is deferred (concept D4).
- **Numerical-validation engine** — the numerical sub-class is represented by `claim_role: invariant` claims and routed to coder-emitted tests; no CFL checker or per-domain validator in this feature.
- **Hard claim→code honor gate** — `honor_verdict` is review-assist only in v1 (RF-021); formal blocking is explicitly deferred.
- **Comprehension/localization UI and Mode-B warm loop** — deferred; P2 honors the manifest contract (intake Q10=B) so Mode-B closure routing plugs in without a refactor.
- **Conformal/selective-prediction calibration layer** — `confidence_basis` is the v1 mechanism; conformal calibration is an explicitly deferred later layer (RF-018).
- **Graphify-compatible graph artifact emission** — `graph/graph.json` is an optional emit substrate if the deferred graph engine is ever unlocked (current-decisions §1); not a v1 product dependency.
- **SciCode benchmark harness integration** — a separate feature (current-decisions §8, item 4); the golden cases in P1 draw on SciCode content (Ising) for fixture grounding only, not benchmark execution.

---

## Phase ordering rationale

- **Why P1 is the MVP:** The FINDINGS-SPEC v0.2 schema, the Tier-1 deterministic validator, and the `verified` checklist gate are the foundational surface everything else depends on. A researcher can author findings and get structural correctness feedback — atomicity, hash floor, confidence derivation, verified-eligibility — without any graph traversal or LLM. This is the "smallest thing delivering core user value" (current-decisions §8, item 1: FINDINGS-SPEC hardening first) and is the prerequisite for all downstream phases.
- **Why P2 after P1:** JTMS propagation and closure routing require the schema and validator to be settled so edge types, status values, and dirty-state semantics are stable contracts before being traversed. P2 is also the prerequisite for P3 (the gate needs routing to know which findings are in scope) and unlocks the per-slice dependency-closure router the coder stage needs. Respects current-decisions §8 item 2 (validation/routing/gate core).
- **Why P3 after P2:** The cite-or-flag gate is the mechanical enforcement surface (non-negotiable #2) but its verdict logic depends on the closure router (which findings are verified and reachable for a given slice) and the propagation engine (is the implementing finding dirty?). P3 delivers the full validation/routing/gate core (current-decisions §8 item 2 complete).
- **Why P4 last:** Tier-3 semantic judges are proposers that write draft verdicts the deterministic tiers consume. They are off the critical path of the gate and can be added once the deterministic schema/gate/routing surface is proven. P4 also introduces the LiteLLM-class backend abstraction as a live dependency; building it last keeps Tier-1/2 development unambiguously offline and LLM-free, honoring the constitution's "deterministic/offline first" principle. Graceful degradation (US-07) means P4's absence never blocks a user who only needs the deterministic core.

---

## Links

- Requirements: `specs/knowledge-core/requirements.md`
- Design: `specs/knowledge-core/design.md`
- Eval spec: `specs/knowledge-core/eval-spec.md`
- Slice plan: `specs/knowledge-core/slice-plan.md` (Stage 05)
