# Code Review — P2-S03

_Code-Reviewer · 2026-06-14 · standard_

**PASS**. Integration only: G-04/06/07/09/12/13 composed from route+compute_dirty; the one new line of core logic is the `compute_dirty(sources_dir=)` evidence hook (broken evidence -> retraction root, G-13), offline via check_excerpt_hashes. route CLI now computes+applies dirty (+--sources-dir). Perf <1s/1000 with headroom. R-01 P1 goldens unchanged. Deterministic (sorted).
