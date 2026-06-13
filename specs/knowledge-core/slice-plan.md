# Slice Plan: knowledge-core P1

_Feature ID: `knowledge-core` · Version: v1 · Created: 2026-06-13_

> **Vertical slices only.** Each slice ships user-visible behavior end-to-end. No "build all models" or "build all APIs" slices.
> **Sub-tasks are NOT in this file.** Stage 06 (Step-Researcher) writes sub-tasks per slice, just-in-time.
>
> **Scope:** P1 only — Schema + Tier-1 Deterministic Validator + `verified` Checklist Gate.
> US-03 (closure router), US-05 (JTMS), US-06 (cite-or-flag), US-07 (Tier-3 judges) are P2/P3/P4;
> no P2+ criteria appear here. Operator patches honored:
> (a) excerpt-hash must recompute from local evidence, no network (E-01.10);
> (b) cite-or-flag / declared domain-critical is P3, not P1;
> (c) `non_vacuity_rationale`-only invariants surface as `review_required` friction (E-01.11).

---

## Slices

### S01: Expand the pydantic `Finding` model to the full FINDINGS-SPEC v0.2 schema

- **User-visible outcome:** `caramel validate <path>` rejects any finding file whose frontmatter is missing a required v0.2 field (e.g. `claim_role`, `verifiable`, `confidence_basis`, `namespace`, `created_at_graph`) or contains an unknown enum value, and produces a machine-readable field-level error list — replacing the skeleton's always-pass stub.
- **Eval criteria satisfied:** E-01.8 (ontology caps / unknown-type rejection), E-02.1 (partial — schema fields required for full checklist), E-02.4 (partial — `confidence` field present and typed)
- **Size:** M
- **Rigor:** standard — pure schema plumbing (pydantic v2 field/type declarations); no trust-boundary parsing beyond what safe_load already provides; no verdict path yet.
- **Dependencies:** none (deepens `model.py` skeleton stub)
- **Known risk:** The `supported_by[]` sub-object (with its nested `entailment` block) and `confidence_basis` sub-object have non-trivial nested pydantic models; field-count is large. Keep nested models flat and well-typed to avoid validator ordering surprises in pydantic v2. Low implementation risk overall.

---

### S02: Implement deterministic confidence derivation from `confidence_basis`

- **User-visible outcome:** After running `caramel validate <path>`, any finding whose stored `confidence` value disagrees with the value derived from its `confidence_basis` object (by the documented rule: `contested` if confirmed contradiction, `low` if neutral/contradict entailment or red integrity, `high` if support + green + count ≥ K_high + none_found, `medium` otherwise) is rejected with error code `confidence_not_derivable` — and a finding with a correctly-derived `confidence` passes this check.
- **Eval criteria satisfied:** E-04.1, E-04.2, E-04.3, E-04.4, E-02.4, G-08
- **Size:** S
- **Rigor:** max — this is a correctness/enforcement path: every downstream `verified`-eligibility verdict depends on confidence being derived not self-reported; a bug here silently corrupts the gate's trust signal. Also covers the `aggregate_entailment` fold (E-04.4) which is a deterministic multi-source rule that must be byte-reproducible.
- **Dependencies:** S01 (needs the full `confidence_basis` and `supported_by[].entailment` schema fields to be typed)
- **Known risk:** The `aggregate_entailment` fold priority order (`contradict` > `neutral` > `partial` > `support`) must be implemented correctly; the `K_high` default (proposed 2) must be a named config constant, not a magic literal, so it is tunable without touching validation logic. Confirm K_high=2 with operator before this slice lands.

---

### S03: Implement Tier-1 structural/field validators (evidence, entailment, verifiable, assumption)

- **User-visible outcome:** `caramel validate <path>` now enforces four structural rules that previously passed silently: (1) a `kind: evidence` finding with an empty `supported_by[]` list fails; (2) a `supported_by[]` entry missing `entailment.verdict` blocks `verified` eligibility; (3) a `verifiable: false` finding with `kind: evidence` fails with the three legal-target hints surfaced; (4) a `type: assumption` finding without `assumption_risk` or with a non-empty `supported_by[]` fails — each with a distinct error code.
- **Eval criteria satisfied:** E-01.2, E-01.3, E-01.6, E-01.9, E-01.8 (enum caps, deepened), E-02.2 (entailment-verdict drives status: `partial`/`neutral` keeps `draft`, `contradict` → `disputed`)
- **Size:** M
- **Rigor:** standard — structural predicate checks on parsed data; no trust-boundary ambiguity beyond safe_load. E-02.2 (`partial`/`neutral` verdict → draft, `contradict` → disputed) is a status-transition rule on the verdict path but its inputs are already validated schema enums at this point, so standard is appropriate.
- **Dependencies:** S01 (typed schema fields), S02 (confidence derivation must be wired before `verified`-eligibility status can be tested in E-02.2)
- **Known risk:** E-02.2 requires the validator to write or surface a status inference (it does not mutate frontmatter; it reports what status the finding *should* have given entailment — distinguish clearly between "what the file says" and "what the rules require"). Low complexity risk.

