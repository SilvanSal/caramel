# Step Spec: Slice S01

_Feature: knowledge-core · Slice: S01 · Created: 2026-06-13_

## User-visible outcome

`caramel validate <path>` rejects any finding file whose frontmatter is missing a required v0.2 field (e.g. `claim_role`, `verifiable`, `confidence_basis`, `namespace`, `created_at_graph`) or contains an unknown enum value, and produces a machine-readable field-level error list — replacing the skeleton's always-pass stub.

## Eval criteria this step satisfies

Copied verbatim from `eval-spec.md`:

- **E-01.8** — Unknown node type / edge type / provenance kind fails (ontology caps) | unit test | `test_ontology_caps_reject_unknown_types` | 6/6/5 caps
- **E-02.1** (partial — schema fields only) — `verified`-eligible iff atomic ∧ verifiable ∧ all `support` ∧ basis populated ∧ no confirmed-contradiction ∧ (synthesis⇒derivation support) | integration test | `test_verified_eligibility_full_checklist` | S01 owns: schema fields present and typed so checklist can address them (full checklist integration is S06)
- **E-02.4** (partial — `confidence` field present and typed) — Finding whose stored `confidence` ≠ derived value fails validation | unit test | `test_stored_confidence_must_match_derived` | S01 owns: field typed as enum; derivation logic is S02

## Rigor

`standard` — pure schema plumbing (pydantic v2 field/type declarations); separate RED then GREEN commits required.

## Sub-tasks (TDD pairs)

### T1 (RED) — Schema round-trip and enum rejection (E-01.8)

- [ ] **T1 (RED):** Write `tests/test_model.py` with the following failing tests:
  - `test_ontology_caps_reject_unknown_types`: construct a `Finding` dict with `type="trap"` (valid), then with `type="unknown_node"` (invalid); assert `ValidationError` raised for invalid; assert no error for all 6 valid node types (`finding`, `source`, `decision`, `assumption`, `artifact`, `trap`), all 5 valid `kind` values (`evidence`, `synthesis`, `decision`, `assumption`, `convention`), and all 3 valid `claim_role` values (`generative`, `invariant`, `constraint`). Confirm unknown values raise `ValidationError`.
  - `test_finding_schema_round_trip`: parse a fully-populated minimal-valid v0.2 frontmatter dict into `Finding` and assert all top-level fields are accessible with correct types (id is str, verifiable is bool, confidence is `ConfidenceLevel` enum, status is `StatusEnum`, etc.).
  - `test_required_fields_missing_raises`: omit each required field one at a time from a minimal valid dict; assert `ValidationError` is raised and `errors()` contains a `loc` tuple naming the missing field.
  - `test_optional_fields_absent_is_valid`: construct `Finding` with only required fields set; assert no error (optional fields default to `None` or `[]`).

  Run → expect FAIL (models not yet expanded beyond skeleton).

### T2 (GREEN) — Implement full v0.2 pydantic models (E-01.8)

