# Step Spec: P3-S01 — cite-or-flag gate + verdict file + CLI

_Phase P3 · Rigor: max · 2026-06-14_

## Outcome
`caramel gate cite-or-flag --manifest <m> --findings-dir <dir>` blocks when a declared
domain-critical symbol has neither an `implemented_by` link to a `verified` (non-dirty) finding nor
a flagged `assumption`; an `implements` edge to a dirty/disputed finding is gate-blocking;
`honor_verdict` is surfaced as a review note (never blocks); a deterministic verdict file is emitted.

## Eval
- E-06.1 `test_cite_or_flag_blocks_uncited_domain_symbol` — neither cite nor flag -> fail.
- E-06.2 `test_implements_dirty_finding_blocks_gate` — implements -> dirty/disputed -> block.
- E-06.3 `test_honor_verdict_is_review_assist_not_gate` — honor_verdict surfaced, never blocks.
- E-06.4 `test_gate_emits_deterministic_verdict_file` — sorted machine-readable JSON.
- E-06.5 `test_gate_uses_declared_domain_critical_symbols` — symbols only from manifest; no scanner.

## Design — src/caramel/citegate.py
- `load_symbol_manifest(path) -> list[tuple[path, symbol]]` (frontmatter `symbols: [{path, symbol}]`).
- `check_cite_or_flag(symbols, findings, dirty) -> CiteFlagResult(passed, cited, flagged, uncited,
  blocked, review_notes)`:
  - implementers = findings with an `implemented_by` entry matching (path, symbol).
  - cited if a verified non-dirty implementer with relation in {implements, constrains, tests};
    its honor_verdict (if any) -> review_notes (E-06.3).
  - elif implementers exist but all dirty/non-verified -> blocked (E-06.2).
  - elif an assumption finding (type assumption OR relation assumes) matches -> flagged (cite-OR-flag pass).
  - else -> uncited (E-06.1).
  - passed = not uncited and not blocked.
- `write_verdict_file(result, path)` -> deterministic sorted JSON (E-06.4).
- CLI `caramel gate cite-or-flag --manifest M --findings-dir D [--sources-dir S] [--out F]`:
  load symbols + corpus + compute_dirty; print; write verdict; exit 1 if not passed.

## Scope guards
No code/semantic scanning (E-06.5 — declared symbols only). honor_verdict never hard-gates. Offline,
deterministic. Golden G-10/11 + R-01 -> P3-S02.
