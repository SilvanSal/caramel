# Eval Spec: Knowledge-Core (FINDINGS-SPEC v0.2 + Validator + Router + Gate)

_Feature ID: `knowledge-core` · Created: 2026-06-13_

The reviewer cluster checks against THIS file. Test/eval **names only** — no bodies, no paths.
Runner: `pytest` (tech-stack). The headless core (validators, routing, gate, propagation,
confidence derivation) is deterministic and offline → mostly `unit`/`integration` tests with
real golden cases. Tier-3 semantic judges are non-deterministic → `llm-as-judge`/`schema-check`
evals that must degrade gracefully (US-07).

## Pass criteria (per user story)

### US-01 criteria — Tier-1 deterministic validator (deterministic)

| ID | Criterion | Evaluator | Test name | Notes |
|---|---|---|---|---|
| E-01.1 | `validate` exits non-zero with a machine-readable error list on any Tier-1 failure; zero only when all pass | unit test | `test_validate_exit_code_matches_rule_outcome` | assert exit code + structured error payload |
| E-01.2 | `kind: evidence` with empty `supported_by[]` fails | unit test | `test_evidence_requires_supported_by` | |
| E-01.3 | `supported_by[]` entry missing `entailment.verdict` blocks `verified` eligibility | unit test | `test_evidence_requires_entailment_verdict_for_verified` | RF-016 |
| E-01.4 | `excerpt_sha256` required for HTML/arXiv source, optional for paywalled PDF | unit test | `test_excerpt_hash_required_for_html_optional_for_pdf` | RF-005/Impl.10 |
| E-01.5 | Bare conjunction / multi-predicate claim flagged `split-required` and not `verified`-eligible | unit test | `test_atomicity_rejects_conjunction_claim` | RF-017 |
| E-01.6 | `verifiable:false` + `kind:evidence` fails; legal targets surfaced | unit test | `test_unverifiable_cannot_be_evidence` | RF-017 |
| E-01.7 | `claim_role: invariant` without `non_vacuity_check` or `non_vacuity_rationale` not `verified`-eligible | unit test | `test_invariant_requires_non_vacuity_or_rationale` | RF-021 |
| E-01.8 | Unknown node type / edge type / provenance kind fails (ontology caps) | unit test | `test_ontology_caps_reject_unknown_types` | 6/6/5 caps |
| E-01.9 | `type: assumption` requires `assumption_risk` and empty `supported_by` | unit test | `test_assumption_requires_risk_and_no_evidence` | |
| E-01.10 | `excerpt_sha256` is recomputed from local source excerpt/full-text material; missing local evidence material fails deterministic validation without network access | unit test | `test_excerpt_hash_requires_local_evidence_material` | Kage stale-evidence lesson; no hidden web fetch |
| E-01.11 | Rationale-only invariant fallback is surfaced as `review_required` and is not counted as mechanically non-vacuous proof evidence | unit test | `test_rationale_only_non_vacuity_is_review_required` | keeps fallback from weakening product claim |

### US-02 criteria — `verified` checklist / gate semantics (deterministic)

| ID | Criterion | Evaluator | Test name | Notes |
|---|---|---|---|---|
| E-02.1 | `verified`-eligible iff atomic ∧ verifiable ∧ all `support` ∧ basis populated ∧ no confirmed-contradiction ∧ (synthesis⇒derivation support) | integration test | `test_verified_eligibility_full_checklist` | drives the gate over a fixture corpus |
| E-02.2 | Any `entailment.verdict` of `partial`/`neutral` keeps finding `draft`; `contradict` → `disputed` | unit test | `test_entailment_verdict_drives_status` | |
| E-02.3 | `gate verify <id>` returns failing checklist items, computed not prompted | unit test | `test_gate_verify_returns_failing_items` | mechanical-gate proof |
| E-02.4 | Finding whose stored `confidence` ≠ derived value fails validation | unit test | `test_stored_confidence_must_match_derived` | RF-018 |

### US-03 criteria — per-slice dependency-closure router (deterministic)

