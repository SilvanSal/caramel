# Slice Plan: knowledge-core P3 — Cite-or-Flag Gate

_Phase P3 · US-06 · Created: 2026-06-14 · 2 slices (M)_

> Mechanical cite-or-flag over declared domain-critical symbols. Deterministic, offline. Reuses
> P2's `compute_dirty` for the verified-and-not-dirty check. No hidden semantic scanner (E-06.5).

## P3-S01: cite-or-flag gate + verdict file + CLI
- **Outcome:** `caramel gate cite-or-flag --manifest <m>` blocks when a declared domain-critical
  symbol has neither an `implemented_by` link to a `verified` (non-dirty) finding nor a flagged
  `assumption`; an `implements` edge to a dirty/disputed finding is gate-blocking; `honor_verdict`
  is surfaced as a review note (never blocks); a deterministic machine-readable verdict file is
  emitted.
- **Eval:** E-06.1, E-06.2, E-06.3, E-06.4, E-06.5
- **Rigor:** max — enforcement gate (non-negotiable #2); a bypass ships uncited domain logic.

## P3-S02: golden cases + R-01
- **Outcome:** G-10 (uncited symbol → fail, symbol named), G-11 (implemented_by→verified +
  honor_verdict neutral → pass + note, no block) pass; all prior goldens (G-01..G-13) deterministic
  (R-01).
- **Eval:** G-10, G-11, R-01
- **Rigor:** standard.

## Coverage
E-06.1–.5 → P3-S01; G-10/11 + R-01 → P3-S02. (G-12/13 are P2; P4 judges out.)

## Design notes
- `citegate.py`: `load_symbol_manifest`, `check_cite_or_flag(symbols, findings, dirty) ->
  CiteFlagResult(passed, cited, uncited, blocked, review_notes)`, `write_verdict_file` (sorted JSON).
- Symbol = (path, symbol). Cited = a verified non-dirty finding's `implemented_by` matches with
  relation in {implements, constrains, tests}. Flagged = a finding (type assumption / relation
  assumes) matches. Blocked = only dirty/non-verified implementers. honor_verdict → review note.
- Symbols come only from the manifest (E-06.5); no code scanning.