---

### S04: Implement Tier-1 atomicity validator (conjunction rejection → `split-required`)

- **User-visible outcome:** `caramel validate <path>` flags any claim string that contains a bare conjunction of two independent predicates (detected by the conjunction heuristic) with error code `split-required`, preventing that finding from being `verified`-eligible — while a single-predicate claim with required qualifiers passes.
- **Eval criteria satisfied:** E-01.5, G-03
- **Size:** S
- **Rigor:** standard — a heuristic text check (regex/linguistic rule on the claim string), not a security or verdict-correctness path. False-positive rate matters for usability but not for gate integrity (the gate still blocks; the user just splits). Escalation to Tier-3 atomicity judge is a future P4 concern.
- **Dependencies:** S01 (claim field must be a typed string from the full schema)
- **Known risk:** The conjunction heuristic must be narrow enough to avoid false positives on legitimately compound qualifier phrases (e.g. "kT_c/J = 2.269 with β = 1/8 as a consequence" is one predicate with a qualifier). Define the heuristic conservatively — bare coordinating conjunctions at the top-level predicate boundary only. Document the heuristic boundary explicitly in the slice's knowledge.md.

---

### S05: Implement `excerpt_sha256` local-recompute floor (hash tamper/existence check, no network)

- **User-visible outcome:** `caramel validate <path>` recomputes `excerpt_sha256` from the locally stored source excerpt/full-text material under the finding's `locator`; if the local evidence material is absent the validator fails with `missing_local_evidence`; if the hash does not match the frontmatter value the validator fails with `excerpt_hash_mismatch`; for paywalled PDF sources the field is optional and its absence does not fail — and the validator makes zero network calls in all cases.
- **Eval criteria satisfied:** E-01.4, E-01.10, G-01 (hash-match pass case), G-02 (hash-mismatch fail case), G-13 (stale/missing evidence detected without network call)
- **Size:** M
- **Rigor:** max — this is a trust-boundary input: the hash floor is the tamper/existence proof that cited evidence is real and local; allowing a network fetch here would break the Kage stale-evidence guarantee and enable supply-chain attacks where a remote source is modified after the finding was written. The "no network call" assertion must be enforced in the test (assert no socket, per eval-spec security check). Also: `implemented_by.path` / source locator must be constrained to within the project root to prevent path traversal (eval-spec security check).
- **Dependencies:** S01 (source `id` and `locator` fields typed; `excerpt_sha256` field typed), S03 (HTML vs PDF source type distinction needed to apply the optional/required split)
- **Known risk:** Locating the locally stored excerpt under a `locator` string (e.g. `§3.2, Table 2`) requires a convention for how source files store passage text. This convention must be defined in this slice (or confirmed from existing source file format) before implementation. If the S-*.md body convention is under-specified, the slice will need to resolve it — flag to Step-Researcher.

---

### S06: Implement Tier-1 non-vacuity validators and the full `verified`-eligibility checklist gate

