# Step Spec: P2-S03 — golden corpus + performance budget + R-01

_Phase P2 · Rigor: standard · 2026-06-14_

## Outcome
P2 golden cases pass; `route`/`propagate` over 1000 findings each < 1 s, zero network/LLM; P1
golden cases stay deterministic (R-01).

## Golden
- G-04 invariant+non_vacuity_check → invariant set. G-06 retraction dirties synthesis → flagged.
- G-07 mutual confirmed contradiction → both flagged. G-09 dual-set exact partition (flagged empty).
- G-12 dirty/non-verified excluded → flagged. G-13 broken local evidence → not routable.
- perf route+propagate <1 s/1000, no socket. R-01 P1 G-01/02/03/05/08 unchanged.

## Wiring (composition, minimal new code)
- `compute_dirty(findings, sources, sources_dir=None)`: with sources_dir, a finding with non-empty
  `check_excerpt_hashes` (broken evidence) is a retraction root (G-13).
- `route` CLI computes the dirty set (load_sources + compute_dirty(sources_dir)) and passes it.

## Files
`propagate.py` (sources_dir param), `cli.py` (route computes dirty), `tests/test_p2_golden.py`,
`tests/test_perf.py`. Scope: no Tier-3/LLM; G-10/11 are P3.
