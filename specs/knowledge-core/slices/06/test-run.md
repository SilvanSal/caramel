# Test Run — Slice S06

_Feature: knowledge-core · Slice: S06 · 2026-06-14 · Rigor: max_

## Command

```
.venv/Scripts/python.exe -m pytest -q
```

## Result

```
61 passed in 0.76s
```

16 (S01) + 9 (S02) + 6 (S03) + 2 (S04) + 18 (S05) + **10 new for S06** (non-vacuity, gate
checklist, CLI).

## S06 named tests (eval-spec mapping)

| Eval ID | Test | File | Status |
|---|---|---|---|
| E-01.7 | `test_invariant_requires_non_vacuity_or_rationale` | `tests/test_structural.py` | ✅ pass |
| E-01.11 | `test_rationale_only_non_vacuity_is_review_required` | `tests/test_structural.py` | ✅ pass |
| E-02.1 | `test_verified_eligibility_full_checklist` (+ per-item flips) | `tests/test_gate.py` | ✅ pass |
| E-02.3 | `test_gate_verify_returns_failing_items` | `tests/test_gate.py` | ✅ pass |
| G-05 | `test_g05_invariant_non_vacuity_missing` | `tests/test_validate.py` | ✅ pass |
| CLI | `gate verify` ineligible exit 1; validate G-05; valid draft exits 0 | `tests/test_cli.py` | ✅ pass |

## End-to-end (user-visible outcome)

```
$ caramel gate verify tests/fixtures/F-tobramycin-v2.md
[caramel] gate verify F-tobramycin-v2.md | id=F-tobramycin-v2 | ineligible
  - confidence_basis_missing
  - structurally_invalid
exit=1

$ caramel validate tests/fixtures/F-tobramycin-v2.md
... | tier1=fail | gate=ineligible | verdict=FAIL
  - invariant_non_vacuity_missing: invariant F-tobramycin-v2 has no non_vacuity_check result ...
exit=1
```

## TDD ledger

| Pair | RED | GREEN |
|---|---|---|
| non-vacuity error + rationale review (E-01.7/.11/G-05) | `b341df6` | `f531cfe` |
| eligibility gate checklist (E-02.1/E-02.3) | `01e7d3b` | `d032f4a` |
| CLI `gate verify` + validate exit-semantics fix | — (smoke) | `85eaf7c` |

## Notes

- The gate is **computed, not prompted** — pure composition of the offline S02–S05 checks +
  non-vacuity. No LLM, no network.
- **Design fix found while testing:** `validate` previously exited non-zero on gate ineligibility,
  conflating "structurally invalid" with "not yet verified-eligible." Fixed — `validate` keys its
  exit on Tier-1 validity; eligibility is reported (info) and is exit-affecting only in `gate
  verify`. A valid draft now exits 0.
- Carried decisions resolved here: `draft`↔`disputed` (gate item 3/5, no status mutation) and
  `None`-aggregate → `medium` (fails gate item 3; S02 unchanged).
- Cosmetic `status=StatusEnum.draft` → `status=draft` fixed opportunistically.
- Operator committed two strategy docs in parallel (`2c0e257`, `6ba9fa2`) — docs-only, no code
  impact.
