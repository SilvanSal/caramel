# Code Review — Slice S05

_Reviewer: Code-Reviewer · 2026-06-13 · Rigor: max (maximally adversarial)_

**Scope:** `src/caramel/excerpt.py` (new), `model.py` (Source fields + `evidence_count` ge),
`validate.py` (warnings + sources_dir + wire), `cli.py` (warning print), tests + fixtures.

## Verdict: **PASS** (1 fix applied; 2 advisory warns)

## Correctness

- The resolution rules in `check_excerpt_hashes` match the step-spec/§9 decision table exactly:
  absent source (+hash → `missing_local_evidence`, else skip); absent passage (+hash →
  `missing_local_evidence`, pdf → ok, else `missing_local_evidence`); present passage (mismatch →
  `excerpt_hash_mismatch`, match → ok, no-hash+pdf → ok, no-hash+non-pdf → `excerpt_hash_required`).
  All five eval IDs (E-01.4/E-01.10/G-01/G-02/G-13) are green, plus the §9 warning. ✅
- **Backward-compat skip rule** verified: the full S02–S04 suite still passes (those fixtures cite
  sources with no `S-*.md` and no hash → skipped, not failed). ✅
- `normalize_passage` is the documented hash preimage (LF, outer strip, inner preserved). Hashing is
  pure and deterministic. ✅
- Schema additions are correctly optional; `evidence_count` now `Field(ge=0)` (folded S02 advisory);
  double `pydantic` import merged (S01 carry). ✅
- Warnings are cleanly separated from errors: a `review_required` source warns but keeps `ok=True`
  (`test_difficult_source_warning_does_not_fail_validation`). ✅

## Fix applied during review

- Case-insensitive `excerpt_sha256` comparison (see `review-security.md`) — a real false-positive
  on the trust boundary. Fixed + regression test.

## Warns (advisory — not blocking)

1. **Double source load.** `_load_source` runs once in `check_excerpt_hashes` and again in
   `check_source_extraction` for every `supported_by` entry — two file reads + frontmatter parses
   per source. Correct, but for a large corpus this doubles source I/O. Consider loading each
   source once and passing the parsed `(meta, body)` to both checks (or a small per-validate cache).
   Defer to S07 (performance budget: <2 s / 1000 findings) where this is measured.
2. **CLI cannot point at a non-default sources dir.** `validate_cmd` uses the
   `DEFAULT_SOURCES_DIR` (`knowledge/sources`); the e2e hash paths are proven via
   `validate(sources_dir=...)` in tests but not yet reachable from the CLI. Add a `--sources-dir`
   option in S07 CLI wiring.

## Scope discipline

- **No document parsing** — difficult-source handling reads declarative frontmatter only
  (`source_format`, `extraction_confidence`, `locator_ambiguity`, `human_checked`). Honors the
  operator instruction and the "no universal document parser" non-requirement. ✅
- No gate logic (S06), no `§3.2` locator parser, no Tier-2 routing (G-13's "not routable" half). ✅

## TDD integrity

Four genuine RED→GREEN pairs; each RED failed on the specific missing symbol/behavior. The one test
whose premise was wrong (a difficult excel source with a local passage but no hash legitimately
fails `excerpt_hash_required`) was corrected to supply a valid hash, isolating the warning — the
implementation behavior was right. ✅
