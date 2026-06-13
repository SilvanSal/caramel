# Verification Mechanism - FINDINGS-SPEC Hardening

_Stage 01 deep round, 2026-06-13. Scope: `specs/current-decisions.md` sections 3 and 7 first-run synthesis only. No RF files, paper digests, INDEX, or CONCEPTS updates yet._

## 0. Context Check

- Moat = a build-time context compiler: atomic verified claims routed per slice into code generation under a cite-or-flag gate. This is not generic RAG or generic fact-checking.
- The current `supported_by.excerpt_sha256` proves the quoted passage existed and was not silently changed. It does not prove the claim follows from the passage.
- Four validation surfaces matter: passage->claim, claim->claim/synthesis, claim->code, and invariant/constraint claim->test.
- Hard caps remain: 6 node types, 6 edge types, 5 provenance kinds; NetworkX over frontmatter; no graph/vector/RDF database.
- `verified` keeps its narrow current-decisions meaning: passed the current evidence/faithfulness gate and is eligible for routing, not expert-certified world truth.
- First-run goal: produce the mechanism and v0.2 delta. Durable RF findings and paper digests come after review.

## 1. Headline Finding

The correction is simple and load-bearing: **faithfulness means entailment, not existence**. Keep `excerpt_sha256` as a cheap deterministic tamper/existence check, but make an explicit entailment/attribution verdict part of the gate to `verified`.

Recommended verdicts: `support | partial | neutral | contradict`.

- `support`: eligible for `verified`, assuming other required fields pass.
- `partial`: split/refine the claim or keep it `draft`.
- `neutral`: keep it `draft` with an evidence gap; mint an `assumption` only if the build intentionally proceeds without evidence.
- `contradict`: open `disputed` / `contradicts` handling.

Do not use model self-confidence as the trust signal. Recent selective-prediction work shows entropy-only uncertainty can fail in deployment-facing settings, so confidence must come from the evidence record: entailment, source integrity, evidence multiplicity, contradiction scan, parent confidence, and optional human/expert signoff.

## 2. Source Table

This table is a source-cluster map, not a finished bibliography. Before RF integration, each cited paper needs a paper digest with exact metadata and locators.

| # | Source cluster | Literature | Contribution | Free/local? |
|---|---|---|---|---|
| S1 | Measuring Attribution in Natural Language Generation Models / AIS (Rashkin et al., arXiv:2112.12870; CL 2023) | Attribution | Defines attributable-to-identified-sources as the target for `supported_by` | n/a |
| S2 | AutoAIS / TRUE / ALCE-style citation support metrics | Attribution | NLI-style premise=passage, hypothesis=claim support checking | Yes, with local NLI models where feasible |
| S3 | Fine-grained citation faithfulness metric comparisons (arXiv:2408.12398; 2406.15264) | Attribution | Fine-grained support is hard; no single metric cleanly separates full/partial/no support | Yes |
| S4 | VeriCite (arXiv:2510.11394, 2025) | Attribution | Recent RAG citation verification system using NLI-style claim verification and evidence selection | Yes |
| S5 | FActScore (Min et al., 2023) | Atomic extraction | Atomic factual precision over decomposed claims; baseline for claim-level evaluation | Yes |
| S6 | SAFE (Wei et al., 2024) | Atomic extraction | Claim-wise verification and decontextualization for self-contained facts | Yes |
| S7 | VeriScore (arXiv:2406.19276, 2024) | Atomic extraction | Distinguishes verifiable from unverifiable claims | Yes |
| S8 | Molecular Facts / decontextualization desiderata (arXiv:2406.20079, 2024) | Atomic extraction | Atomicity plus minimal decontextualization; over-decontextualization can add errors | Yes |
| S9 | Claimify / VeriFact / DecMetrics (arXiv:2502.10855, 2505.09701, 2509.04483) | Atomic extraction | Claim extraction quality, reference-fact recall, and structured decomposition scoring | Yes |
| S10 | SciFact / SciFact-Open | Claim verification | Retrieval -> sentence/evidence selection -> entailment; `NEI` is first-class | Yes |
| S11 | SciClaims / Matter-of-Fact / SciClaimEval / ClimateCheck 2026 (2503.18526, 2506.04410, 2602.07621, 2603.26449) | Scientific claim verification | Recent scientific claim analysis, feasibility verification, and cross-modal evidence | Yes |
| S12 | Semantic Entropy (Farquhar/Kuhn, Nature 2024) | Calibration | Meaning-cluster uncertainty can help detect uncertainty-driven hallucination | Yes |
| S13 | Entropy Alone is Insufficient for Safe Selective Prediction (arXiv:2603.21172, 2026) | Calibration | Entropy-only abstention can fail; deployment-facing risk/coverage evaluation matters | Yes |
| S14 | SConU / adaptive conformal prediction for factuality (ACL 2025) | Calibration | Conformal-style abstention thresholds are plausible later calibration layer | Yes |
| S15 | UQ for hallucination detection survey (arXiv:2510.12040, 2025) | Calibration | Method map; supports separating uncertainty from correctness | n/a |
| S16 | Reason maintenance / JTMS | KB consistency | Justification and retraction model for dirty propagation | Yes, deterministic |
| S17 | Belief revision / model-editing consistency work (e.g. arXiv:2406.19354, 2024) | KB consistency | `supersedes` and consistency-on-update vocabulary | n/a |
| S18 | KG validation with LLMs and human-in-the-loop (2025) | KB consistency | Supports agent-proposes / human-adjudicates split for uncertain edges | Yes |
| S19 | HalluMat / contradiction graph analysis (arXiv:2512.22396, 2025) | KB consistency | Multi-stage verification and contradiction clusters as consistency signals | Yes |
| S20 | VeriEquivBench (arXiv:2510.06296, 2025) | Claim->code | Code/spec equivalence and specification-quality evaluation; formal verification still depends on spec quality | Partial, formal-method setting |
| S21 | CLEVER / VERINA (arXiv:2505.13938, 2505.23135, 2025) | Claim->code | Code, spec, and proof quality must be evaluated separately | Partial, formal-method setting |

