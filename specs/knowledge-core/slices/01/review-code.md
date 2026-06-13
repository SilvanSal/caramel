# Code Review — Slice S01

_Reviewer: Code-Reviewer subagent · Date: 2026-06-13 · Base range: d2dd421..0046a8a_

## Verdict

**pass-with-notes**

All named-test presence checks pass. All eval-spec criteria S01 owns have a named test in the diff and in the passing test-run. TDD commit discipline held with one acknowledged deviation (T1–T6 folded into two commits; judgment: substance held — see §4 below). The implementation matches the step-spec file list exactly. Three warn-level issues and two nit-level issues are noted below; none are blockers.

---

## Issue list

### 1. (warn) GREEN commit (9464125) touches `tests/test_model.py`

**File:** `tests/test_model.py` (modified in commit `9464125`)

**Detail:** The GREEN `feat(S01)` commit modifies 3 lines of the RED test file. The change adds `d["kind"] = "assumption"` to fix a bug in the `test_ontology_caps_reject_unknown_types` loop that the RED commit introduced incorrectly. Per best-practices §Commit messages and §TDD discipline, a GREEN commit must contain only implementation additions; test edits belong in a RED (or fixup-RED) commit. The fix is semantically correct (the assertion itself still tests the right behaviour), but the commit discipline is breached.

**Suggested fix:** The repair should have been a second RED commit (`test(S01): fix assumption loop in test_ontology_caps_reject_unknown_types (red — corrected)`) before the GREEN commit, or the original RED should have been self-consistent.

### 2. (warn) `_minimal_finding` helper returns a dict that already satisfies the `evidence` Level-1 rule

**File:** `tests/test_model.py` (lines ~428–441)

**Detail:** The baseline dict always includes `supported_by=[{"id": "S-001", "locator": "§3.2"}]`. Most tests that exercise non-evidence kinds must manually `.pop("supported_by", None)` or pass `supported_by=[]`. This is error-prone: a future test that forgets the pop will silently pass the evidence-kind cross-field rule, masking missing assertions. The `_minimal_finding` helper's default should either use `kind="convention"` (no supported_by needed) so the baseline is kind-neutral, or the helper should accept no default for `kind`/`supported_by`, forcing each test to be explicit.

**Suggested fix:**
```python
def _minimal_finding(**overrides: object) -> dict:
    base: dict = {
        "id": "F-test-001",
        "type": "finding",
        "kind": "convention",      # kind-neutral: no supported_by or decision_ref required
        "claim_role": "generative",
        "claim": "The Courant number must be <= 1 for explicit Euler stability.",
        "verifiable": True,
        "status": "draft",
        "namespace": "build",
        "created_at_graph": "2026-06-13",
    }
    base.update(overrides)
    return base
```
(Tests that need `kind=evidence` pass it explicitly via `_minimal_finding(kind="evidence", supported_by=[...])`)

### 3. (warn) Two pydantic import statements in `model.py` (not merged)

**File:** `src/caramel/model.py` (lines ~91–96 in the diff)

**Detail:** The diff adds two separate `from pydantic import ...` lines:
```python
from pydantic import BaseModel, ConfigDict, Field
from typing_extensions import Self
from pydantic import model_validator
```
`model_validator` should be merged into the first `from pydantic import` line. Per code-style §Import ordering, duplicate import lines from the same package are a style violation and would be flagged by `isort`/`ruff`.

**Suggested fix:**
```python
from pydantic import BaseModel, ConfigDict, Field, model_validator
from typing_extensions import Self
```

### 4. (nit) In-function import in `test_finding_schema_round_trip`

**File:** `tests/test_model.py` (line ~561 in the diff)

**Detail:**
```python
from caramel.model import ConfidenceBasis
```
appears inside the test method body. `ConfidenceBasis` is already imported at the module level (line ~407 in the diff). The inline import is redundant dead code.

### 5. (nit) `test_optional_fields_absent_is_valid` asserts `supported_by` is non-empty despite the test name

**File:** `tests/test_model.py` (lines ~600–617 in the diff)

**Detail:** The test is named "optional fields absent is valid" but the dict still includes `supported_by=[{"id": "S-001", "locator": "§3.2"}]` (required by the `evidence` kind rule), and the assertion `f.supported_by == [SupportedBy(id="S-001", locator="§3.2")]` checks the non-empty list. The test is not wrong (the assertion is accurate for a kind=evidence finding), but its name implies it tests a minimal-no-optionals state, which it does not fully achieve. Minor documentation confusion only; the domain semantics are sound.

---

## TDD commit discipline judgment

The step-spec defines 8 TDD pairs (T1–T8). The Coder folded them into 2 RED/GREEN cycles:

