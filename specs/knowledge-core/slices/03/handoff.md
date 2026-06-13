# Handoff — Slice S03 → S04

_Stage 09 · 2026-06-13 · feature knowledge-core, Phase P1 · Rigor: standard_

## What S03 delivered

`caramel validate <path>` now enforces the entailment/status structural rules. New module
`src/caramel/structural.py`:

- `check_structural(finding) -> list[str]`:
  - **E-01.3** — a `status: verified`, `kind: evidence` finding with any `supported_by[]` entry
    lacking `entailment` is rejected (`missing_entailment_verdict`); a draft finding is exempt.
  - **E-02.2** — a finding declaring `status: verified` whose entailment implies a lesser status
    is rejected (`status_not_justified: ... entailment implies '<inferred>'`).
- `infer_status(finding) -> StatusEnum` — pure, non-mutating: any `contradict`→`disputed`; else
  any `partial`/`neutral`→`draft`; else unchanged.

`validate()` now aggregates `check_structural` alongside `check_confidence`. The CLI surfaces
these automatically. **31/31 tests pass** (16 S01 + 9 S02 + 6 S03).

E-01.2/.6/.9 were already enforced by S01's `Finding._check_level1_rules`; S03 confirmed them
under the eval-spec canonical names rather than duplicating logic.

## Real vs still-stubbed (updated P1 slice map)

- **Real now:** typed schema + Level-1 rules (S01); confidence derivation + stored≠derived (S02);
  **entailment-verdict eligibility + status inference (S03)**.
- **Still stub / not implemented:**
  - Atomicity heuristic (`split-required`) = **S04** (next, `standard`).
  - `excerpt_sha256` local-recompute floor = **S05** (`max`) — **also now owns the deferred
    difficult-source extraction metadata** (see re-plan note below).
  - Non-vacuity + full `verified`-eligibility checklist gate = **S06** (`max`); `gate.py` still
    the hard-coded-eligible stub.
  - CLI golden corpus + performance/no-network assertions = **S07**.

## ⚠ Slice-plan re-plan note (action before S05)

The operator added a **"Difficult-source / human-check boundary"** to `requirements.md` and
`design.md` (commit `831390f`): a new US-01 acceptance criterion — *a finding whose cited local
source is marked extraction-difficult / low-confidence / locator-ambiguous must surface a
`review_required` / human-check-required condition* — plus optional source metadata fields
(`source_format`, `extraction_method`, `extraction_confidence`, `locator_ambiguity`,
`human_checked`, `human_check_reason`) and a "no universal document parser" non-requirement.

Per operator instruction (2026-06-13) this was **deliberately not implemented in S03** (S03 does
not cleanly touch source metadata). It is **deferred to S05** (source-handling) or a dedicated
slice. **The current S01–S07 plan does not cover this criterion** — the Slice-Planner should fold
it into S05's scope (or insert a slice) **before S05 is researched**. This is a recorded re-plan
trigger, not an ad-hoc absorption.

## Carried notes (advisory — sweep later, not blocking)

1. **Non-`verified` status normalization** (S03 code-review #1): `infer_status` reports
   `disputed` for a `draft`+`contradict` finding, but `check_structural` only enforces the upward
   `verified` over-claim. Decide `draft`↔`disputed` normalization in **S06** (gate / status
   management). No P1 eval requires it.
2. **`aggregate_entailment is None` → `medium`** (S02 carry): re-routed to **S06** gate.
3. **`evidence_count ge=0`** schema constraint (S02 security advisory): fold into S05/S06 when the
   schema is next edited.
4. **S01 `_minimal_finding` fragility / double pydantic import**: still open — S03 created a new
   test module and did not edit `test_model.py`, so the original "when S03 next touches
   test_model.py" condition did not trigger.
5. **Cosmetic**: CLI prints `status=StatusEnum.draft` (enum repr) — fix in S07 CLI-polish.

## Gotchas for the next Coder (pinned versions, still true)

- `use_enum_values=False` → compare enum **members**, not strings; `.value` for the display
  string. Keep error strings **ASCII** (Windows console renders non-ASCII as mojibake).
- `SupportedBy.entailment` is optional; when present its `verdict` is required — so "missing
  verdict" == `entailment is None`.
- Structural/confidence checks are **pure/offline** — keep S04's atomicity heuristic the same (it
  only needs the `claim` string) so S07's no-network assertion stays trivially true.

## Files touched (SHAs)

`fcb5234` test (RED) · `c6e81f2` feat (GREEN, E-01.3) · `973bf1d` test (RED) · `886791e` feat
(GREEN, E-02.2 + wire) · `73bb2b9` test (GREEN, canonical + e2e) · docs commits. Full list:
`touched-files.txt`.

## Next: S04 — Tier-1 atomicity validator (rigor: standard)

Flag a claim string containing a bare conjunction of two independent predicates with error code
`split-required`, blocking `verified` eligibility, while a single-predicate claim with qualifiers
passes (E-01.5, G-03). Heuristic on the `claim` string only — define the conjunction boundary
conservatively (bare top-level coordinating conjunctions only; do not false-positive on qualifier
phrases like "kT_c/J = 2.269 with β = 1/8"). Document the heuristic boundary in S04's knowledge.md.
Depends only on S01 (typed `claim` string).
