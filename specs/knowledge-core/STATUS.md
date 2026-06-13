# STATUS — knowledge-core (Phase P1)

_Derived view, regenerated 2026-06-13. Do not edit by hand — regenerated from slice-plan +
latest handoff. Source of truth lives in the slice artifacts._

## Where we are right now

**4 of 7 pieces finished.** Just shipped S04 — a claim that secretly bundles two statements is
flagged `split-required`. Next up: S05 (the evidence-hash tamper/existence floor — highest-rigor
slice, and where the deferred difficult-source work gets folded in).

## Pieces

| # | Capability (user-visible outcome) | State |
|---|---|---|
| S01 | `validate` rejects findings missing required v0.2 fields / unknown enum values | ✅ done |
| S02 | `validate` rejects a finding whose stored `confidence` isn't licensed by its evidence basis (`confidence_not_derivable`) | ✅ done |
| S03 | `validate` enforces entailment-verdict eligibility + status inference (`missing_entailment_verdict`, `status_not_justified`) | ✅ done |
| S04 | `validate` flags non-atomic claims (`split-required`) | ✅ done |
| S05 | `validate` recomputes `excerpt_sha256` from local evidence (tamper/existence floor, no network) — folds in difficult-source metadata | ⬜ next |
| S06 | `gate verify` runs the full `verified`-eligibility checklist, computed not prompted | ⬜ coming up |
| S07 | CLI commands wired + golden-case corpus + performance budget | ⬜ coming up |

## Health

- Tests: **33/33 green**.
- Last review: S04 — code PASS, security PASS.
- **Re-plan flag (before S05):** operator added a "difficult-source / human-check" requirement
  (`831390f`); deferred to S05 per instruction. The current plan doesn't cover it yet —
  Slice-Planner should fold it into S05 before S05 is researched.
- Open advisories carried forward: prose conjunctions → Tier-3 judge (P4); `draft`↔`disputed`
  normalization (S06); `None`-aggregate → `medium` (S06); `evidence_count ge=0` schema constraint;
  S01 test-helper cleanups.
