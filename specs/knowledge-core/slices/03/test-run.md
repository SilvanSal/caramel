# Test Run — Slice S03

_Feature: knowledge-core · Slice: S03 · 2026-06-13 · Rigor: standard_

## Command

```
.venv/Scripts/python.exe -m pytest -q
```

## Result

```
31 passed in 0.70s
```

16 (S01) + 9 (S02) + **6 new for S03**.

## S03 named tests (eval-spec mapping)

| Eval ID | Test | File | Status |
|---|---|---|---|
| E-01.3 | `test_evidence_requires_entailment_verdict_for_verified` | `tests/test_structural.py` | ✅ pass |
| E-02.2 | `test_entailment_verdict_drives_status` | `tests/test_structural.py` | ✅ pass |
| E-01.2 | `test_evidence_requires_supported_by` | `tests/test_structural.py` | ✅ pass |
| E-01.6 | `test_unverifiable_cannot_be_evidence` | `tests/test_structural.py` | ✅ pass |
| E-01.9 | `test_assumption_requires_risk_and_no_evidence` | `tests/test_structural.py` | ✅ pass |
| E-01.3 (e2e) | `test_verified_evidence_without_entailment_fails_end_to_end` | `tests/test_validate.py` | ✅ pass |

## End-to-end (user-visible outcome)

```
$ caramel validate tests/fixtures/F-verified-no-entailment.md
[caramel] validate F-verified-no-entailment.md | id=F-verif-noent status=StatusEnum.verified | graph_nodes=1 | tier1=fail | gate=eligible | verdict=FAIL
  - missing_entailment_verdict: status 'verified' but a supported_by entry of F-verif-noent has no entailment.verdict - not verified-eligible
exit=1
```

## TDD ledger

| Pair | RED | GREEN |
|---|---|---|
| Entailment-verdict eligibility (E-01.3) | `fcb5234` | `c6e81f2` |
| Status inference + over-claim (E-02.2) | `973bf1d` | `886791e` |
| Canonical confirmations (E-01.2/.6/.9) + e2e fixture | — (behavior ships in S01) | `73bb2b9` |

## Notes

- E-01.2/.6/.9 logic was already enforced by S01's `Finding._check_level1_rules`; S03 adds the
  eval-spec-canonical-named tests rather than duplicating the rules. No new validator logic for
  those three (a violating finding cannot be constructed).
- **Difficult-source extraction metadata NOT implemented** (deferred to S05 per operator
  instruction). S03 touches no source metadata.
- Pre-existing S01 cosmetic (`status=StatusEnum.draft` repr in CLI output) unchanged — S07.