| Commit | Type | Contains |
|---|---|---|
| `b4140f3` | RED `test:` | All tests from T1+T3+T5+T7 folded into `tests/test_model.py` (363 lines) |
| `9464125` | GREEN `feat:` | Full model implementation + 3-line test fix (see issue #1) |
| `41ada47` | RED `test:` | T7 parse tests `tests/test_parse.py` |
| `cffd3b1` | GREEN `feat:` | T8 fixture `tests/fixtures/F-valid-v02.md` |

**Judgment: warn, not block.** The folding of T1/T3/T5 into a single RED and a single GREEN satisfies the RED→GREEN substance requirement: the RED commit contains only (or predominantly) tests; the GREEN commit contains only implementation. The model_validator and enum definitions that satisfy T3/T5/T6 requirements were always gated behind making the T1-RED tests pass first. The parse tests (T7/T8) were kept as a separate RED/GREEN pair, which is correct. The one true discipline breach is the 3-line test edit in the GREEN commit (issue #1), which is a warn rather than a block because the edit was a correction to the RED test itself (not an added assertion or new behaviour), and the net direction is still RED→GREEN.

Step-spec explicitly states `standard` rigor with "separate RED then GREEN commits required" — the folding is a deviation from the letter of the spec but not from its spirit (tests-before-impl was honoured). The Coder documented this deviation explicitly in the commit messages.

---

## Test coverage

### Named-test presence (eval-spec criteria owned by S01)

| Criterion | Required test name | Present in diff | Present in test-run.md |
|---|---|---|---|
| E-01.8 | `test_ontology_caps_reject_unknown_types` | Yes — `TestOntologyCapsRejectUnknownTypes::test_ontology_caps_reject_unknown_types` | PASSED |
| E-02.1 (partial) | `test_verified_eligibility_full_checklist` | **No — not in diff** (S01 partial ownership: schema fields only; full checklist is S06) | Not in test-run.md |
| E-02.4 (partial) | `test_stored_confidence_must_match_derived` | **No — not in diff** (S01 partial ownership: field typed; derivation is S02) | Not in test-run.md |

**E-02.1 and E-02.4 named tests are absent.** The eval-spec criterion rows for both are owned only partially by S01 ("S01 owns: schema fields present and typed" / "S01 owns: field typed as enum; derivation logic is S02"). The step-spec does not list either named test in its Done definition checklist, confirming these are deferred to S06 and S02 respectively. Absence is expected and not a block for S01.

### Additional tests present (step-spec Done definition)

All 14 tests listed in the step-spec Done definition checklist are present and passing:

| Named test | Status |
|---|---|
| `test_ontology_caps_reject_unknown_types` | PASSED |
| `test_finding_schema_round_trip` | PASSED |
| `test_required_fields_missing_raises` | PASSED |
| `test_optional_fields_absent_is_valid` | PASSED |
| `test_evidence_kind_requires_nonempty_supported_by` | PASSED |
| `test_synthesis_kind_requires_nonempty_derived_from` | PASSED |
| `test_decision_kind_requires_decision_ref` | PASSED |
| `test_assumption_type_requires_risk_and_no_evidence` | PASSED |
| `test_verifiable_false_cannot_be_evidence` | PASSED |
| `test_confidence_field_typed_as_enum` | PASSED |
| `test_frontmatter_to_finding_parses_valid_yaml` | PASSED |
| `test_frontmatter_unknown_enum_raises` | PASSED |
| `test_frontmatter_missing_required_field_raises` | PASSED |
| (`test_source_model_round_trip`, `test_source_integrity_enum_rejection`, `test_confidence_accepts_all_valid_values` — bonus) | PASSED |

### Pass rate from test-run.md

16/16 passed, 0 failed, 0 skipped, 0 errors.

### Domain-specific assertion quality

Assertions check enum membership (e.g. `isinstance(f.confidence, ConfidenceLevel)`), field loc in `ValidationError.errors()`, and cross-field rule messages. These are domain-semantic, not just "code ran". Satisfies best-practices §Testing "domain-specific assertions required".

---

## File list check (vs step-spec §Files expected to be touched)

| File | Expected | In diff |
|---|---|---|
| `src/caramel/model.py` | modify | Yes |
| `tests/test_model.py` | create | Yes |
| `tests/test_parse.py` | create | Yes |
| `tests/fixtures/F-valid-v02.md` | create | Yes |

No out-of-scope files touched (validate.py, gate.py, graph.py, cli.py untouched). File list matches exactly.

---

## Code-style and best-practices adherence

- Naming: all public functions `snake_case` verb-phrase; classes `PascalCase`; enums `PascalCase`. Compliant.
- Type annotations: all public methods and class attributes typed. `from __future__ import annotations` present in both source and test files. Compliant.
- `Any` not used anywhere. Compliant.
- No mutable default arguments: `Field(default_factory=list)` used correctly. Compliant.
- No bare `except:`. Compliant.
- f-strings not present (not needed). Compliant.
- `pathlib.Path` used in `tests/test_parse.py`. Compliant.
- No `print()` in library code. Compliant.
- `__all__` absent from `src/caramel/model.py` — this is a nit (code-style §File organization: "`__all__` defined in every `__init__.py` that exports a public surface"). `__all__` is specified for `__init__.py`, not necessarily individual modules; model.py is an internal module, not a package init. Non-blocking.
- Duplicate pydantic import lines in `model.py` (issue #3 above — warn).
- Docstrings: present on all public classes and the model_validator. Compliant.
- No TODO/FIXME/commented-out code. Compliant.
- No dead code other than the redundant inline import (issue #4 — nit).
- Commit messages: conventional-commits format followed. Co-author lines present. Compliant.