| ID | Criterion | Evaluator | Test name | Notes |
|---|---|---|---|---|
| E-03.1 | `route --slice` returns transitive closure over `derived_from`/`supported_by`/`constrains` from seeds | integration test | `test_route_returns_transitive_closure` | |
| E-03.2 | Routing excludes non-`verified` and `dirty`; excluded-relevant appear in `flagged`, never dropped | integration test | `test_route_excludes_unverified_and_dirty_surfaces_flagged` | |
| E-03.3 | Generative and invariant/constraint claims returned as distinct sets | unit test | `test_route_separates_generative_and_invariant_sets` | concept Q5 |
| E-03.4 | Identical inputs → byte-identical output (order-independent) | unit test | `test_route_output_is_deterministic` | non-negotiable #3 |

### US-04 criteria — confidence derivation (deterministic)

| ID | Criterion | Evaluator | Test name | Notes |
|---|---|---|---|---|
| E-04.1 | `confidence` is a pure function of `confidence_basis` per the documented rule | unit test | `test_confidence_derivation_rule` | RF-018 |
| E-04.2 | `high` requires `evidence_count ≥ K_high` ∧ `support` ∧ `none_found` | unit test | `test_high_confidence_requires_evidence_count_and_support` | |
| E-04.3 | `aggregate_entailment: neutral` → `draft`, no fabricated confidence (abstention) | unit test | `test_neutral_entailment_abstains` | RF-004/018 |
| E-04.4 | Multiple source entailment verdicts fold deterministically into `aggregate_entailment` (`contradict` > `neutral` > `partial` > `support`) | unit test | `test_aggregate_entailment_folds_supported_by_verdicts` | avoids ambiguous multi-source confidence |

### US-05 criteria — JTMS propagation (deterministic)

| ID | Criterion | Evaluator | Test name | Notes |
|---|---|---|---|---|
| E-05.1 | `disputed`/`superseded` source-finding dirties all transitive dependents | integration test | `test_retraction_dirties_transitive_dependents` | RF-020 |
| E-05.2 | `source` → `integrity: red` dirties every finding `supported_by` it | unit test | `test_red_integrity_dirties_supported_findings` | |
| E-05.3 | Confirmed `contradicts` edge between routed claims is gate-blocking | unit test | `test_confirmed_contradiction_blocks_gate` | |
| E-05.4 | `confidence(synthesis) ≤ min(parents)` enforced | unit test | `test_synthesis_confidence_floor` | |
| E-05.5 | Cycle in `derived_from`/`supersedes` fails validation | unit test | `test_dependency_cycle_rejected` | |
| E-05.6 | No `verified` finding survives a retracted justification | integration test | `test_no_verified_survives_retracted_justification` | JTMS correctness criterion |

### US-06 criteria — cite-or-flag gate (deterministic)

| ID | Criterion | Evaluator | Test name | Notes |
|---|---|---|---|---|
| E-06.1 | Domain-critical symbol with neither `implemented_by`→`verified` nor flagged `assumption` fails the gate | integration test | `test_cite_or_flag_blocks_uncited_domain_symbol` | non-negotiable #2 |
| E-06.2 | `implements` edge to a `dirty`/`disputed` finding is gate-blocking | unit test | `test_implements_dirty_finding_blocks_gate` | |
| E-06.3 | `honor_verdict` is surfaced for review but does NOT hard-gate in v1 | unit test | `test_honor_verdict_is_review_assist_not_gate` | RF-021 |
| E-06.4 | Gate emits a deterministic verdict file consumed by reviewer/orchestrator | unit test | `test_gate_emits_deterministic_verdict_file` | |
| E-06.5 | v1 gate only enforces cite-or-flag for domain-critical symbols declared by manifest/annotation/touched knowledge refs; it does not rely on hidden semantic auto-detection | integration test | `test_gate_uses_declared_domain_critical_symbols` | keeps five-minute core implementable |

### US-07 criteria — Tier-3 semantic judges as proposers (non-deterministic — LLM-based)