## 3. Recommended Mechanism

Caramel already has the right levels: deterministic validation, graph propagation, and semantic judges. The hardening is to define what each level owns.

### Tier 1 - Deterministic Validators, Now

- Keep `excerpt_sha256` as a tamper/existence check.
- Add atomicity/decontextualization checks: a claim must express one independently checkable predicate with required qualifiers such as population, unit, threshold, method, and scope. Flag conjunctions or multiple predicates for splitting unless the extra clauses are necessary qualifiers.
- Add `verifiable: true|false`. A `verifiable:false` claim cannot become source-backed evidence without refactoring.
- For invariant/constraint claims, require a `non_vacuity_check`. When feasible, the generated test must fail on a violating mutant or known counterexample. If mutation is not feasible, require `non_vacuity_rationale`.

### Tier 2 - Graph Propagation, Now

- Treat `supported_by`, `derived_from`, `implemented_by`/`implements`, and `constrains` as justifications in a justification-based truth-maintenance system.
- Retractions propagate deterministically: `disputed`, `superseded`, `integrity:red`, or confirmed contradiction marks dependents dirty.
- Keep `confidence(synthesis) <= min(parent confidences)`.
- A confirmed `contradicts` edge between routed claims is gate-blocking until adjudicated.

### Tier 3 - Semantic Judges, Proposers By Default

- passage->claim: NLI/entailment verdict `support|partial|neutral|contradict`.
- claim->claim: derivation entailment checks whether a synthesis follows from its parents.
- contradiction/duplicate detection: proposer only; human confirmation required.
- claim->code: review-assist in v1 unless a formal checker or domain-specific oracle exists. S20/S21 are relevant warnings about vacuous spec/code links, but they are indirect evidence for ordinary Python claim->code checking.
- invariant->test: judge or deterministic mutation check verifies that tests are non-vacuous.

### Calibration Rule

`confidence` must not be a model self-report. Add `confidence_basis` as structured evidence:

```yaml
confidence: high                  # high | medium | low | contested
confidence_basis:
  entailment: support             # support | partial | neutral | contradict
  source_integrity: green         # green | yellow | red
  evidence_count: 2
  contradiction_scan: none_found  # none_found | draft | confirmed
  parent_confidence_floor: high   # required for synthesis
  human_signoff: false
```

Optional conformal/selective-prediction calibration can be a later layer. It should not block v1.

## 4. FINDINGS-SPEC v0.2 Delta Table

