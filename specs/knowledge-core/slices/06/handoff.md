# Handoff — Slice S06 → S07

_Stage 09 · 2026-06-14 · feature knowledge-core, Phase P1 · Rigor: max_

## What S06 delivered

The mechanical `verified`-eligibility gate and the non-vacuity validator — the last logic slice.

- **Non-vacuity** (`structural.py`, validate path): `check_non_vacuity` →
  `invariant_non_vacuity_missing` when an `invariant`/`constraint` claim has neither a
  `non_vacuity_check` result nor a non-blank `non_vacuity_rationale` (E-01.7/G-05).
  `non_vacuity_review` → `review_required` warning for a rationale-only invariant (E-01.11).
- **The gate** (`gate.py`): `verify_eligibility(finding, sources_dir) -> GateResult` composes the
  S02–S05 checks + non-vacuity into a deterministic, ordered checklist —
  `not_atomic` / `not_verifiable` / `entailment_not_all_support` / `confidence_basis_missing` /
  `confirmed_contradiction` / `synthesis_derivation_unsupported` / `confidence_mismatch` /
  `structurally_invalid`. **Computed, not prompted** (E-02.1/E-02.3); no LLM, no network.
- **CLI**: new `caramel gate verify <path>` (exit 1 + item list when ineligible); `validate` now
  uses the real gate and its exit code keys off Tier-1 validity only (a valid draft exits 0; gate
  ineligibility is reported as info).

**61/61 tests pass.** `gate.py` and `validate.py` are no longer stubs.

## Real vs still-stubbed (updated P1 slice map)

- **Real now:** schema+Level-1 (S01); confidence (S02); entailment/status (S03); atomicity (S04);
  excerpt-hash floor + difficult-source (S05); **non-vacuity + verified-eligibility gate (S06)**.
- **Remaining:** **S07** — wire/round out the CLI, the golden-case corpus, the regression harness
  (R-01), and the performance/no-network budget. **No new validator logic** — S07 is integration
  glue + fixtures + assertions.

## Carried decisions resolved this slice

- `draft`↔`disputed` normalization (S03 carry) and `None`-aggregate → `medium` (S02 carry): both
  resolved as **gate ineligibility** (items 3/5), no hard errors, no status mutation. S02/S03 code
  unchanged. Closed.

## Carried notes for S07 (the last slice)

1. **Golden corpus + R-01 regression:** assemble the P1 golden cases as pytest integration tests
   and assert G-01..G-12 deterministic verdicts are stable across slices
   (`test_golden_cases_stable_across_slices`). Fixtures already exist for G-01/G-02/G-03/G-05/G-08
   and the source files in `tests/fixtures/sources/`.
2. **Performance/no-network budget:** `validate` over a synthetic 1000-finding corpus < 2 s with a
   no-socket assertion over the whole Tier-1 path (reuse S05's monkeypatch pattern).
3. **`--sources-dir` CLI flag:** add so the CLI can point at a corpus's sources (today both
   `validate` and `gate verify` use `DEFAULT_SOURCES_DIR = knowledge/sources`).
4. **Single-pass efficiency:** fold the gate's `structurally_invalid` roll-up and S05's double
   source-load into one validation pass (perf budget) — `verify_eligibility` currently recomputes
   atomicity/confidence/excerpt.
5. **`exit code wiring (E-01.1):** make `validate`'s structured-error/exit-code contract explicit
   and tested (`test_validate_exit_code_matches_rule_outcome`).
6. Boundary note: the gate ignores `status` and passes conventions vacuously on item 3 — fine for
   P1 (gate targets evidence/synthesis); revisit if conventions route through `verified`.
7. Prose conjunctions → Tier-3 atomicity judge (P4), not P1.

## Gotchas for S07

- S07 invents **no new logic** — compose the existing validators under the CLI and exercise them
  against real fixtures. Keep everything offline (the no-network assertion must stay trivially true).
- The golden cases assert *exact* enum/status/error-code/eligibility values (eval-spec tolerance
  note) — reuse the existing fixtures and the `verify_eligibility` / `validate` outputs.
- ASCII strings; `DEFAULT_SOURCES_DIR`; `frontmatter` SafeLoader.

## Drift observed (logged, not absorbed)

The operator committed strategy docs during the slice (`2c0e257` defensibility thesis, `6ba9fa2`
neo4j landscape) — docs-only, unrelated to S06 code. S07's pre-slice drift check should expect them.

## Files touched (SHAs)

`b341df6`→`f531cfe` (non-vacuity) · `01e7d3b`→`d032f4a` (gate + CLI) · `85eaf7c` (CLI test + exit
fix) · docs. Full list: `touched-files.txt`.

## Next: S07 — CLI commands, golden-case corpus, performance budget (rigor: standard)

Wire `validate`/`gate verify` exit-code contract (E-01.1), author the five P1 golden cases as
integration tests (G-01, G-02, G-03, G-05, G-08), seed the R-01 regression, and assert the
< 2 s / 1000-finding, zero-network/LLM budget. Depends on S01–S06 (all real now). This is the final
P1 slice — after it, Stage 10 (pipeline critique) and the iteration loop.
