# Handoff — Slice S01 → S02

_Stage 09 · 2026-06-13 · feature knowledge-core, Phase P1_

## What S01 delivered
The full **FINDINGS-SPEC v0.2 pydantic schema** is now real (was a 5-field stub). `src/caramel/model.py` defines `Finding`, `Source`, and the sub-objects `SupportedBy`, `ConfidenceBasis`, `ImplementedBy`, `ContradictsEdge`, `NonVacuityCheck`, plus all enums (node/edge/provenance kinds, `claim_role`, `status`, `confidence`). The five **Level-1 cross-field rules** are enforced in one `model_validator(mode="after")`: evidence⇒non-empty `supported_by`; synthesis⇒non-empty `derived_from`; decision⇒`decision_ref`; assumption⇒`assumption_risk` set & `supported_by` empty; `verifiable:false`⇒not evidence. Enum caps reject unknown types automatically. **16/16 tests pass** (`tests/test_model.py`, `tests/test_parse.py`).

## Real vs still-stubbed (for the P1 slice map)
- **Real now:** the typed schema + Level-1 required-field rules; frontmatter→model parse.
- **Still stub / not yet implemented (do NOT assume these work):**
  - `confidence` is a *field* only — the **derivation rule** (confidence = f(confidence_basis)) is **S02** (next, `max`).
  - Tier-1 structural validators beyond Level-1 (entailment-verdict presence etc.) = **S03**.
  - Atomicity heuristic (reject conjunctions → `split-required`) = **S04**.
  - `excerpt_sha256` **local-recompute** floor = **S05** (`max`).
  - Non-vacuity enforcement + `verified`-eligibility **gate checklist** = **S06** (`max`).
  - `validate.py` / `gate.py` are still the skeleton **stubs** (hard-coded ok/eligible).

## Carried notes (review warns — sweep in S02/S03, not blocking)
1. **Fragile test helper** `_minimal_finding()` defaults to `kind="evidence"` + `supported_by`; other-kind tests rely on `.pop("supported_by")`. **Fix:** default it to a kind-neutral `convention` so a forgotten pop can't silently pass. (Real test-integrity concern — address when S03 next touches the test module.)
2. Merge the two `from pydantic import` lines in `model.py` (ruff/isort).
3. TDD letter-breach in `9464125` (test fix in GREEN) — noted, substance held; no action.

## Gotchas for the Coder (from S01 knowledge.md, still true at pinned versions)
- pydantic v2.13: `Optional` needs explicit `= None`; list fields need `Field(default_factory=list)` (bare `= []` raises at class-def); cross-field rules go in `model_validator(mode="after")` returning `self`; enum auto-rejects unknown strings (no validator needed).
- `python-frontmatter` 1.3.0 uses `SafeLoader` by default — **never pass a `Loader=` override** (now in best-practices.md).

## Files touched (SHAs)
`b4140f3` test (RED) · `9464125` feat (GREEN) · `41ada47` test (RED) · `cffd3b1` feat (GREEN) · `0046a8a` docs. Full list: `touched-files.txt`.

## Next: S02 — deterministic confidence derivation (rigor: max)
Implement `confidence = f(confidence_basis)` per design.md's derivation rule (contested/low/high/medium ladder; `K_high` default 2 — operator-confirmable). `max` → separate RED/GREEN commits + maximally-adversarial Code+Security review. The schema fields it needs (`confidence`, `confidence_basis`) already exist from S01. Eval: E-04.1–E-04.4, E-02.4, G-08.
