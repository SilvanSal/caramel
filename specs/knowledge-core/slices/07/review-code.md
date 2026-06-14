# Code Review — Slice S07

_Reviewer: Code-Reviewer · 2026-06-14 · Rigor: standard_

**Scope:** `cli.py` (`--sources-dir`), `tests/test_golden.py` (new), `tests/test_perf.py` (new),
`tests/test_cli.py` (E-01.1 + option), `F-ising-tc.md` fixture.

## Verdict: **PASS** (1 advisory warn, none blocking)

## Correctness

- `--sources-dir` is a single shared `typer.Option` threaded into both `validate` and
  `gate verify`; default `DEFAULT_SOURCES_DIR`. Verified clean for G-01 against the fixtures
  sources (validate PASS + gate eligible, exit 0). ✅
- **No new validator/gate logic** — S07 composes S01–S06. The golden table drives each case through
  the real `build_graph`→`validate` (+ `verify_eligibility` for G-01) path, asserting exact
  verdicts. ✅
- **R-01 stability** asserts determinism (a second run is byte-identical). G-02 is derived in-test
  from G-01 by tampering `excerpt_sha256` (via `model_dump` → rebuild) — avoids a duplicate
  fixture and proves the tamper path. ✅
- E-01.1 exit-code contract tested both directions (Tier-1 error → exit 1 + code in output; clean →
  exit 0), consistent with the S06 fix (validate exit keys off validity, not eligibility). ✅
- Perf: 1000 synthetic sourceless findings validated well under 2 s; no-network test monkeypatches
  `socket.socket` and still validates a hash-bearing finding (local file read only). ✅

## Warn (advisory — not blocking)

1. **Wall-clock timing test.** `test_validate_corpus_under_budget` asserts `< 2.0 s`; absolute
   timing is machine-dependent and could flake on a heavily loaded/slow runner. Mitigated by large
   headroom (~0.5 s for the *entire* 75-test suite). If it ever flakes in CI, switch to
   `pytest-benchmark` or raise the bound with a comment; not worth changing now.

## Scope discipline

- G-04/G-06..G-13 (routing/JTMS/cite-or-flag) correctly **absent** — P2/P3. No id→corpus store
  (files + git only); the 1000-finding corpus is synthesized in-test. ✅
- Single-pass optimization correctly **deferred** (budget met with headroom), as the step-spec
  directed. ✅

## TDD integrity

One genuine RED→GREEN pair for the `--sources-dir` option (`26e7c31`→`cc77b25`; RED failed with
Typer usage exit 2). The golden/perf commits lock already-shipping behavior and are honestly
labeled as such (no manufactured RED). ✅