- [ ] **T2 (GREEN):** Expand `src/caramel/model.py` to replace the skeleton with the full v0.2 schema. Satisfies T1. Required additions:

  **Enums (replace bare `str` fields):**
  - `NodeType`: `finding | source | decision | assumption | artifact | trap` (6 caps — E-01.8)
  - `KindEnum`: `evidence | synthesis | decision | assumption | convention` (5 provenance kinds — E-01.8)
  - `ClaimRole`: `generative | invariant | constraint`
  - `StatusEnum`: `draft | verified | disputed | superseded | retired`
  - `ConfidenceLevel`: `high | medium | low | contested`
  - `NamespaceEnum`: `build | product`
  - `EntailmentVerdict`: `support | partial | neutral | contradict`
  - `SourceIntegrity`: `green | yellow | red`
  - `EvidenceCount` — plain `int`, not an enum
  - `ContradictionScan`: `none_found | draft | confirmed`
  - `ImplementedByRelation`: `implements | constrains | tests | assumes`
  - `ContradictionStatus`: `draft | confirmed | rejected`

  **Nested models:**
  - `Entailment(BaseModel)`: `verdict: EntailmentVerdict`, `method: str | None = None`, `model: str | None = None`, `checked_at: str | None = None`
  - `SupportedBy(BaseModel)`: `id: str`, `locator: str`, `excerpt_sha256: str | None = None`, `entailment: Entailment | None = None`
  - `ConfidenceBasis(BaseModel)`: `aggregate_entailment: EntailmentVerdict | None = None`, `source_integrity: SourceIntegrity`, `evidence_count: int`, `contradiction_scan: ContradictionScan`, `parent_confidence_floor: ConfidenceLevel | None = None`, `human_signoff: bool = False`
  - `ImplementedBy(BaseModel)`: `path: str`, `symbol: str`, `relation: ImplementedByRelation`, `honor_verdict: EntailmentVerdict | None = None`
  - `ContradictsEdge(BaseModel)`: `id: str`, `status: ContradictionStatus`, `proposed_by: str | None = None`
  - `DerivationEntailment(BaseModel)`: `verdict: EntailmentVerdict`, `method: str | None = None`, `checked_at: str | None = None`
  - `NonVacuityCheck(BaseModel)`: `result: str | None = None`, `method: str | None = None`, `checked_at: str | None = None`

  **`Source(BaseModel)`** (v0.1 entity, typed):
  - `id: str`, `citation: str`, `doi: str | None = None`, `retrieved_at: str | None = None`, `integrity: SourceIntegrity`, `full_text_ingested: bool = False`

  **`Finding(BaseModel)` full v0.2 fields:**

  | Field | Type | Required? |
  |---|---|---|
  | `id` | `str` | required |
  | `type` | `NodeType` | required |
  | `kind` | `KindEnum` | required |
  | `claim_role` | `ClaimRole` | required |
  | `claim` | `str` | required |
  | `verifiable` | `bool` | required |
  | `status` | `StatusEnum` | required |
  | `confidence` | `ConfidenceLevel \| None` | optional (None allowed for draft) |
  | `confidence_basis` | `ConfidenceBasis \| None` | optional |
  | `supported_by` | `list[SupportedBy]` | `= Field(default_factory=list)` |
  | `derived_from` | `list[str]` | `= Field(default_factory=list)` |
  | `derivation_entailment` | `DerivationEntailment \| None` | `= None` |
  | `contradicts` | `list[ContradictsEdge]` | `= Field(default_factory=list)` |
  | `constrains` | `list[str]` | `= Field(default_factory=list)` |
  | `implemented_by` | `list[ImplementedBy]` | `= Field(default_factory=list)` |
  | `supersedes` | `str \| None` | `= None` |
  | `non_vacuity_check` | `NonVacuityCheck \| None` | `= None` |
  | `non_vacuity_rationale` | `str \| None` | `= None` |
  | `decision_ref` | `str \| None` | `= None` |
  | `assumption_risk` | `str \| None` | `= None` |
  | `namespace` | `NamespaceEnum` | required |
  | `created_at_graph` | `str` | required |
  | `last_reviewed` | `str \| None` | `= None` |

  Use `model_config = ConfigDict(use_enum_values=False)` so enum members are preserved (not coerced to their string values) — this keeps type checking sound at runtime. Pydantic v2 accepts both the enum member and the string value for Enum fields by default.

  Run T1 tests → expect PASS.

### T3 (RED) — Level-1 required-field cross-field validators (partial E-02.1, partial E-01.8)

- [ ] **T3 (RED):** Add the following tests to `tests/test_model.py`:
  - `test_evidence_kind_requires_nonempty_supported_by`: build a `Finding` with `kind=KindEnum.evidence` and `supported_by=[]`; assert `ValidationError` raised with an error whose `loc` contains `"supported_by"` or whose `msg` mentions `"supported_by"`.
  - `test_synthesis_kind_requires_nonempty_derived_from`: build a `Finding` with `kind=KindEnum.synthesis` and `derived_from=[]`; assert `ValidationError`.
  - `test_decision_kind_requires_decision_ref`: build a `Finding` with `kind=KindEnum.decision` and `decision_ref=None`; assert `ValidationError`.
  - `test_assumption_type_requires_risk_and_no_evidence`: build a `Finding` with `type=NodeType.assumption` and `assumption_risk=None`; assert `ValidationError`. Build a `Finding` with `type=NodeType.assumption`, `assumption_risk="high risk"`, and `supported_by=[SupportedBy(...)]`; assert `ValidationError` (non-empty `supported_by` forbidden).
  - `test_verifiable_false_cannot_be_evidence`: build a `Finding` with `verifiable=False` and `kind=KindEnum.evidence`; assert `ValidationError` with message referencing the three legal alternatives (`decision`, `convention`, `assumption`).

  Run → expect FAIL (validators not yet implemented).