- **User-visible outcome:** (1) `caramel validate <path>` on a `claim_role: invariant` or `claim_role: constraint` finding without either `non_vacuity_check` or `non_vacuity_rationale` fails with `invariant_non_vacuity_missing`; a rationale-only invariant passes validation but is annotated `review_required` in the error/warning list, making clear it cannot serve as mechanically non-vacuous proof evidence. (2) `caramel gate verify <id>` runs the full 7-item `verified`-eligibility checklist (atomic ∧ verifiable ∧ all `support` entailment ∧ `confidence_basis` populated ∧ no confirmed contradiction ∧ synthesis⇒derivation support ∧ confidence matches derived) and returns a machine-readable list of failing items — the verdict is computed by code, not a prompt.
- **Eval criteria satisfied:** E-01.7, E-01.11, E-02.1, E-02.3, G-05 (non-vacuity missing fail)
- **Size:** M
- **Rigor:** max — the `gate verify` verdict path and `verified`-eligibility checklist are enforcement/correctness paths: errors here silently promote findings to `verified` that should not be, corrupting every downstream cite-or-flag enforcement. The `review_required` surface for rationale-only invariants (E-01.11) must be correct so that rationale-only fallbacks are never confused with mechanically-checked non-vacuity.
- **Dependencies:** S01, S02, S03, S04, S05 — the gate's checklist aggregates all prior Tier-1 rule outcomes; it can only be correct once all individual checks are in place.
- **Known risk:** The "7-item checklist" includes the synthesis⇒derivation support item, which requires `derivation_entailment` verdict when `kind: synthesis`. For P1 (no Tier-3 judge yet) a synthesis finding without `derivation_entailment` must be kept `draft` but not outright fail the checklist as an error (it fails the `verified`-eligibility item, not the structural schema). The distinction between "gate ineligible" and "structurally invalid" must be modeled precisely in `GateResult` vs `ValidationResult` to avoid conflating schema errors with gate failures.

---

### S07: Wire CLI commands, golden-case corpus tests, and performance budget

- **User-visible outcome:** A researcher can run `caramel validate <path>` and `caramel gate verify <id>` against any finding file and get a structured exit-code + error-list verdict; the five P1 golden cases (G-01 correct-hash pass, G-02 hash-mismatch fail, G-03 conjunction split-required, G-05 non-vacuity missing fail, G-08 confidence-not-derivable fail) all pass as pytest integration tests; and `validate` on a synthetic 1000-finding corpus completes in under 2 seconds with zero network or LLM calls asserted.
- **Eval criteria satisfied:** E-01.1 (exit code wiring), G-01, G-02, G-03, G-05, G-08, R-01 (regression harness seeded), performance budget (< 2 s / 1000 findings, 0 network/LLM calls)
- **Size:** M
- **Rigor:** standard — CLI wiring and test fixture authoring; no new logic invented here, only the existing validators composed under Typer sub-commands and exercised against real fixture files. The performance assertion (no network, no LLM) re-uses the socket-assertion pattern from S05 and is standard test hygiene.
- **Dependencies:** S01 through S06 (all Tier-1 validators and the gate must be real before golden cases can be asserted end-to-end)
- **Known risk:** The G-04 tobramycin golden case (non-vacuity with live mutant) requires expert confirmation of the V2 < 50 L bound before it can be a fixed golden value — it is deferred to P2 routing tests where the `invariant set` membership is tested. G-09, G-12 (routing set partition) and G-13 (stale-evidence in route) are P2 because they require the Tier-2 closure router. G-06, G-07 (JTMS) and G-10, G-11 (cite-or-flag) are P2/P3. Only G-01, G-02, G-03, G-05, G-08 are deterministic Tier-1-only and belong in P1.

---

## Ordering rationale

- **Why S01 first:** The full pydantic schema is the prerequisite for every subsequent slice. Until `supported_by[]`, `confidence_basis`, `claim_role`, `verifiable`, and `non_vacuity_check` are typed fields, no Tier-1 rule can address them. It is also the smallest behavior delta with a clear test: a field-missing finding fails schema validation.
- **Why S02 (confidence derivation) second:** Confidence derivation is a pure function of `confidence_basis` fields established in S01. Delivering it early means every subsequent validator can cross-check derived vs stored confidence as a free correctness signal. It is also S (smallest real logic slice) and its test corpus (G-08, E-04.x) is self-contained.
- **Why S03 (structural validators) third:** The evidence/verifiable/assumption rules operate on the schema fields from S01 and need the entailment verdict type (established in S01). Placing S03 before the atomicity and hash slices keeps the dependency fan-in manageable.
- **Why S04 (atomicity) fourth:** The conjunction heuristic is independent of S03 (it only needs the `claim` string) but is logically sequenced after structural validators because the `split-required` flag feeds into the `verified`-eligibility gate in S06.
- **Why S05 (hash floor) fifth:** The local-recompute floor needs the source type distinction (HTML required / PDF optional) that S03 establishes for the `kind: evidence` + source relationship. S05 is the highest-rigor slice (trust boundary) and benefits from S01–S03 having settled the schema.
- **Why S06 (non-vacuity + gate) sixth:** The `gate verify` checklist aggregates outputs from all prior slices. It cannot be correct until S01–S05 are all wired. This is the last logic slice and the most correctness-critical.
- **Why S07 (CLI + golden cases) last:** It invents no new logic; it is integration glue, fixture authoring, and performance assertion. Placing it last means all validators are real when the golden cases run, and the exit-code wiring only needs to be done once.

