# STATUS — knowledge-core (Phase P1)

_Derived view, regenerated 2026-06-13. Do not edit by hand — regenerated from slice-plan +
latest handoff. Source of truth lives in the slice artifacts._

## Where we are right now

**2 of 7 pieces finished.** Just shipped S02 — confidence is now derived from evidence and a
finding can no longer self-report its confidence. Next up: S03 (Tier-1 structural validators).

## Pieces

| # | Capability (user-visible outcome) | State |
|---|---|---|
| S01 | `validate` rejects findings missing required v0.2 fields / unknown enum values | ✅ done |
| S02 | `validate` rejects a finding whose stored `confidence` isn't licensed by its evidence basis (`confidence_not_derivable`) | ✅ done |
| S03 | `validate` enforces evidence / entailment-verdict / verifiable / assumption structural rules + status inference | ⬜ next |
| S04 | `validate` flags non-atomic claims (`split-required`) | ⬜ coming up |
| S05 | `validate` recomputes `excerpt_sha256` from local evidence (tamper/existence floor, no network) | ⬜ coming up |
| S06 | `gate verify` runs the full `verified`-eligibility checklist, computed not prompted | ⬜ coming up |
| S07 | CLI commands wired + golden-case corpus + performance budget | ⬜ coming up |

## Health

- Tests: **25/25 green**.
- Last review: S02 — code PASS, security PASS (max rigor).
- Open advisories carried forward: `None`-aggregate → `medium` (decide in S03/S06);
  `evidence_count ge=0` schema constraint; S01 test-helper cleanups.
- Note: operator strategy docs (`reports/startup-strategy.md`, `input/landscape-report.md`) are
  being edited in parallel — out of scope for the build, left untouched.
