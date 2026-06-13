# Knowledge: Slice S02 — deterministic confidence derivation

_Feature: knowledge-core · Slice: S02 · Created: 2026-06-13 · Rigor: max_

> Step-Researcher output. Everything the Coder needs to implement S02 without reading
> domain research or prior slices' knowledge. Pinned to the versions in `tech-stack.md`.

## What this slice delivers

A deterministic, offline, byte-reproducible derivation of a finding's `confidence` from its
`confidence_basis`, plus a validator check that **rejects any self-reported confidence** that
disagrees with the derived value (`confidence_not_derivable`). Confidence is *derived, never
self-reported* — this is the trust signal every downstream `verified`-eligibility verdict
(S06 gate) depends on.

## The rule (authoritative — design.md §"Confidence derivation rule")

First-match-wins ladder:

```
contested  if contradiction_scan == confirmed
low        if aggregate_entailment in {neutral, contradict} OR source_integrity == red
high       if aggregate_entailment == support AND source_integrity == green
              AND evidence_count >= K_high AND contradiction_scan == none_found
              AND (kind != synthesis OR parent_confidence_floor == high)
medium      otherwise
```

- **`contested` dominates** — a confirmed contradiction outranks everything, even green/support.
- **`low` is the abstention floor** (E-04.3): `neutral`/`contradict` entailment or `red`
  integrity caps confidence at `low`; the system never fabricates `medium`/`high` from a
  non-supporting basis, regardless of `evidence_count`.
- **`high` is gated** (E-04.2): needs `support` ∧ `green` ∧ `evidence_count >= K_high` ∧
  `none_found` ∧ (non-synthesis, or synthesis with `parent_confidence_floor == high`).
- **`medium`** is the catch-all (e.g. single-source `support`, or `partial` aggregate).

### `aggregate_entailment` fold (E-04.4)

