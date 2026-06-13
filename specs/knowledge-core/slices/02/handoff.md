# Handoff — Slice S02 → S03

_Stage 09 · 2026-06-13 · feature knowledge-core, Phase P1 · Rigor: max_

## What S02 delivered

Deterministic, offline confidence derivation is now real. `caramel validate <path>` recomputes a
finding's `confidence` from its `confidence_basis` and **rejects any self-reported value that the
basis does not license**, with error code `confidence_not_derivable`. Confidence is derived,
never trusted as stored — the trust signal the S06 `verified`-eligibility gate will depend on.

New module `src/caramel/confidence.py`:
- `fold_aggregate_entailment(verdicts)` — order-independent fold over `supported_by[].entailment`
  verdicts, priority `contradict > neutral > partial > support`; empty → `None` (E-04.4).
- `derive_confidence(basis, kind, *, k_high=K_HIGH)` — the design.md ladder, first-match-wins:
  `contested` (confirmed contradiction) → `low` floor (neutral/contradict aggregate or red
  integrity) → `high` gate (support ∧ green ∧ count ≥ K_high ∧ none_found ∧ synthesis-parent-floor)
  → `medium` otherwise (E-04.1/.2/.3).
- `check_confidence(finding)` — recomputes the aggregate from per-source verdicts (flagging a
  disagreeing stored basis), derives, and emits `confidence_not_derivable` when the stored
  `confidence` disagrees (E-02.4, G-08).

New `src/caramel/config.py`: `K_HIGH = 2` (operator-confirmed 2026-06-13), injected as a keyword
default — tunable without touching validation logic.

`validate()` is no longer the always-pass stub for confidence: `build_graph` now attaches the
typed `Finding` to its node, and `validate()` aggregates `check_confidence` across nodes.
**25/25 tests pass** (16 carried from S01 + 9 new).

## Real vs still-stubbed (updated P1 slice map)

- **Real now:** typed schema + Level-1 rules (S01); **confidence derivation + stored≠derived
  rejection (S02)**.
- **Still stub / not yet implemented:**
  - Tier-1 structural validators (evidence/entailment-verdict/verifiable/assumption) + status
    transitions (E-02.2) = **S03** (next, `standard`).
  - Atomicity heuristic (`split-required`) = **S04**.
  - `excerpt_sha256` local-recompute floor = **S05** (`max`).
  - Non-vacuity + full `verified`-eligibility checklist gate = **S06** (`max`); `gate.py` is
    still the hard-coded-eligible skeleton stub.
  - CLI golden-corpus + performance/no-network assertions = **S07**.

## Decisions locked this slice

- **K_high = 2**, operator-confirmed. Single supporting source → `medium`; `high` needs ≥ 2
  distinct supporting sources plus the rest of the gate. Lives in `config.K_HIGH`.

## Carried notes (review warns — sweep later, not blocking)

1. **`aggregate_entailment is None` → `medium`** (S03/S06 decision). A populated `confidence_basis`
   with a null aggregate and no foldable per-source verdicts derives `medium`; the design rule is
   silent on `None`. **S03** owns entailment-presence (structural) — decide there whether a
   populated basis must carry a non-null aggregate, or have **S06**'s gate reject `None`-aggregate
   findings from `verified` eligibility. No eval criterion exercises it today.
2. **`evidence_count` unconstrained.** Add `ge=0` to `ConfidenceBasis.evidence_count` — a schema
   field constraint. Harmless to S02 (negative simply never reaches `high`); fold into S03 when it
   next touches the schema, or S01's model.
3. **S01 carries still open** (not touched by S02, by design): fragile `_minimal_finding()` helper
   defaults `kind="evidence"`+`supported_by` (make it kind-neutral `convention`); merge the two
   `from pydantic import` lines in `model.py`. Address when S03 next edits `model.py` / the test
   module.
4. **Cosmetic:** CLI prints `status=StatusEnum.draft` (enum repr) not `draft`. Fix in S07
   CLI-polish.

## Gotchas for the next Coder (pinned versions, still true)

- `use_enum_values=False` → model fields hold enum **members**; compare against
  `EntailmentVerdict.support`, not `"support"`. `.value` for the string.
- `model_copy(update=...)` does not re-run validators (used in `check_confidence` to swap in the
  folded aggregate — safe because the value is a typed enum member).
- The confidence check is **pure/offline**; keep S03's structural checks the same (no I/O) so the
  S07 no-network assertion stays trivially true.

## Drift observed (logged, not absorbed)

The operator committed strategy docs (`input/landscape-report.md`, `reports/startup-strategy.md`,
commit `91b2741`) at the base of S02 and continued editing `reports/startup-strategy.md` during
the slice. **Docs-only, unrelated to S02 code** — left as-is per the drift-check "leave" path.
S03's pre-slice drift check should expect these doc edits as out-of-scope.

## Files touched (SHAs)

`e8f6394` test (RED-A) · `d3d9a80` feat (GREEN-A, fold) · `5cb195e` test (RED-B) ·
`c725d1e` feat (GREEN-B, config+derive) · `4738706` test (RED-C) · `4c3f12c` feat (GREEN-C, wire)
· docs: test-run/touched-files, review cluster, this handoff. Full list: `touched-files.txt`.

## Next: S03 — Tier-1 structural/field validators (rigor: standard)

Implement the four structural rules (evidence⇒non-empty supported_by; entailment-verdict
presence blocks eligibility; `verifiable:false`+evidence fails with 3 legal-target hints;
assumption without `assumption_risk` / with non-empty supported_by fails), each with a distinct
error code, plus E-02.2 status inference (`partial`/`neutral` → keep `draft`; `contradict` →
`disputed`). Depends on S01 (typed fields) and S02 (confidence wired before eligibility status is
testable). While here, resolve carried-note #1 (None aggregate) and consider #2 (`evidence_count
ge=0`) and the S01 test-helper carries.