| ID | Criterion | Evaluator | Test name | Pass threshold | Sample size | Notes |
|---|---|---|---|---|---|---|
| E-07.1 | passage→claim judge writes a schema-valid `entailment` object | schema-check | `eval_entailment_object_schema_valid` | 100% schema valid | N=20 | fields: verdict∈{support,partial,neutral,contradict}, method, model, checked_at |
| E-07.2 | Judge runs end-to-end on a local Ollama model with no paid key | threshold | `eval_judge_runs_on_local_ollama_zero_cost` | 100% complete, $0 external | N=5 | non-negotiable #8 |
| E-07.3 | On a labeled NLI mini-set, verdict agreement with gold ≥ threshold | llm-as-judge | `eval_entailment_agreement_with_gold` | ≥0.75 agreement | N=40 | gold from SciFact-style SUPPORT/REFUTE/NEI; `partial` is the weak band (RF-016) |
| E-07.4 | Missing/unconfigured judge → findings stay `draft`, deterministic floor still runs (graceful degradation) | integration test | `test_absent_judge_degrades_gracefully` | — | — | US-07; deterministic, so a plain test |
| E-07.5 | Contradiction proposer writes `status: draft` only; never auto-confirms | unit test | `test_contradiction_proposer_never_auto_confirms` | — | — | RF-020, human-only confirm |

## End-to-end golden cases (headless system verification)

Run real finding fixtures through the **assembled CLI** (`validate` → `route` → `gate`) and the
confidence/propagation engine, checked against known-correct outputs. These exercise the
**headless core only** (deterministic tiers); they do **not** require an LLM. Domain content is
drawn from the locked benchmark domain (SciCode 2D Ising, exact answer kT/J ≈ 2.269,
RF-007/Impl.11) and the flagship pharmacometrics case (tobramycin V2, RF-006) so the inputs are
real and the ground truth is published. The operator (domain expert, inline) confirms any case
marked TBD before verification.

| ID | Input (fixture) | Expected output / ground truth | Tolerance | Source of truth |
|---|---|---|---|---|
| G-01 | `F-ising-tc`: `kind: evidence`, `claim_role: invariant`, claim "2D square-lattice Ising critical temperature kT_c/J = 2/ln(1+√2) ≈ 2.269", `supported_by` Onsager source w/ locator + matching `excerpt_sha256`, `entailment.verdict: support`, `evidence_count: 1` | `validate` → pass; `confidence` derived = **medium** (single-source support); `verified`-eligible = **true** | exact (status/eligibility); confidence enum exact | Onsager 1944 exact result; SciCode gold (RF-007) |
| G-02 | G-01 but `excerpt_sha256` altered so it no longer matches the quoted passage (HTML source) | `validate` → **fail**; error = `excerpt_hash_mismatch`; not `verified`-eligible | exact match on error code | excerpt-hash tamper floor (RF-016) |
| G-03 | `F-ising-bad-atom`: claim "the critical temperature is kT_c/J ≈ 2.269 **and** the magnetization exponent β = 1/8" (two predicates) | `validate` → flag `split-required`; not `verified`-eligible | exact (flag present) | RF-017 atomicity |
| G-04 | `F-tobramycin-v2`: `claim_role: invariant`, claim "tobramycin peripheral volume V2 plausibility bound: V2 < 50 L (adult)", `non_vacuity_check` present and failing on a V2=149 L mutant | `validate` → pass; `route` returns this in the **invariant set** (not generative); non-vacuity = satisfied | exact (set membership, non-vacuity pass) | PKGPT V2=149 L silent failure (RF-006); bound is **TBD — confirm with expert** (the 50 L threshold is illustrative; expert sets the real bound) |
| G-05 | `F-tobramycin-v2` with `non_vacuity_check` absent AND `non_vacuity_rationale` empty | `validate` → **fail**; error = `invariant_non_vacuity_missing` | exact error code | RF-021 |
| G-06 | Corpus: `F-syn` (`kind: synthesis`, `derived_from: [F-a, F-b]`), where `F-a` then flips to `status: disputed` | after `propagate`: `F-syn` marked **dirty**, drops out of `route`; `F-syn` no longer `verified` | exact (dirty set membership) | JTMS retraction (RF-020) |
| G-07 | Corpus with `F-x contradicts F-y {status: confirmed}`, both otherwise `verified`, both in a slice's closure | `route`/`gate` → gate-blocked on that slice; both surfaced in `flagged` | exact (block + flagged membership) | RF-020 confirmed-contradiction gate |
| G-08 | `F-syn` with `derived_from: [F-a, F-b]`, `parent_confidence_floor: medium`, but stored `confidence: high` | `validate` → **fail**; error = `confidence_not_derivable` (high not licensed by basis) | exact error code | RF-018 derivation rule |
| G-09 | Slice manifest seeding `F-ising-tc` (invariant) + `F-ising-method` (generative); both `verified` | `route` → `{generative: [F-ising-method], invariant: [F-ising-tc], flagged: []}` | exact set partition | concept Q5 dual sets |
| G-10 | Code diff implementing `compute_critical_temp()` with **no** `implemented_by` link and no flagged assumption, touching a domain-critical symbol | `gate cite-or-flag` → **fail**; symbol listed as uncited | exact (failure + symbol named) | non-negotiable #2 |
| G-11 | Same diff but with `implemented_by → F-ising-tc` (verified) and an `honor_verdict: neutral` | `gate cite-or-flag` → **pass** (link present); `honor_verdict: neutral` **surfaced as a review note**, not a block | exact (pass + note present, no block) | RF-021 review-assist |
| G-12 | A `dirty`/non-`verified` finding present in a slice's tag-neighborhood | `route` → finding **excluded** from routed set, **present** in `flagged` (never silently dropped) | exact (membership) | US-03 |
| G-13 | Previously valid finding whose source locator/excerpt material is removed from `S-*` while `excerpt_sha256` remains in frontmatter | next `validate`/`route` → finding is no longer routable and is surfaced as stale/missing-evidence, without any network call | exact (not routable + flagged reason) | Kage-style recall-time stale suppression adapted to caramel |

