# Knowledge: Slice S01

_Feature: knowledge-core · Slice: S01 · Research pass: 2026-06-13_

> **Refresh policy:** re-verify when any library's pinned version changes in `tech-stack.md`. Version match is the staleness signal, not elapsed time.
> **Scope:** external reference only. Conventions and style are in `best-practices.md` / `code-style.md`, which the Coder reads separately.

## Pinned versions (non-negotiable for this slice)

| Library / runtime | Pinned version | Last verified | Version source |
|---|---|---|---|
| `pydantic` | `2.13.4` | 2026-06-13 | `uv.lock` (walking-skeleton.md) |
| `pydantic-core` | `2.46.4` | 2026-06-13 | `uv.lock` (walking-skeleton.md) |
| `python-frontmatter` | `1.3.0` | 2026-06-13 | `uv.lock` (walking-skeleton.md) |
| `pyyaml` | `6.0.3` | 2026-06-13 | `uv.lock` (walking-skeleton.md) |
| `python` (CPython) | `3.13.5` | 2026-06-13 | `uv.lock` (walking-skeleton.md) |

`tech-stack.md` lists `pydantic >= 2.11`; the lockfile resolves to `2.13.4`. The lockfile is authoritative. Do NOT upgrade without updating `tech-stack.md`.

---

## API / library reference

### 1. Pydantic v2 — BaseModel definition

**Source:** https://docs.pydantic.dev/latest/concepts/models/

```python
from pydantic import BaseModel, Field, ConfigDict

class MyModel(BaseModel):
    model_config = ConfigDict(use_enum_values=False)  # keep enum members, not raw strings

    required_field: str                         # required — no default
    optional_field: str | None = None           # optional — explicit None default
    list_field: list[str] = Field(default_factory=list)  # mutable default via factory
```

**Key rule:** In pydantic v2, `Optional[X]` does NOT automatically get a `None` default — you must write `= None` explicitly. Omitting it makes the field required even if typed as `X | None`.

---

### 2. Pydantic v2 — Enum fields

**Source:** https://docs.pydantic.dev/latest/concepts/models/ (enum section)

```python
from enum import Enum
from pydantic import BaseModel

class StatusEnum(str, Enum):
    draft = "draft"
    verified = "verified"
    disputed = "disputed"

class Finding(BaseModel):
    status: StatusEnum          # required
    confidence: StatusEnum | None = None  # optional
```

**Critical behaviours:**
- Pydantic v2 accepts **both** `StatusEnum.draft` (the enum member) **and** `"draft"` (the raw string value) as valid input for an `Enum` field. This is important for frontmatter parsing: `python-frontmatter` returns plain YAML dicts with string values, so pydantic's string-to-enum coercion must work. It does by default.
- Use `class MyEnum(str, Enum)` (StrEnum pattern) for enum types whose values are strings. This makes `str(member)` and `member.value` both return the plain string, which simplifies YAML round-tripping.
- `use_enum_values=False` in `model_config` preserves the enum member at attribute access. Use this so `finding.status` returns `StatusEnum.draft`, not the string `"draft"`. This keeps type checking correct downstream.
- Unknown string values raise `ValidationError` with `type="enum"` and `loc=("<field_name>",)`. This is how E-01.8 (ontology cap enforcement) works — no custom validator needed for enum rejection.

---

### 3. Pydantic v2 — `field_validator` (single-field, classmethod)

**Source:** https://pydantic.dev/docs/validation/latest/concepts/validators/ (fetched 2026-06-13)

```python
from pydantic import BaseModel, field_validator

class Model(BaseModel):
    name: str

    @field_validator("name", mode="after")
    @classmethod
    def name_must_be_nonempty(cls, v: str) -> str:
        if not v.strip():
            raise ValueError("name must not be blank")
        return v
```

**Key rules:**
- Must be `@classmethod` decorated first, then `@field_validator(...)` — but in pydantic v2 the order is: `@field_validator` on the outside, `@classmethod` inside. The fetched docs show both decorators; keep `@classmethod` present.
- `mode="after"` (default): runs after pydantic's built-in type coercion — the value `v` is already the correct Python type.
- `mode="before"`: runs before type coercion — `v` may still be a raw string or None.
- Raising `ValueError` inside a field validator produces an error entry with `type="value_error"` in `ValidationError.errors()`.
- The field name(s) passed to `@field_validator(...)` must exist on the model — pydantic raises at class definition time if they do not.

**S01 note:** S01 does not need `field_validator` for the Level-1 cross-field rules (those use `model_validator`). `field_validator` is useful for single-field format checks if added later (e.g. `id` must start with `F-`). Do not add those unless the step-spec lists them.

