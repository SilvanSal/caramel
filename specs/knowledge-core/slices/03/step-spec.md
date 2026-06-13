# Step Spec: Slice S03

_Feature: knowledge-core · Slice: S03 · Created: 2026-06-13_

## User-visible outcome

`caramel validate <path>` now enforces the entailment/status structural rules that previously
passed silently: (1) a `status: verified` `kind: evidence` finding whose `supported_by[]`
contains an entry without an `entailment.verdict` is rejected (`missing_entailment_verdict`) —
it is not `verified`-eligible; (2) a finding declaring `status: verified` whose entailment
verdicts imply a different status is rejected (`status_not_justified`), because a `partial`/
`neutral` verdict keeps a finding `draft` and a `contradict` verdict makes it `disputed`. The
already-schema-enforced evidence/verifiable/assumption rules (from S01) are confirmed under
their canonical eval-spec test names.

## Eval criteria this step satisfies

Copied verbatim from `eval-spec.md`:

- **E-01.2** — `kind: evidence` with empty `supported_by[]` fails | unit test | `test_evidence_requires_supported_by` | (already enforced by S01 Level-1 schema rule; confirmed here under the canonical name)
- **E-01.3** — `supported_by[]` entry missing `entailment.verdict` blocks `verified` eligibility | unit test | `test_evidence_requires_entailment_verdict_for_verified` | RF-016
- **E-01.6** — `verifiable:false` + `kind:evidence` fails; legal targets surfaced | unit test | `test_unverifiable_cannot_be_evidence` | RF-017 (already enforced by S01; confirmed here)
- **E-01.9** — `type: assumption` requires `assumption_risk` and empty `supported_by` | unit test | `test_assumption_requires_risk_and_no_evidence` | (already enforced by S01; confirmed here)
- **E-02.2** — Any `entailment.verdict` of `partial`/`neutral` keeps finding `draft`; `contradict` → `disputed` | unit test | `test_entailment_verdict_drives_status` |

## Rigor

`standard` — structural predicate checks on already-validated schema enums; no trust-boundary
parsing beyond what `safe_load` provides; no network, no I/O. E-02.2 is a status-transition rule
but its inputs are validated enums. Single RED then GREEN commit per TDD pair is sufficient
(no max-rigor adversarial split required).

## Reconciliation with S01 (important — read before coding)

S01's `Finding._check_level1_rules` model_validator **already enforces** E-01.2, E-01.6, E-01.9
as construction-time `ValidationError`s (and tests them under S01-internal names:
`test_evidence_kind_requires_nonempty_supported_by`, `test_verifiable_false_cannot_be_evidence`,
`test_assumption_type_requires_risk_and_no_evidence`). **Do NOT duplicate that logic in the
validator** — a violating finding cannot even be constructed, so a validator-layer re-check would
be dead code. S03's job for those three is only to add the **eval-spec-canonical-named** tests
that assert the same behavior, so the eval criteria are traceable by their official names. The
**new** logic S03 adds is E-01.3 and E-02.2 (entailment-verdict presence + status inference).

## Scope guards (explicit — do NOT implement here)

- **Difficult-source / human-check extraction metadata** (the `831390f` requirements/design
  addition: `source_format`, `extraction_confidence`, `locator_ambiguity`, `human_checked`,
  review-required-on-hard-source). **Deferred to S05 (source-handling) or a later slice** per
  operator instruction 2026-06-13. S03 does not touch source metadata, so folding it in would be
  scope creep. Logged in `knowledge.md`; flagged as a slice-plan re-plan note for S05.
- The full `verified`-eligibility **checklist gate** (`gate verify`) remains **S06**. S03 emits
  the structural error signals that S06's gate will later aggregate; it does not build the gate.
- Atomicity (S04), `excerpt_sha256` floor (S05), non-vacuity (S06) stay stubbed.

## Sub-tasks (TDD pairs)

### T1 (RED) — entailment-verdict presence blocks verified eligibility (E-01.3)

- [ ] **T1 (RED):** `tests/test_structural.py::test_evidence_requires_entailment_verdict_for_verified`:
  - a `status: verified`, `kind: evidence` finding with a `supported_by[]` entry whose
    `entailment` is `None` (or whose `entailment.verdict` is absent) → `check_structural` returns
    an error containing `missing_entailment_verdict`.
  - the same finding as `status: draft` → **no** `missing_entailment_verdict` error (a draft may
    legitimately lack verdicts; it is simply not yet eligible).
  - a `status: verified` evidence finding whose every `supported_by` entry carries
    `entailment.verdict: support` → no `missing_entailment_verdict` error.

  Run → expect FAIL (`caramel.structural` does not exist).

### T2 (GREEN) — implement entailment-verdict eligibility check (E-01.3)

- [ ] **T2 (GREEN):** Add `src/caramel/structural.py::check_structural(finding) -> list[str]`
  with the E-01.3 rule. Error code literal: `missing_entailment_verdict`.

### T3 (RED) — status inference drives status (E-02.2)

- [ ] **T3 (RED):** Add to `tests/test_structural.py`:
  - `test_entailment_verdict_drives_status`: `infer_status` returns `disputed` when any verdict
    is `contradict`; `draft` when any verdict is `partial`/`neutral` (and none `contradict`);
    and leaves a finding's status unchanged when all verdicts are `support` (or none present).
    Plus: a finding declaring `status: verified` with a `neutral` (or `contradict`) verdict →
    `check_structural` returns a `status_not_justified` error naming the inferred status.

  Run → expect FAIL (`infer_status` not implemented; status check absent).

### T4 (GREEN) — implement status inference + over-claim check (E-02.2)

- [ ] **T4 (GREEN):** Add `src/caramel/structural.py::infer_status(finding) -> StatusEnum`
  (pure: `contradict`→`disputed`; else `partial`/`neutral`→`draft`; else unchanged). Extend
  `check_structural` so a `status: verified` finding whose `infer_status` ≠ `verified` yields
  `status_not_justified: declared 'verified' but entailment implies '<inferred>'`. Wire
  `check_structural` into `src/caramel/validate.py` alongside `check_confidence`.

### T5 (RED+GREEN) — canonical-named confirmations for S01-enforced rules (E-01.2, E-01.6, E-01.9)

- [ ] **T5:** Add three thin tests to `tests/test_structural.py` asserting the S01 schema
  behavior under the eval-spec canonical names: `test_evidence_requires_supported_by` (E-01.2),
  `test_unverifiable_cannot_be_evidence` (E-01.6), `test_assumption_requires_risk_and_no_evidence`
  (E-01.9) — each asserts `ValidationError` on construction. (These pass immediately against the
  existing S01 schema; group them in one commit, no separate RED needed since the behavior
  already ships.)

## Files this step will touch

- `src/caramel/structural.py` (new) — `infer_status`, `check_structural`
- `src/caramel/validate.py` (modify) — wire `check_structural`
- `tests/test_structural.py` (new) — E-01.2/.3/.6/.9, E-02.2
- `tests/fixtures/F-verified-no-entailment.md` (new) — E-01.3 end-to-end fixture

## Definition of done

- All named tests above pass; full suite green (S01 16 + S02 9 + S03 new).
- `caramel validate tests/fixtures/F-verified-no-entailment.md` exits non-zero with
  `missing_entailment_verdict`.
- No source-extraction metadata added (deferred to S05). No duplication of S01's Level-1 logic.
- `infer_status` is pure (no I/O, no mutation of the finding/frontmatter).
- `test-run.md` + `touched-files.txt` written.