> **Tolerance:** scientific golden cases (G-01, G-04, G-09) assert on enum/status/set-membership
> outcomes of the *engine*, plus the literature constant (kT/J ≈ 2.269) and plausibility bound as
> the claim content. G-04's numeric bound (V2 < 50 L) is illustrative and **must be confirmed
> with the expert** before it is a fixed golden value — the engine behavior (invariant routing,
> non-vacuity) is the deterministic part under test. "Source of truth" records why each expected
> output is correct.

## Regression criteria

No prior shipped slices (greenfield feature). As later slices land, each new slice must not
change the deterministic verdicts of earlier golden cases G-01..G-12.

| ID | Behavior that must stay intact | Reference | Evaluator | Test name |
|---|---|---|---|---|
| R-01 | Golden cases G-01..G-12 deterministic verdicts unchanged across slices | this feature | integration test | `test_golden_cases_stable_across_slices` |

## Performance budgets

| Metric | Target | Measurement method |
|---|---|---|
| `validate` whole corpus (Tier-1) | < 2 s at 10³ findings | pytest-benchmark over a synthetic 1000-finding fixture, offline |
| `route` one slice (Tier-2 closure) | < 1 s at 10³ findings | benchmark over the same fixture |
| `propagate` dirty set (Tier-2) | < 1 s at 10³ findings | benchmark, no LLM |
| Tier-1+Tier-2 network/LLM calls | **0** | assert no socket / no backend call in deterministic path |
| Tier-3 judge | not on interactive gate path; bounded by N × per-claim NLI | record-only (no hard budget v1) |

## Security checks

- [ ] No secrets committed; LLM keys read only from env/`.env` (gitignored, BYOK).
- [ ] YAML parsed with `safe_load` only (no arbitrary object construction from frontmatter).
- [ ] `excerpt_sha256` recomputed from the actual passage, never trusted from frontmatter alone.
- [ ] `implemented_by.path`/`symbol` treated as data; no path traversal outside the project root when the gate reads code.
- [ ] No network call in the deterministic (Tier-1/Tier-2) path; Tier-3 calls go only through the abstracted backend.
- [ ] Apache-2.0 license compatibility verified for every added dependency.

## Manual approval gates

- [ ] Operator (domain expert, inline) confirms the G-04 tobramycin plausibility bound and any other golden case marked `TBD — confirm with expert` **before** end-of-feature verification.
- [ ] Operator confirms `K_high` default (proposed 2) and the `verifiable:false` → kind routing are acceptable policy.

## Links

- Requirements: `specs/knowledge-core/requirements.md`
- Design: `specs/knowledge-core/design.md`
- Verification mechanism: `specs/research/verification-mechanism.md`