| Current v0.1 | Problem | Evidence | Proposed v0.2 | Tier | Failure prevented |
|---|---|---|---|---|---|
| `supported_by.excerpt_sha256` only | Proves quote exists, not that claim follows | S1-S4, S10 | Keep hash; add `supported_by[].entailment` with verdict, method, model, checked_at | schema-now + local/BYOK judge | Cited passage does not support claim |
| `claim` as one declarative sentence | Atomicity not enforceable; decontext can be too little or too much | S5-S9 | One independently checkable predicate with required qualifiers; add `verifiable` | validator-now + judge-later | Multi-claim files break routing |
| `kind: evidence | assumption` | No clean path for verifiable but unsupported claims | S7, S10 | `neutral` keeps claim `draft` with evidence gap; `assumption` only when intentionally proceeding without evidence | validator-now | Retrieval failure becomes design assumption |
| `confidence: high|medium|contested` | Looks like self-confidence and mixes confidence with contestedness | S12-S15 | Add structured `confidence_basis`; derive confidence from evidence record, not self-report | schema-now | Confident wrong claims treated as safe |
| `derived_from` + confidence floor | Checks parent confidence, not whether synthesis follows | S10, S17 | Add `derivation_entailment` verdict; unsupported synthesis cannot be `verified` | judge-later | Invented synthesis from real parents |
| `implemented_by` edge presence | Link exists, but code may not honor the claim | S20-S21, indirect | Add optional `honor_verdict`; v1 uses review-assist unless formal/domain oracle exists | judge-later / mini-eval | Citing the right claim while implementing it wrong |
| `constrains` for invariants | Tests may be vacuous | S20-S21, indirect | `claim_role: invariant|constraint`; require `non_vacuity_check` or `non_vacuity_rationale` | validator-now + judge | False assurance from passing trivial tests |
| `contradicts: []` | No lifecycle for proposed vs confirmed conflict | S16, S18-S19 | Inline `{id, status: draft|confirmed|rejected, proposed_by}`; confirmation human-only | schema-now; detection later | Building on contested claims |
| `status: verified` | Can be overread as world truth | current-decisions section 3; S10 | Keep term, bind it to checklist: atomic, verifiable, support verdict, confidence_basis, no confirmed contradiction | validator-now | Ambiguous trust semantics |

## 5. Schema Sketch

```yaml
---
id: F-017
type: finding
kind: evidence
claim_role: generative             # generative | invariant | constraint
claim: >
  One independently checkable domain claim with required qualifiers.
status: verified                   # draft | verified | disputed | superseded | retired
verifiable: true

supported_by:
  - id: S-004
    locator: "section 3.2, Table 2"
    excerpt_sha256: "..."
    entailment:
      verdict: support             # support | partial | neutral | contradict
      method: nli
      model: "local-or-byok-model-id"
      checked_at: "2026-06-13"

confidence: high
confidence_basis:
  entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
  parent_confidence_floor: null
  human_signoff: false

derived_from: []
derivation_entailment: null

contradicts:
  - id: F-099
    status: draft                  # draft | confirmed | rejected
    proposed_by: agent

constrains: []
implemented_by:
  - path: "src/domain_model.py"
    symbol: "compute_threshold"
    relation: implements           # implements | constrains | tests | assumes
    honor_verdict: null            # support | partial | neutral | contradict

non_vacuity_check: null            # required for invariant/constraint test claims when feasible
non_vacuity_rationale: null
assumption_risk: null
---
```

## 6. Open Questions For Architect

- Which local NLI model is accurate/cheap enough for 100-1000 findings?
- Should `confidence` remain `high|medium|low|contested`, or should `contested` move fully to contradiction/status facets?
- Should `verifiable:false` claims be stored as `convention`, `decision`, or `assumption`?
- What minimum evidence count is required for high confidence in high-risk domains?
- What is the smallest reliable mini-eval for claim->code honor checking before it can become a hard gate?
- How much mutation/non-vacuity checking is feasible without building a domain-specific testing engine?

## 7. Integration Recommendation

Accept the research direction. Do not run another broad research loop.

Before converting into RF findings:

1. Create paper digests with exact metadata and locators for S1, S3, S4, S8, S10, S13, S16, S20, and S21.
2. Write RF findings around the durable schema clusters rather than one RF per paper:
   - passage->claim entailment
   - atomicity/decontextualization/verifiability
   - evidence-based confidence and abstention
   - derivation entailment
   - contradiction lifecycle / JTMS dirty propagation
   - claim->code and invariant->test non-vacuity
3. Then update `INDEX.md` and `CONCEPTS.md`.
