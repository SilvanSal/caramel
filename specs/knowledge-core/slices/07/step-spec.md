# Step Spec: Slice S07

_Feature: knowledge-core · Slice: S07 · Created: 2026-06-14 · Rigor: standard_

## User-visible outcome

A researcher can run `caramel validate <path>` and `caramel gate verify <path>` (optionally
`--sources-dir <dir>`) against any finding file and get a structured exit-code + error/eligibility
verdict; the five P1 golden cases (G-01 hash-match pass, G-02 hash-mismatch fail, G-03 conjunction
`split-required`, G-05 non-vacuity-missing fail, G-08 confidence-not-derivable fail) all pass as
pytest integration tests with their exact verdicts locked; and `validate` over a synthetic
1000-finding corpus completes in under 2 seconds with zero network/LLM calls asserted.

## Eval criteria this step satisfies

- **E-01.1** — `validate` exits non-zero with a machine-readable error list on any Tier-1 failure; zero only when all pass | unit | `test_validate_exit_code_matches_rule_outcome` | exit code + structured error payload
- **G-01** — `F-ising-tc` hash-match → `validate` pass, confidence derived `medium`, verified-eligible true | integration | `test_g01_*` | Onsager
- **G-02** — altered `excerpt_sha256` → `validate` fail `excerpt_hash_mismatch` | integration | `test_g02_*` |
- **G-03** — conjunction claim → `split-required` | integration | `test_g03_*` |
- **G-05** — invariant non-vacuity absent → `invariant_non_vacuity_missing` | integration | `test_g05_*` |
- **G-08** — synthesis high not licensed → `confidence_not_derivable` | integration | `test_g08_*` |
- **R-01** — G-01..G-12 P1 deterministic verdicts stable across slices | integration | `test_golden_cases_stable_across_slices` | (only the deterministic Tier-1 subset G-01/02/03/05/08 is in P1)
- **Performance budget** — `validate` < 2 s at 10³ findings; **0** network/LLM (assert no socket) | integration | `test_validate_corpus_under_budget`, `test_no_network_in_deterministic_path`

## Rigor

`standard` — CLI wiring + fixture authoring + assertions. **No new validator logic** — compose the
existing S01–S06 functions and exercise them against real fixtures. The no-network assertion reuses
S05's socket-monkeypatch pattern.

## Sub-tasks (TDD pairs)

### T1 (RED→GREEN) — `--sources-dir` CLI option + E-01.1 exit-code contract

- [ ] **T1 RED:** extend `tests/test_cli.py`: `test_validate_exit_code_matches_rule_outcome` (a
  finding with a Tier-1 error → exit 1 + the error code in output; a clean finding → exit 0); a
  `--sources-dir` test pointing `validate`/`gate verify` at `tests/fixtures/sources` so the G-01
  finding validates clean and the gate reports eligible.
- [ ] **T1 GREEN:** add a `--sources-dir` Typer option (default `knowledge/sources`) to
  `validate` and `gate verify` in `cli.py`, threaded into `validate(...)` / `verify_eligibility(...)`.

### T2 (RED→GREEN) — golden corpus + R-01 regression

- [ ] **T2 RED:** `tests/test_golden.py` — one parametrized `test_golden_cases_stable_across_slices`
  table asserting the exact verdict of each P1 golden case (G-01 pass+eligible+medium; G-02
  `excerpt_hash_mismatch`; G-03 `split-required`; G-05 `invariant_non_vacuity_missing`; G-08
  `confidence_not_derivable`), each driven through `build_graph`→`validate` (+ `verify_eligibility`
  for G-01) against `tests/fixtures/sources`. Plus per-case named tests `test_g01_*`…`test_g08_*`
  delegating to the table for eval-name traceability.
- [ ] **T2 GREEN:** ensure all fixtures exist (`F-ising-tc.md` added; G-02 = F-ising-tc with a
  tampered hash built in-test; G-03/G-05/G-08 fixtures already exist) and verdicts match.

### T3 (RED→GREEN) — performance + no-network budget

- [ ] **T3 RED:** `tests/test_perf.py`:
  - `test_validate_corpus_under_budget`: build 1000 synthetic valid findings, validate each,
    assert total wall-time < 2 s.
  - `test_no_network_in_deterministic_path`: monkeypatch `socket.socket` to raise; validate the
    corpus (and a hash-bearing finding against the fixtures sources) and assert it still completes
    — proving the Tier-1 path makes zero network calls.
- [ ] **T3 GREEN:** if the budget is not met, fold the gate's `structurally_invalid` roll-up and
  S05's double source-load into a single pass; otherwise record headroom and leave the
  optimization noted.

## Files this step will touch

- `src/caramel/cli.py` (modify) — `--sources-dir` option
- `tests/test_cli.py` (modify) — E-01.1 + `--sources-dir`
- `tests/test_golden.py` (new) — G-01/02/03/05/08 + R-01
- `tests/test_perf.py` (new) — perf + no-network budget
- `tests/fixtures/F-ising-tc.md` (new) — G-01 golden fixture

## Scope guards (do NOT implement here)

- No new validator/gate logic. No Tier-2 routing / Tier-3 judges (P2+). G-04/G-06..G-13 are P2/P3
  (routing/JTMS/cite-or-flag) — out of P1; only G-01/02/03/05/08 are deterministic Tier-1.
- No id→corpus index/store (files + git only). The 1000-finding corpus is synthesized in-test.

## Definition of done

- Named tests pass; full suite green. Budget met (<2 s/1000; no-socket assertion green).
- `caramel validate --sources-dir <dir>` and `caramel gate verify --sources-dir <dir>` work; exit
  codes match rule outcomes (E-01.1).
- R-01 locks the five golden verdicts. ASCII strings.
- `test-run.md` + `touched-files.txt` written. This is the final P1 slice → Stage 10 next.
