# Test Run — Slice S05

_Feature: knowledge-core · Slice: S05 · 2026-06-13 · Rigor: max_

## Command

```
.venv/Scripts/python.exe -m pytest -q
```

## Result

```
50 passed in 0.75s
```

16 (S01) + 9 (S02) + 6 (S03) + 2 (S04) + **17 new for S05** (excerpt unit + hash floor + Source
schema + warnings + e2e).

## S05 named tests (eval-spec mapping)

| Eval ID | Test | File | Status |
|---|---|---|---|
| E-01.4 | `test_excerpt_hash_required_for_html_optional_for_pdf` | `tests/test_excerpt.py` | ✅ pass |
| E-01.10 | `test_excerpt_hash_requires_local_evidence_material` (no-socket) | `tests/test_excerpt.py` | ✅ pass |
| G-01 | `test_g01_matching_excerpt_hash_passes` / `test_g01_matching_hash_passes_via_validate` | `test_excerpt.py` / `test_validate.py` | ✅ pass |
| G-02 | `test_g02_altered_excerpt_hash_mismatch` / `test_g02_excerpt_hash_mismatch_fails_via_validate` | `test_excerpt.py` / `test_validate.py` | ✅ pass |
| G-13 | `test_g13_removed_evidence_is_missing_local_evidence` | `tests/test_excerpt.py` | ✅ pass |
| (op §9) | `test_difficult_source_surfaces_review_required` / `test_difficult_source_warning_does_not_fail_validation` | `test_excerpt.py` / `test_validate.py` | ✅ pass |

Plus: passage extract/normalize/hash primitives; Source extraction-metadata parsing + enum
rejection; `evidence_count >= 0`; path-traversal id guard; backward-compat skip rule.

## Trust-boundary assertions (max rigor)

- **No network:** `test_excerpt_hash_requires_local_evidence_material` monkeypatches
  `socket.socket` to raise; the hash floor still computes and detects missing material. ✅
- **Path traversal:** `test_bad_source_id_does_not_escape_sources_dir` — an id like
  `S-../../etc/passwd` is rejected by the `^S-[A-Za-z0-9._-]+$` guard before any path is built. ✅
- **Backward-compat:** `test_absent_source_without_hash_is_skipped` — pre-S05 findings citing a
  source with no `S-*.md` and no claimed hash are deferred, not failed; full suite confirms S02–S04
  fixtures still pass. ✅

## TDD ledger

| Pair | RED | GREEN |
|---|---|---|
| passage extract/normalize/hash | `488c7a6` | `fa5bfb0` |
| Source extraction metadata + evidence_count≥0 | `f5b2110` | `3efe4de` |
| hash floor (G-01/G-02/G-13/E-01.4/E-01.10) | `0783b17` | `fa6f890` |
| review_required warnings + validate/CLI wiring | `975482f` | `49cd6c5` |

## Notes

- Difficult-source handling is **declarative only** — no Excel/PDF/OCR/document parsing.
- CLI uses the default `knowledge/sources` dir; a `--sources-dir` flag is deferred to S07 CLI
  wiring (the e2e hash paths are proven via `validate(sources_dir=...)` in `test_validate.py`).
- Carried `evidence_count >= 0` and the double-`pydantic`-import merge (S01/S02 carries) were
  folded in here since `model.py`/`test_model.py` were open.
