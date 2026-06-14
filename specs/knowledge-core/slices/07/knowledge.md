# Knowledge: Slice S07 — CLI wiring, golden corpus, performance budget

_Feature: knowledge-core · Slice: S07 · Created: 2026-06-14 · Rigor: standard_

> Step-Researcher output. The final P1 slice: **integration only — no new logic.** Compose the
> existing S01–S06 validators/gate and lock their behavior with golden cases + a perf budget.

## What this slice delivers

1. `--sources-dir` CLI option on `validate` and `gate verify` (default `knowledge/sources`).
2. E-01.1: `validate` exit code matches the rule outcome (non-zero on any Tier-1 error, zero when
   clean) with a machine-readable error list.
3. The five P1 golden cases as integration tests + R-01 stability lock.
4. Performance/no-network budget: validate 1000 findings < 2 s, zero sockets.

## Existing pieces to compose (all real after S01–S06)

- `validate(graph, sources_dir=DEFAULT_SOURCES_DIR) -> ValidationResult(ok, errors, warnings)`.
- `verify_eligibility(finding, sources_dir) -> GateResult(eligible, failing_items)`.
- `build_graph(finding)` attaches the typed `Finding` to its node.
- `cli.py`: `validate` and `gate verify <path>` commands; `_load_finding`. Add a `sources_dir`
  option to both, default `DEFAULT_SOURCES_DIR`.

## Golden cases (exact verdicts to lock — eval-spec §golden, P1 subset)

| Case | Fixture | Verdict to assert |
|---|---|---|
| G-01 | `F-ising-tc.md` (+ `sources/S-onsager.md`) | `validate` ok, no errors; `verify_eligibility` eligible; `finding.confidence == medium` |
| G-02 | `F-ising-tc` with `excerpt_sha256` tampered (in-test override) | `validate` not ok; error startswith `excerpt_hash_mismatch` |
| G-03 | `F-ising-bad-atom.md` | error startswith `split-required` |
| G-05 | `F-tobramycin-v2.md` | error startswith `invariant_non_vacuity_missing` |
| G-08 | `F-syn-g08.md` | error startswith `confidence_not_derivable` |

All driven through `build_graph`→`validate` with `sources_dir = tests/fixtures/sources`. G-04,
G-06..G-13 are **P2/P3** (routing / JTMS / cite-or-flag) — explicitly out of P1; do not author them.

## Gotchas

- **Determinism / R-01:** the golden table is the regression lock — identical inputs must yield the
  identical verdict every run and across future slices. Assert exact error-code prefixes and exact
  `eligible`/`confidence` values (eval tolerance: enum/status/membership exact).
- **G-02 in-test tamper:** load `F-ising-tc` metadata, replace the `supported_by[0].excerpt_sha256`
  with `"0"*64`, rebuild the `Finding` — avoids committing a second near-identical fixture.
- **Perf:** synthesize 1000 findings cheaply (vary the id; reuse a minimal valid generative
  finding with no `supported_by` so no file I/O per finding). Loop `validate(build_graph(f))` and
  time it. Findings without a `confidence_basis`/sources are skipped by the hash floor (no I/O), so
  this measures pure-CPU Tier-1 cost. Budget < 2 s should pass with large headroom.
- **No network:** `monkeypatch.setattr(socket, "socket", raises)` then validate the corpus + one
  hash-bearing finding against the fixtures sources; if it completes, the deterministic path made
  zero network calls (E-01.10/perf row). The hash floor uses only `pathlib` + `hashlib` +
  `frontmatter` (local), so it must pass.
- **Exit-code (E-01.1):** test via `typer.testing.CliRunner` — a finding with a Tier-1 error →
  `exit_code == 1` and the error code present in `result.output`; a clean finding → `exit_code == 0`.
  Remember (S06 fix): `validate`'s exit keys off Tier-1 validity, **not** gate eligibility — a valid
  draft exits 0.
- **Single-pass optimization (carried):** only do it if the budget fails. The gate's
  `structurally_invalid` roll-up recomputes atomicity/confidence/excerpt and S05 double-loads
  sources; measure first, optimize only if needed, else leave noted for post-P1.

## Carried notes (status)

- Prose conjunctions → Tier-3 judge (P4) — not P1.
- `--sources-dir`, golden corpus, R-01, perf budget — **this slice**.
- After S07: Stage 10 (Pipeline Critic) + telemetry flow, then the iteration loop. Stage 10 is the
  orchestrator's job, not a coder slice.

## Test corpus shape

- `tests/test_golden.py` — the parametrized stability table + per-case named tests.
- `tests/test_perf.py` — timing + no-socket.
- `tests/test_cli.py` — extend with E-01.1 + `--sources-dir`.
- `tests/fixtures/F-ising-tc.md` — added (G-01). Others already exist.

## See also

- `specs/knowledge-core/eval-spec.md` E-01.1, golden cases, §"Non-functional / performance", R-01
- `specs/knowledge-core/slices/06/handoff.md` (S07 carried notes)
- `specs/knowledge-core/slice-plan.md` S07
