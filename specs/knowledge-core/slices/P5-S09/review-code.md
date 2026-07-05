# Code Review — P5-S09 (B-post B1)

_Code-Reviewer · 2026-07-05 · standard_

**PASS.** Behavioural fix to a rendering-only function; additive schema field. The change moves the
worked-packing example's value source from the register **reset** word to per-field
`LayoutField.target` values, which is exactly the defect root-caused by the W4 counted run
(reset decomposition displayed `NSJW=3`, anchoring the subject where the 40 MHz gold needs `NSJW=0`,
T1 2/5 → 0/5).

Correctness checks:
- The comprehension binds `parsed`/`value` via walrus with short-circuit; the result tuple
  `(f, parsed, value)` is only built when both walruses evaluated non-`None`, so neither name is
  ever read unbound (mypy clean).
- `parse_bits` guarantees `hi >= lo`, so the field mask `(1 << (hi - lo + 1)) - 1` is always valid;
  a target wider than its field is masked to width (display-only degradation, never a crash) — same
  fail-soft posture as the pre-existing malformed-`bits` → `?` handling.
- No-target findings (the entire current mcu_errata corpus) now render the field table alone; the
  reset column is the only place reset values appear, satisfying B1's "reset never composed into a
  packed value". Frozen rendered packets (`arm-contexts/*/CARAMEL-v3.md`, `freeze-dphase.lock`) are
  not re-rendered.
- Callers (`packet.py._scoped_claim_lines`, demo `render_packet.py`) only append the returned lines;
  both flat and bound packet formats covered. Full suite 195 → 198 green; no golden broke.
- No dead code: `_parse_int`/`parse_bits` still used; the removed "matches reset / reserved bits
  differ" honesty line was specific to the reset decomposition and is intentionally gone.

Regression coverage is the point of the slice: `test_worked_packing_omitted_when_no_target` (the T1
lock), `test_worked_packing_never_packs_reset_when_reset_differs` (reset ≠ target: shows `0x0`, never
`0x3`), plus target-render and determinism tests.

Non-blocking note: a few docstring lines run ~100–104 cols, consistent with the file's existing
~100-col lines; there is no configured line-length gate yet (C1's ruff pass, tracker §C, will
reflow src+tests). No advisory that blocks this slice.
