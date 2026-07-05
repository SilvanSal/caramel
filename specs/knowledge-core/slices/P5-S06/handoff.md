# Handoff — P5-S06 → P5-S07

_Phase P5 · 2026-07-05 · Rigor: standard_

## Delivered
Structured register-layout rendering. `model.py` gains optional `LayoutField`/`Layout` +
`Finding.layout`. New `src/caramel/layout.py`: `parse_bits`/`field_width`/`render_layout_lines`.
`packet.py` renders a field table (field, bits, derived width, reset) + a worked packing example
(field values extracted from the register reset, nominal zero fields spelled out, assembled value
checked against reset) under a layout-bearing claim in both flat and bound formats. Gated on
`finding.layout is not None` ⇒ non-layout packets **byte-identical** to pre-S06.

**181/181 green** (174 + 7). Deterministic, offline. Reviews PASS.

## Deferred (do NOT write demo/mcu_errata/)
- **Live T1 CARAMEL-v2 packet re-render** under the new renderer — demo-corpus work blocked by the
  concurrent GRAG-v2 agent. Renderer + fixture (`F-mcan-dbtp-layout.md`) delivered; the live
  re-render rides with D2. The T1 findings F-same70-029..034 already carry the register/field data
  in their claim prose; populating their `layout:` blocks is the mechanical retrofit that pairs
  with the D1/D2 demo work.

## For P5-S07 (independent verification pass — standard, core)
- Add `verification: {checked_by, independent}` to the finding schema (optional, like `scope`).
- A documented second-agent review protocol (fresh context, sees finding + source excerpt only) —
  a prompt doc in `demo/_protocol/` (like GAPFILL/RESEARCH prompts).
- `gate verify` surfaces **self-checked-only** (`verification.independent == false`, or absent) as a
  **review note** — never blocks (constitution #3: gates stay mechanical). This closes the "the
  verification passes were self-checks" honesty bullet from the errata report.
- **Eval:** a fixture finding flips the note on `independent=false`; protocol smoke-tested on 2–3 of
  F-same70-029..034 (read-only; the live annotation write is deferred with D1/D2).
- Note: `gate verify` currently returns `GateResult(eligible, failing_items)` — add the review note
  as a separate, non-blocking channel (do not fold into `failing_items`, which gates eligibility).

## Carried advisories
- (S03) stalemate labels `budget_exhausted`. (S01) reliability cap scoped to direct sources.

## Next: P5-S07 — independent verification pass (standard, core).