---

### 4. Pydantic v2 — `model_validator(mode="after")` (cross-field rules)

**Source:** https://pydantic.dev/docs/validation/latest/concepts/validators/ (fetched 2026-06-13)

```python
from typing_extensions import Self
from pydantic import BaseModel, model_validator

class Finding(BaseModel):
    kind: KindEnum
    supported_by: list[SupportedBy] = Field(default_factory=list)

    @model_validator(mode="after")
    def _check_level1_rules(self) -> Self:
        if self.kind == KindEnum.evidence and not self.supported_by:
            raise ValueError("kind 'evidence' requires non-empty supported_by[]")
        return self  # MUST return self
```

**Key rules:**
- `mode="after"`: the method receives `self` as the already-constructed model instance; all fields are already validated and typed. This is required for cross-field rules that reference multiple fields.
- **Must return `self`** — the docs state: "the validated instance should be returned." Forgetting this causes a `None` return which pydantic treats as an error.
- Import `Self` from `typing_extensions` (not `typing`) for Python 3.11 compatibility; on Python 3.13 `typing.Self` also works, but `typing_extensions.Self` is safe across all supported versions.
- A `ValueError` raised here surfaces in `ValidationError.errors()` with `loc=()` (empty tuple — root level) and `type="value_error"`. This is correct for cross-field violations.
- **Validator ordering:** field validators run before `model_validator(mode="after")`. So by the time the model validator runs, all `Enum` fields have already been validated as valid enum members and all required fields are confirmed present. Do not re-check enum validity inside the model validator — it runs only when the object is otherwise structurally valid.
- If a required field is missing, pydantic raises `ValidationError` before the model validator runs at all. This means the model validator's cross-field rules only fire on otherwise-valid structures.

**Pattern for multiple errors in one model validator:** Collect errors into a list and raise a single `ValueError` joining them. Pydantic v2 does not natively support raising multiple independent `ValueError`s from a single model validator; all violations will appear as one `value_error` entry with a combined message. This is acceptable for S01's Level-1 rules. If individual-field error locations are needed later, use `field_validator` per field instead.

---

### 5. Pydantic v2 — `ValidationError` structure

**Source:** https://pydantic.dev/docs/validation/latest/errors/validation_errors/ (fetched 2026-06-13)

```python
from pydantic import ValidationError

try:
    Finding(**bad_dict)
except ValidationError as e:
    errors = e.errors()
    # errors is a list of dicts:
    # [
    #   {
    #     "type": "missing",          # error type code
    #     "loc": ("claim_role",),     # tuple of field path
    #     "msg": "Field required",    # human-readable
    #     "input": {...},             # the input dict
    #     "url": "https://..."        # docs link
    #   },
    #   ...
    # ]
    print(e.error_count())  # int
```

**Key fields in each error dict:**
- `"type"`: machine-readable error code string. Common values: `"missing"` (required field absent), `"enum"` (invalid enum value), `"value_error"` (raised from `ValueError` in a validator), `"string_type"` (wrong type).
- `"loc"`: tuple of strings/ints tracing the path. Root-level field: `("field_name",)`. Nested model field: `("supported_by", 0, "locator")`. Model-validator cross-field error: `()` (empty tuple).
- `"msg"`: human message. For enum errors: `"Input should be 'draft', 'verified', 'disputed', 'superseded' or 'retired'"`.
- `"input"`: the offending input value.

**For test assertions:** check `loc` with `assert ("kind",) in [e["loc"] for e in exc.errors()]` or check `any(e["type"] == "enum" for e in exc.errors())`.

---

### 6. Nested pydantic v2 models

**Source:** https://docs.pydantic.dev/latest/concepts/models/

```python
class Entailment(BaseModel):
    verdict: EntailmentVerdict
    method: str | None = None
    model: str | None = None
    checked_at: str | None = None

class SupportedBy(BaseModel):
    id: str
    locator: str
    excerpt_sha256: str | None = None
    entailment: Entailment | None = None

class Finding(BaseModel):
    supported_by: list[SupportedBy] = Field(default_factory=list)
```

**Key rules:**
- Pydantic v2 validates nested models recursively; a dict `{"id": "S-001", "locator": "§3"}` passed for a `SupportedBy` field is automatically coerced into a `SupportedBy` instance.
- A `list[SupportedBy]` field accepts a list of dicts or a list of `SupportedBy` instances.
- For `list[SupportedBy]`, the `loc` of nested errors is `("supported_by", 0, "id")` (index + field name).
- Use `Field(default_factory=list)` for list fields to avoid shared mutable default across instances — `= []` is a bug.

