# STATUS — knowledge-core (Phase P1)

_Derived view, regenerated 2026-06-13. Do not edit by hand — regenerated from slice-plan +
latest handoff. Source of truth lives in the slice artifacts._

## Where we are right now

**6 of 7 pieces finished.** Just shipped S06 — `caramel gate verify` now runs the full
`verified`-eligibility checklist, computed mechanically (no AI in the loop). All the logic is built.
Next up: S07 (the last piece — wiring, golden-case tests, and the speed budget).

## Pieces

| # | Capability (user-visible outcome) | State |
|---|---|---|
| S01 | `validate` rejects findings missing required v0.2 fields / unknown enum values | ✅ done |
| S02 | `validate` rejects a finding whose stored `confidence` isn't licensed by its evidence basis (`confidence_not_derivable`) | ✅ done |
| S03 | `validate` enforces entailment-verdict eligibility + status inference (`missing_entailment_verdict`, `status_not_justified`) | ✅ done |
| S04 | `validate` flags non-atomic claims (`split-required`) | ✅ done |
| S05 | `validate` recomputes `excerpt_sha256` from local evidence (tamper/existence floor, no network) + difficult-source `review_required` | ✅ done |
| S06 | `gate verify` runs the full `verified`-eligibility checklist, computed not prompted | ✅ done |
| S07 | CLI commands wired + golden-case corpus + performance budget | ⬜ next |

## Health

- Tests: **61/61 green**.
- Last review: S06 — code PASS, security PASS (max rigor; 1 design fix in-slice: validate exit
  semantics).
- `draft`↔`disputed` + `None`-aggregate carries ✅ resolved as gate-ineligibility in S06.
- Open for **S07** (final slice): golden-corpus + R-01 regression; <2 s/1000-finding + no-network
  budget; `--sources-dir` flag; single-pass perf (gate roll-up + S05 double-load); E-01.1 exit-code
  contract. Prose conjunctions → Tier-3 judge (P4).