### T4 (GREEN) — Implement Level-1 model validators (partial E-02.1)

- [ ] **T4 (GREEN):** Add `model_validator(mode="after")` to `Finding` in `src/caramel/model.py`. Satisfies T3. Implement the following cross-field rules as a single `@model_validator(mode="after")` method named `_check_level1_rules`:

  ```python
  from typing_extensions import Self
  from pydantic import model_validator

  @model_validator(mode="after")
  def _check_level1_rules(self) -> Self:
      errors = []
      if self.kind == KindEnum.evidence and not self.supported_by:
          errors.append("kind 'evidence' requires non-empty supported_by[]")
      if self.kind == KindEnum.synthesis and not self.derived_from:
          errors.append("kind 'synthesis' requires non-empty derived_from[]")
      if self.kind == KindEnum.decision and self.decision_ref is None:
          errors.append("kind 'decision' requires decision_ref")
      if self.type == NodeType.assumption:
          if self.assumption_risk is None:
              errors.append("type 'assumption' requires assumption_risk")
          if self.supported_by:
              errors.append("type 'assumption' must have empty supported_by[]")
      if not self.verifiable and self.kind == KindEnum.evidence:
          errors.append(
              "verifiable:false cannot be kind 'evidence'; "
              "legal alternatives: kind 'decision', 'convention', or type 'assumption'"
          )
      if errors:
          raise ValueError("; ".join(errors))
      return self
  ```

  Note: `model_validator(mode="after")` runs after all field validators; raising `ValueError` inside it surfaces as a `value_error` entry in `ValidationError.errors()` with `loc=()` (root). This is intentional — these are cross-field rules, not single-field errors.

  Run T3 tests → expect PASS. Re-run T1 tests → no regressions.

### T5 (RED) — `confidence` field typed and `Source` model wired (partial E-02.4)

- [ ] **T5 (RED):** Add to `tests/test_model.py`:
  - `test_confidence_field_typed_as_enum`: build a `Finding` with `confidence="invalid_value"`; assert `ValidationError` listing `confidence` in `loc`.
  - `test_confidence_accepts_all_valid_values`: for each of `high`, `medium`, `low`, `contested` build a valid `Finding`; assert no error.
  - `test_source_model_round_trip`: build a `Source` with required fields; assert round-trip to dict and back produces identical object.
  - `test_source_integrity_enum_rejection`: build a `Source` with `integrity="unknown"`; assert `ValidationError`.

  Run → expect FAIL (confidence is `str` in skeleton; `Source` model does not exist yet).

### T6 (GREEN) — Wire `confidence` typing and `Source` model (partial E-02.4)

- [ ] **T6 (GREEN):** `confidence` field in `Finding` is already typed as `ConfidenceLevel | None` by T2. `Source` model is already added by T2. Confirm both models are importable from `src/caramel/model.py` and that T5 tests pass. No new code should be needed if T2 was implemented correctly; this sub-task is a confirmation commit. If any gap from T2 exists, fix it here.

  Run T5 tests → expect PASS. Run full `pytest tests/test_model.py` → all green.

### T7 (RED) — Frontmatter → model parse integration (E-01.8, schema round-trip)

- [ ] **T7 (RED):** Add to `tests/test_model.py` (or a new `tests/test_parse.py`):
  - `test_frontmatter_to_finding_parses_valid_yaml`: write a minimal valid v0.2 YAML frontmatter string (all required fields present, valid enum strings); parse with `python-frontmatter`'s `loads()`, extract the metadata dict, call `Finding(**metadata)`; assert no error and `finding.id == "F-test-001"`.
  - `test_frontmatter_unknown_enum_raises`: write a YAML frontmatter string with `kind: unknown_kind`; parse frontmatter, call `Finding(**metadata)`; assert `ValidationError` whose errors contain a `loc` including `"kind"`.
  - `test_frontmatter_missing_required_field_raises`: write YAML missing `claim_role`; call `Finding(**metadata)`; assert `ValidationError` with `"claim_role"` in a `loc` tuple.

  Run → expect FAIL (frontmatter parse path not tested yet; also confirms the full schema is needed).

