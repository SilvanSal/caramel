# Handoff — P3-S01 → P3-S02

_Stage 09 · 2026-06-14 · Phase P3 · max_

## Delivered
Cite-or-flag gate (US-06). New `src/caramel/citegate.py`: `load_symbol_manifest`,
`check_cite_or_flag(symbols, findings, dirty) -> CiteFlagResult(passed, cited, flagged, uncited,
blocked, review_notes, symbols)`, `write_verdict_file` (deterministic sorted JSON). CLI
`caramel gate cite-or-flag --manifest --findings-dir [--sources-dir] [--out]` (exit 1 on
uncited/blocked). Reuses P2 `compute_dirty` for verified-and-not-dirty. **102/102 green** (E-06.1-5).

## For P3-S02 (golden + R-01 — final P3 slice, standard)
- **G-10:** a domain-critical symbol (`compute_critical_temp`) with no implemented_by + no
  assumption -> `gate cite-or-flag` fail, symbol named. (Essentially `test_cite_or_flag_blocks_*`
  as a golden.)
- **G-11:** same symbol with `implemented_by -> F-ising-tc` (verified) + `honor_verdict: neutral`
  -> pass, honor_verdict surfaced as a review note, no block.
- **R-01:** all prior goldens (G-01..G-13) deterministic. Add a consolidated assertion.
- Build a small fixture corpus (a verified finding whose implemented_by matches the symbol) +
  a symbol manifest under tests/fixtures.

## Advisory carried
- blocked>flagged precedence when a symbol has both a dirty citation and an assumption (documented).

## Next: P3-S02 — golden G-10/G-11 + R-01 (standard). Then P3 complete -> MVP-VIABILITY proof.
