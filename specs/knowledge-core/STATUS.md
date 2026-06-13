# STATUS — knowledge-core (Phase P1)

_Derived view, regenerated 2026-06-13. Do not edit by hand — regenerated from slice-plan +
latest handoff. Source of truth lives in the slice artifacts._

## Where we are right now

**5 of 7 pieces finished.** Just shipped S05 — evidence is now hash-checked against the locally
stored passage (tamper/existence floor, no network), and hard-to-extract sources raise a
`review_required` flag. Next up: S06 (the full `verified`-eligibility gate — the last logic slice).

## Pieces

| # | Capability (user-visible outcome) | State |
|---|---|---|
| S01 | `validate` rejects findings missing required v0.2 fields / unknown enum values | ✅ done |
| S02 | `validate` rejects a finding whose stored `confidence` isn't licensed by its evidence basis (`confidence_not_derivable`) | ✅ done |
| S03 | `validate` enforces entailment-verdict eligibility + status inference (`missing_entailment_verdict`, `status_not_justified`) | ✅ done |
| S04 | `validate` flags non-atomic claims (`split-required`) | ✅ done |
| S05 | `validate` recomputes `excerpt_sha256` from local evidence (tamper/existence floor, no network) + difficult-source `review_required` | ✅ done |
| S06 | `gate verify` runs the full `verified`-eligibility checklist, computed not prompted | ⬜ next |
| S07 | CLI commands wired + golden-case corpus + performance budget | ⬜ coming up |

## Health

- Tests: **51/51 green**.
- Last review: S05 — code PASS, security PASS (max rigor; 1 footgun fixed in-slice).
- Difficult-source requirement (`831390f`) folded into S05 per operator decision (current-decisions
  §9) — done, declarative-only (no parser).
- Open advisories carried forward: prose conjunctions → Tier-3 judge (P4); `draft`↔`disputed`
  normalization + `None`-aggregate → `medium` → **S06**; double source-load + CLI `--sources-dir` →
  **S07**; `evidence_count ge=0` ✅ done; double-pydantic-import ✅ done.
