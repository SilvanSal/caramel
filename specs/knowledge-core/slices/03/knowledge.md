# Knowledge: Slice S03 — Tier-1 structural/field validators

_Feature: knowledge-core · Slice: S03 · Created: 2026-06-13 · Rigor: standard_

> Step-Researcher output. Everything the Coder needs without reading domain research or prior
> slices' knowledge. Pinned to `tech-stack.md` versions.

## What this slice delivers

The entailment/status structural rules over an already-schema-valid `Finding`:

- **E-01.3** — a `verified` evidence finding must carry an `entailment.verdict` on every
  `supported_by[]` entry; a missing one blocks `verified` eligibility
  (`missing_entailment_verdict`). A *draft* finding may legitimately lack verdicts.
- **E-02.2** — entailment verdicts drive status: any `contradict` → the finding should be
  `disputed`; any `partial`/`neutral` (and no `contradict`) → it should stay `draft`; all
  `support` (or none) → status unchanged. A finding *declaring* `verified` against an
  entailment that implies otherwise is rejected (`status_not_justified`).

Plus canonical-named confirmation tests for E-01.2/.6/.9 (already enforced by S01 — see below).

## Reconciliation: what S01 already enforces (do not re-implement)

`src/caramel/model.py::Finding._check_level1_rules` (a pydantic `model_validator(mode="after")`)
**already raises `ValidationError`** for:

- `kind: evidence` ∧ empty `supported_by` → **E-01.2**
- `verifiable: false` ∧ `kind: evidence` → **E-01.6** (message lists the three legal targets:
  `decision` / `convention` / `assumption`)
- `type: assumption` without `assumption_risk`, or with non-empty `supported_by` → **E-01.9**

A finding violating these **cannot be constructed**, so a validator-layer re-check would be
unreachable dead code. S03 adds only the eval-spec-canonical-named tests asserting this behavior
(the S01 suite tested it under different names). The new *logic* in S03 is strictly E-01.3 +
E-02.2.

## Existing code this builds on (all real after S01/S02)

- `model.py`:
  - `StatusEnum`: `draft | verified | disputed | superseded | retired`.
  - `EntailmentVerdict`: `support | partial | neutral | contradict`.
  - `KindEnum`: `evidence | synthesis | decision | assumption | convention`.
  - `SupportedBy(BaseModel)`: `id`, `locator`, `excerpt_sha256: str | None`,
    `entailment: Entailment | None`; `Entailment.verdict: EntailmentVerdict` (note: `entailment`
    can be `None`, and within it `verdict` is required — so "missing verdict" in practice means
    `entailment is None`).
  - `model_config = ConfigDict(use_enum_values=False)` → compare enum **members**, not strings.
- `validate.py`: `validate(graph)` already iterates finding nodes and aggregates
  `check_confidence` (S02). S03 adds `check_structural` to the same loop. `build_graph` already
  attaches the typed `Finding` to its node (S02).
- The CLI prints `result.errors` on failure, so wiring `check_structural` into `validate()`
  makes `caramel validate` surface these automatically (the structured-error / exit-code
  contract E-01.1 is formalized in S07; S03 only needs `validate()` to return the errors).

## Implementation notes / gotchas

- **`infer_status` must be pure and non-mutating** — it *reports* the status the finding should
  have; it never edits the finding or the frontmatter file (slice-plan S03 "Known risk":
  distinguish "what the file says" from "what the rules require").
- **`entailment is None` is the "missing verdict" case.** `SupportedBy.entailment` is optional;
  when present, `Entailment.verdict` is required by the schema. So check `sb.entailment is None`
  for E-01.3 (a present-but-verdict-less entailment is already impossible).
- **E-01.3 only bites at `verified`.** A draft/disputed finding without verdicts is valid — it's
  just not eligible. Gate `verified` eligibility on verdict presence; do not error for non-
  verified findings.
- **E-02.2 over-claim direction.** The enforcement that matters is a finding claiming a *more
  favorable* status than its entailment licenses (declaring `verified` when entailment is
  partial/neutral/contradict). `infer_status` returning the should-be status is the testable
  pure core; `check_structural` flags the `verified` over-claim using it.
- **Determinism / offline.** Both functions are pure over validated enums — no I/O, no network.
  Keep it so (S07's no-network assertion stays trivially true).

## Scope guards (do NOT implement here)

- **Difficult-source / human-check extraction metadata** — the `831390f` design/requirements
  addition (`source_format`, `extraction_method`, `extraction_confidence`, `locator_ambiguity`,
  `human_checked`, `human_check_reason`; "review-required on hard source"). **Deferred to S05 or
  a later source-handling slice** (operator instruction, 2026-06-13). S03 touches no source
  metadata. **Slice-plan re-plan note:** the new US-01 acceptance criterion ("extraction-difficult
  source → review-required") is not covered by the current S01–S07 plan; Slice-Planner should add
  it to S05's scope (or a new slice) before S05 is researched.
- The `verified`-eligibility **checklist gate** is S06; S03 only emits signals it will consume.

## Carried notes from S02 (status here)

- **`aggregate_entailment is None` → `medium`** (S02 code-review #1): out of S03's eval scope
  (S03 is about entailment-on-`supported_by`, not `confidence_basis` completeness). **Re-routed
  to S06's gate** (where `verified` eligibility lives). Not addressed in S03.
- **`evidence_count ge=0`** (S02 security advisory): a `model.py` schema constraint; S03 does not
  edit the schema. Deferred — fold into S05/S06 when the schema is next touched.
- **S01 fragile `_minimal_finding()` helper / double pydantic import** (S01 carry): S03 creates a
  *new* test module (`test_structural.py`) and does not edit `test_model.py`, so these remain
  open per their original "when S03 next touches test_model.py" condition (it doesn't).

## Test corpus shape

- `tests/test_structural.py` — pure unit tests building `Finding` objects directly (reuse a local
  minimal-finding dict builder; for assumption/convention cases set `kind`/`type` explicitly and
  drop `supported_by`).
- `tests/fixtures/F-verified-no-entailment.md` — a `status: verified` evidence finding with a
  `supported_by` entry lacking `entailment` → end-to-end `validate` rejection for E-01.3.

## See also

- `specs/knowledge-core/eval-spec.md` §"US-01 criteria" (E-01.2/.3/.6/.9) and E-02.2
- `specs/knowledge-core/design.md` §"Tier 1" and §"Difficult-source / human-check boundary" (the
  deferred addition)
- `specs/knowledge-core/slices/01/handoff.md` (Level-1 rules) and `slices/02/handoff.md` (carries)
- RF-2026-06-13-016 (entailment verdict; human on `partial`)