### T8 (GREEN) — Confirm frontmatter parse path (E-01.8)

- [ ] **T8 (GREEN):** The frontmatter parse itself needs no new application code (python-frontmatter + pydantic already compose). Add a test fixture file `tests/fixtures/F-valid-v02.md` with a minimal complete v0.2 frontmatter block used by T7 tests. Confirm all T7 tests pass.

  Run full `pytest` → all green.

## Files expected to be touched

- `src/caramel/model.py` — modify (replace skeleton with full v0.2 models + enums)
- `tests/test_model.py` — create (all unit tests for this slice)
- `tests/test_parse.py` — create (frontmatter integration tests, T7/T8)
- `tests/fixtures/F-valid-v02.md` — create (test fixture: minimal valid v0.2 frontmatter)

## Out of scope (do NOT touch)

- `src/caramel/validate.py` — Tier-1 validator stub; will be deepened in S03. S01 owns the pydantic schema only. The schema raises `ValidationError`; the validator's error-list format is S03+S07.
- `src/caramel/gate.py` — gate stub; S06 owns it.
- `src/caramel/graph.py` — graph builder; no edge types wired until S03/S07.
- `src/caramel/cli.py` — CLI wiring; S07 owns exit-code and structured output.
- Confidence derivation algorithm — S02. S01 adds the `confidence` field and `confidence_basis` sub-model as typed schema; it does NOT implement the derivation rule or the mismatch check (E-04.x, E-02.4 full).
- Atomicity heuristic — S04.
- `excerpt_sha256` local-recompute logic — S05.
- Non-vacuity enforcement logic — S06.
- Gate checklist aggregation — S06.
- JTMS / closure router — P2.
- Tier-3 judge / entailment proposer — P2/P4.

## Done definition

This step is done when:
- [ ] All TDD pairs committed — RED then GREEN as separate commits at `standard` rigor
- [ ] Every RED commit has a confirmed test failure (pytest shows FAILED)
- [ ] Every GREEN commit has those tests passing plus no regressions in the existing skeleton tests
- [ ] `test_ontology_caps_reject_unknown_types` passes (E-01.8)
- [ ] `test_finding_schema_round_trip` passes (schema completeness)
- [ ] `test_required_fields_missing_raises` passes (required-field enforcement)
- [ ] `test_evidence_kind_requires_nonempty_supported_by` passes (level-1 rule)
- [ ] `test_synthesis_kind_requires_nonempty_derived_from` passes (level-1 rule)
- [ ] `test_decision_kind_requires_decision_ref` passes (level-1 rule)
- [ ] `test_assumption_type_requires_risk_and_no_evidence` passes (level-1 rule)
- [ ] `test_verifiable_false_cannot_be_evidence` passes (level-1 rule)
- [ ] `test_confidence_field_typed_as_enum` passes (E-02.4 partial)
- [ ] `test_frontmatter_to_finding_parses_valid_yaml` passes (round-trip)
- [ ] `test_frontmatter_unknown_enum_raises` passes (E-01.8)
- [ ] Full `pytest` suite green (including existing skeleton tests)
- [ ] No new `mypy` errors on `src/caramel/model.py`
- [ ] No new `ruff` lint errors
- [ ] Commits follow format: `test: <desc> (red)` / `feat: <desc> (green)`

## Links

- Slice plan: `specs/knowledge-core/slice-plan.md`
- Knowledge for this step: `specs/knowledge-core/slices/01/knowledge.md`
- Design (data model section): `specs/knowledge-core/design.md` § "Data model — FINDINGS-SPEC v0.2"
- Eval spec: `specs/knowledge-core/eval-spec.md`
- Walking skeleton baseline: `specs/knowledge-core/walking-skeleton.md`
- No previous handoff (S01 is first slice)