---

## Coverage check

Every P1 criterion in `eval-spec.md` maps to at least one slice.

| Eval criterion ID | Satisfied by slice |
|---|---|
| E-01.1 | S07 |
| E-01.2 | S03 |
| E-01.3 | S03 |
| E-01.4 | S05 |
| E-01.5 | S04 |
| E-01.6 | S03 |
| E-01.7 | S06 |
| E-01.8 | S01, S03 |
| E-01.9 | S03 |
| E-01.10 | S05 |
| E-01.11 | S06 |
| E-02.1 | S06 (full checklist integration); S01 (schema fields), S03 (partial) |
| E-02.2 | S03 |
| E-02.3 | S06 |
| E-02.4 | S02, S06 |
| E-04.1 | S02 |
| E-04.2 | S02 |
| E-04.3 | S02 |
| E-04.4 | S02 |
| G-01 | S05, S07 |
| G-02 | S05, S07 |
| G-03 | S04, S07 |
| G-05 | S06, S07 |
| G-08 | S02, S07 |
| R-01 (regression harness seeded) | S07 |
| Performance budget (< 2 s / 1000 findings, 0 net/LLM) | S07 |

**Uncovered P1 criteria:** none. All E-01.x, E-02.x, E-04.x criteria and P1 golden cases are covered.

**Out-of-scope (P2/P3/P4 — noted for clarity, not flagged as gaps):**
- E-03.x (US-03, closure router) — P2
- E-05.x (US-05, JTMS) — P2
- E-06.x (US-06, cite-or-flag gate) — P3
- E-07.x (US-07, Tier-3 judges) — P4
- G-04, G-06, G-07, G-09–G-13 — P2/P3

---

## Risks and unknowns

- **Highest-risk slice:** S05 — the local-recompute floor has the most underspecified convention (how does a locator string like `§3.2, Table 2` map to a passage in S-*.md body?). If the S-*.md passage storage format is not yet defined, this slice must define it, which makes it scope-larger than the others. A wrong convention here would invalidate G-01/G-02 and break the Kage stale-evidence guarantee.
- **Second-highest-risk slice:** S06 — the "gate-ineligible vs structurally-invalid" distinction is a design boundary that, if blurred, will cause false exits in the CLI and confuse the reviewer. The separation between `ValidationResult.errors` and `GateResult.failing_items` must be precise.
- **Assumption we're making that could be wrong:** The locator-to-passage mapping convention already exists (or is trivially derivable from the existing S-*.md format). If it does not, S05 grows to define it and may need to split. Step-Researcher for S05 should confirm this before implementation begins.
- **K_high default:** Proposed as 2. The operator must confirm this before S02 lands; if K_high is changed later it is a one-line config constant change with no structural impact.
- **G-04 tobramycin bound:** Marked TBD (expert confirmation required). Deferred to P2 where the invariant-set routing is tested. Does not block any P1 slice.

---

## Re-plan triggers

This plan will be re-run if any of the following happens after a slice lands:

- A handoff reveals that the locator→passage convention requires a new source file format (S05 scope change).
- The "gate-ineligible vs structurally-invalid" distinction in S06 requires a data-model refactor that invalidates S01's schema decisions.
- Eval criteria cannot be met by the remaining slices as-planned.
- The user changes a decision in `specs/current-decisions.md` that affects the confidence derivation rule, K_high, or the non-vacuity rationale policy.

Versioned copies: `slice-plan.v1.md`, `slice-plan.v2.md` — the current file is always `slice-plan.md`.

---

## Links

- Requirements: `specs/knowledge-core/requirements.md`
- Design: `specs/knowledge-core/design.md`
- Eval spec: `specs/knowledge-core/eval-spec.md`
- Phase plan: `specs/knowledge-core/phase-plan.md`
- Walking skeleton: `specs/knowledge-core/walking-skeleton.md`
- Plain-language status page (derived; for the operator): `specs/knowledge-core/STATUS.md`
- Latest handoff: `specs/knowledge-core/slices/[N]/handoff.md` (none yet)