---

### 7. python-frontmatter → pydantic parse pattern

**Source:** python-frontmatter 1.3.0 docs; walking-skeleton.md

```python
import frontmatter  # python-frontmatter

def load_finding(path: str) -> Finding:
    post = frontmatter.load(str(path))  # use str(path) for Windows compat (skeleton note)
    metadata: dict = dict(post.metadata)
    return Finding(**metadata)
```

**Key rules:**
- `frontmatter.load()` uses `PyYAML` with `safe_load` internally — no arbitrary object construction. This is the security boundary (eval-spec security checklist).
- The returned `post.metadata` is a dict of raw YAML scalars: strings, ints, bools, lists, nested dicts. Pydantic v2 handles the coercion from these raw types to enums and nested models.
- Boolean YAML values (`true`/`false`) parse as Python `bool` — fine for `verifiable: bool`.
- YAML string values for enum fields (e.g. `kind: evidence`) are coerced by pydantic v2 to the matching `Enum` member.
- Use `str(path)` not the raw `Path` object when calling `frontmatter.load()` on Windows (walking-skeleton.md gotcha #5).
- YAML safe_load does NOT parse Python `date` objects by default for arbitrary strings; `last_reviewed` and `created_at_graph` are typed as `str` in S01 (not `datetime.date`) to avoid safe_load + pydantic date coercion friction. Date parsing can be tightened in a later slice if needed.

---

### 8. `from __future__ import annotations` gotcha (pydantic v2)

**Source:** walking-skeleton.md; pydantic known-issue pattern

The skeleton uses `from __future__ import annotations`. In pydantic v2.x, this annotation has a known interaction with validators:

- `field_validator` methods decorated with `@classmethod` work correctly with `from __future__ import annotations` present.
- `model_validator(mode="after")` returning `Self` from `typing_extensions` is safe with `from __future__ import annotations` in pydantic 2.x.
- **Potential footgun:** If a model field's type annotation references the model class itself (forward self-reference, e.g. `children: list["Finding"]`), `from __future__ import annotations` can cause resolution failures at schema build time. S01 has no self-referential fields, so this does not apply. If added later, use `model_rebuild()` after class definition.
- **Recommendation:** Keep `from __future__ import annotations` as the skeleton already has it. Do not remove it. It is safe for all field types used in S01.

---

## Gotchas and footguns

- **`Optional[X]` does not imply `= None` default in pydantic v2.** Write `field: X | None = None` explicitly. If you write `field: Optional[X]` without `= None`, the field is required (must be supplied, even if `None` is accepted). Source: https://docs.pydantic.dev/latest/concepts/models/ — confirmed in fetched doc.

- **`use_enum_values=True` breaks type safety.** If `model_config = ConfigDict(use_enum_values=True)` is set, `finding.status` returns `"draft"` (str) not `StatusEnum.draft`. This defeats mypy type checking and makes `self.kind == KindEnum.evidence` comparisons fail silently. Keep `use_enum_values=False` (the default). Source: pydantic v2 ConfigDict docs.

- **`Field(default_factory=list)` is mandatory for list fields.** Using `= []` as a default is a shared-mutable-default bug; pydantic v2 actually raises a `ValueError` at class definition time if you use a bare `[]` without `default_factory`. This is a safety net, not a soft warning. Source: pydantic v2 fields docs.

- **model_validator(mode="after") fires only after all required fields pass.** If a required field is missing, pydantic raises ValidationError before the model validator runs. Do not assume the model validator will catch missing-field errors — pydantic's own `"missing"` error handles those. Source: validator execution order in fetched docs.

- **Windows path separators in frontmatter.load().** Use `str(path)` not the raw `Path` object. Walking-skeleton.md gotcha #5: confirmed at integration time, not theoretical.

- **StrEnum vs plain Enum.** Using `class MyEnum(str, Enum)` makes `MyEnum.draft == "draft"` evaluate to `True` (since StrEnum inherits `__eq__` from `str`). This can mask bugs where you compare enum members to raw strings. Prefer explicit `.value` access in application logic, or use `is` comparison with enum members. The pydantic schema validation itself is unaffected either way.

- **Pydantic v2.13 resolves to 2.13.4 in the lockfile.** `tech-stack.md` says `2.11.x` as the floor but the walking skeleton lockfile resolves to `2.13.4`. The lockfile is authoritative. Do not downgrade.

---

## Minimal working example

**Source:** pydantic v2 docs + walking-skeleton.md, adapted for S01 schema

```python
from __future__ import annotations

from enum import Enum
from typing_extensions import Self

from pydantic import BaseModel, Field, ValidationError, model_validator


class KindEnum(str, Enum):
    evidence = "evidence"
    synthesis = "synthesis"
    decision = "decision"
    assumption = "assumption"
    convention = "convention"


class SupportedBy(BaseModel):
    id: str
    locator: str
    excerpt_sha256: str | None = None


class Finding(BaseModel):
    id: str
    kind: KindEnum
    verifiable: bool
    supported_by: list[SupportedBy] = Field(default_factory=list)

    @model_validator(mode="after")
    def _check_level1_rules(self) -> Self:
        if self.kind == KindEnum.evidence and not self.supported_by:
            raise ValueError("kind 'evidence' requires non-empty supported_by[]")
        return self


# Valid — kind evidence with supported_by
f = Finding(
    id="F-001",
    kind="evidence",          # string coerced to KindEnum.evidence
    verifiable=True,
    supported_by=[{"id": "S-001", "locator": "§3.2"}],
)
assert f.kind == KindEnum.evidence

# Invalid — unknown enum value
try:
    Finding(id="F-002", kind="unknown", verifiable=True)
except ValidationError as e:
    assert any(err["loc"] == ("kind",) for err in e.errors())

# Invalid — evidence with empty supported_by (model validator fires)
try:
    Finding(id="F-003", kind="evidence", verifiable=True, supported_by=[])
except ValidationError as e:
    assert any(err["type"] == "value_error" for err in e.errors())
```

---

## RF / error-registry / hallucination-trap matches

The following research findings and constraints are directly relevant to S01 implementation. They are listed as one-line pointers; the Coder must not implement the algorithms they describe (those belong to later slices), but must model the fields they introduce.

- **RF-2026-06-13-017** (atomicity + `verifiable:false` ≠ evidence): S01 owns the `verifiable: bool` field and the `verifiable:false` → non-`evidence` cross-field rule. The atomicity heuristic (conjunction rejection) is S04 — do not implement here.
- **RF-2026-06-13-018** (`confidence` from `confidence_basis`): S01 owns the `confidence: ConfidenceLevel | None` field and the `ConfidenceBasis` sub-model as typed schema. The derivation algorithm and mismatch check are S02 — do not implement here.
- **RF-2026-06-13-019** (`derivation_entailment` for synthesis): S01 owns the `derivation_entailment: DerivationEntailment | None` field as typed schema. The derivation-entailment check for `verified` eligibility is S03/S06.
- **RF-2026-06-13-020** (JTMS + `contradicts` inline): S01 owns the `contradicts: list[ContradictsEdge]` field with `{id, status, proposed_by}` sub-model. Dirty-propagation logic is P2 (S05 JTMS).
- **RF-2026-06-13-021** (`implemented_by` + `non_vacuity`): S01 owns `implemented_by: list[ImplementedBy]` and `non_vacuity_check: NonVacuityCheck | None`, `non_vacuity_rationale: str | None` as typed fields. Non-vacuity enforcement logic is S06.
- **RF-2026-06-12-005** (`excerpt_sha256` required for HTML): S01 owns the `excerpt_sha256: str | None` field on `SupportedBy`. The recompute-from-local-evidence logic and HTML/PDF split enforcement is S05 — do not implement here; the field is optional at schema level.
- **Error registry:** No entries yet (registry is pre-population). No known runtime errors from prior slices.
- **Hallucination traps:** No traps in `hallucination-traps.md` relate to pydantic schema definition. The tobramycin and Ising traps are domain-content traps, not schema traps.

---

## Unverified claims

- The exact redirect behaviour of `docs.pydantic.dev/2.13/*` URLs (they redirect to `pydantic.dev/docs/validation/latest/`). All API patterns above were verified against the redirected live docs content (fetched 2026-06-13). The pydantic 2.13.x API is stable within the v2 line; no breaking changes expected between 2.11 and 2.13 for the patterns used here.
- `typing_extensions.Self` is available in the `typing_extensions` version pulled transitively by pydantic 2.13.4. Confirmed indirectly: pydantic's own source uses `Self` from `typing_extensions`. Coder should verify with `python -c "from typing_extensions import Self"` in the venv.

---

## Links

- Step spec: `specs/knowledge-core/slices/01/step-spec.md`
- Tech stack: `tech-stack.md`
- Design (FINDINGS-SPEC v0.2 data model): `specs/knowledge-core/design.md`
- Walking skeleton (version pins + gotchas): `specs/knowledge-core/walking-skeleton.md`
- Eval spec: `specs/knowledge-core/eval-spec.md`