Deterministic fold over `supported_by[].entailment.verdict`, priority **contradict > neutral >
partial > support**. Any `contradict` wins; else any `neutral`; else any `partial`; else
`support`. Empty list → `None` (no sources to fold; e.g. a synthesis with no `supported_by`).
Order-independent (non-negotiable #3): shuffling the inputs must yield the identical verdict —
implement as a max over a fixed priority map, not a left-fold whose result depends on order.

### K_high

`K_HIGH = 2`, **operator-confirmed 2026-06-13** (slice-plan §"Known risk", current-decisions
gate). Lives as a named constant in `src/caramel/config.py`; `derive_confidence` takes it as a
keyword default so it is tunable without editing validation logic. Single supporting source →
`medium`; two distinct supporting sources (with the rest of the high-gate) → `high`.

## Existing code this builds on (from S01, all real)

- `src/caramel/model.py`:
  - `ConfidenceLevel(str, Enum)`: `high | medium | low | contested`.
  - `EntailmentVerdict(str, Enum)`: `support | partial | neutral | contradict`.
  - `SourceIntegrity(str, Enum)`: `green | yellow | red`.
  - `ContradictionScan(str, Enum)`: `none_found | draft | confirmed`.
  - `KindEnum(str, Enum)`: `evidence | synthesis | decision | assumption | convention`.
  - `ConfidenceBasis(BaseModel)`: `aggregate_entailment: EntailmentVerdict | None`,
    `source_integrity: SourceIntegrity`, `evidence_count: int`, `contradiction_scan:
    ContradictionScan`, `parent_confidence_floor: ConfidenceLevel | None`, `human_signoff: bool`.
  - `SupportedBy(BaseModel)`: `id`, `locator`, `excerpt_sha256: str | None`,
    `entailment: Entailment | None` where `Entailment.verdict: EntailmentVerdict`.
  - `Finding(BaseModel)`: `confidence: ConfidenceLevel | None`, `confidence_basis:
    ConfidenceBasis | None`, `supported_by: list[SupportedBy]`, `kind`, `derived_from`, etc.
  - `model_config = ConfigDict(use_enum_values=False)` → enum **members** (not raw strings) are
    what you compare against. Compare `verdict == EntailmentVerdict.support`, not `== "support"`.
- `src/caramel/validate.py`: `validate(graph) -> ValidationResult` (dataclass `ok: bool`,
  `errors: list[str]`). Currently the always-pass skeleton stub — S02 makes it real for the
  confidence check only (atomicity/hash/non-vacuity remain stubs for S04/S05/S06).
- `src/caramel/graph.py`: `build_graph(finding) -> nx.MultiDiGraph`, one node keyed by
  `finding.id` carrying `**finding.model_dump()`. S02 also attaches the typed `Finding` object
  to the node so the validator gets the model, not a flattened dict (model_dump() loses the
  nested typed sub-models cheaply reconstructable but not worth re-validating).
- CLI (`cli.py`) already calls `validate(graph)` and prints `result.errors` on failure — wiring
  `check_confidence` into `validate()` makes `caramel validate <path>` reject automatically.

## Gotchas (pinned versions — pydantic v2.13, python-frontmatter 1.3.0, networkx)

- **Enum identity, not string** — with `use_enum_values=False`, model fields hold enum members.
  Build the priority map keyed by `EntailmentVerdict` members.
- **`aggregate_entailment` is itself self-reportable.** The stored `confidence_basis.
  aggregate_entailment` is a *self-reported* summary. For findings that carry `supported_by`
  entailments, **recompute the fold from the entailment verdicts** and treat a stored value that
  disagrees as `confidence_not_derivable` — same "derive, never self-report" principle that
  motivates the whole slice. Fall back to the stored basis field only when there are no
  `supported_by` entailments to fold (e.g. synthesis driven by `parent_confidence_floor`).
- **Scope discipline.** S02 only checks confidence derivation. Do **not** add status-transition
  logic (E-02.2 is S03), the full `verified`-eligibility checklist (S06), atomicity (S04), or
  hash floor (S05). A finding with **no** `confidence_basis` must not raise
  `confidence_not_derivable` here — absence handling is the S06 gate's job.
- **Only flag disagreement.** If `finding.confidence is None`, there is nothing to contradict —
  derive but do not error (a draft may legitimately omit confidence). Flag only when a value is
  present and disagrees. This matches E-02.4 ("stored `confidence` ≠ derived value fails").
- **Error code is a contract.** Emit the literal token `confidence_not_derivable` at the start
  of the error string; G-08 asserts the exact code. Format: `confidence_not_derivable: stored
  'high' != derived 'medium' for F-syn`.
- **Purity for reproducibility.** `derive_confidence` and `fold_aggregate_entailment` take all
  inputs as arguments (no module globals except the injected `k_high` default) so identical
  inputs give byte-identical outputs — the non-negotiable-#3 determinism guarantee and a
  precondition for SciCode-style reproducible benchmarking.

## Test corpus shape

- `tests/test_confidence.py` — pure unit tests for the fold and derivation (E-04.1–E-04.4).
  Construct `ConfidenceBasis` directly; no file I/O.
- `tests/test_validate.py` — integration over `Finding` + `build_graph` + `validate`
  (E-02.4, G-08). G-08 uses a real fixture file `tests/fixtures/F-syn-g08.md`.
- Reuse the `_minimal_finding()` dict-builder pattern from `tests/test_model.py` for
  constructing findings (note the S01 carried-warn: it defaults `kind="evidence"` +
  `supported_by`; if you build a synthesis finding, set `kind`/`derived_from` explicitly and
  pop `supported_by`).

## See also

- `specs/knowledge-core/design.md` §"Confidence derivation rule (deterministic — US-04)"
- `specs/knowledge-core/eval-spec.md` §"US-04 criteria" and golden case G-08
- `specs/knowledge-core/slices/01/handoff.md` §"Next: S02"
- RF-2026-06-13-018 (confidence from confidence_basis; never self-report)
