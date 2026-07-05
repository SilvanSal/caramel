# Step Spec: P5-S06 — packet rendering: structured layout facts

_Phase P5 · Rigor: standard · 2026-07-05_

## Outcome
A register-layout / structured-table finding renders in the packet as an explicit **field table**
(field, bits, width, reset) plus a **worked packing example** when the claim set supports one —
not prose. Evidence: T1's two inspected failures missed nominal `NSJW==0` packing that *was* in
the packet, as prose (an uptake failure, not a routing failure). A structured table with the zero
fields spelled out closes that uptake gap.

The layout data comes from an optional `layout:` block on the finding (same optional-schema
discipline as S01's `scope`): register + a list of `{name, bits, reset?}` field rows. A finding
**without** `layout` renders exactly as pre-S06, so non-layout packets are **byte-identical**
(regression lock).

## Schema delta
- **`LayoutField`**: `name: str`, `bits: str` (`"hi:lo"` or `"n"`), `reset: str | None`.
- **`Layout`**: `register: str`, `offset: str | None`, `width: int = 32`, `reset: str | None`,
  `fields: list[LayoutField]`.
- **`Finding.layout: Layout | None = None`** (optional).

## Rendering (`packet.py`)
- Field table: one row per field; `width` is derived from `bits` (`"20:16"` → 5, `"23"` → 1).
- Worked packing example (only when `layout.reset` parses): extract each named field's value from
  the reset word and show it (`DTSEG1[12:8] = 0x0A`, `NSJW[31:25] = 0x00`, …), then show the value
  the named fields assemble to and whether it matches the register reset (honest: reserved bits may
  differ). This is exactly the nominal-zero packing T1 missed, made explicit.
- Rendered indented under the claim line, in both flat and bound packet formats.

## Eval
- E-P5-06.1 `test_layout_finding_renders_field_table` — field/bits/width/reset columns present;
  derived widths correct.
- E-P5-06.2 `test_worked_packing_example_shows_zero_fields` — a zero-valued field (the `NSJW==0`
  case) is rendered explicitly, and the assembled value is shown against the reset.
- E-P5-06.3 `test_non_layout_packet_byte_identical_to_pre_s06` — a corpus with no `layout` renders
  identically (regression lock).
- E-P5-06.4 `test_layout_renders_in_flat_and_bound_formats`.
- E-P5-06.5 `test_layout_render_deterministic`.
- E-P5-06.6 `test_bits_parse_edge_cases` — single-bit, full-word, malformed bits handled.
- R-01: full existing suite green.

## Design — files
- `src/caramel/model.py`: `LayoutField`, `Layout`, `Finding.layout`.
- `src/caramel/layout.py` (new): `parse_bits(bits) -> (hi, lo)`, `field_width`, `render_layout_lines`
  (pure, deterministic).
- `src/caramel/packet.py`: append `render_layout_lines(finding.layout)` under the claim (both formats),
  gated on `finding.layout is not None`.
- `tests/test_layout_render.py`, `tests/fixtures/F-mcan-dbtp-layout.md`.

## Scope guards / deferrals
No routing/gate change — pure rendering over an optional field. **Deferred (do NOT write
demo/mcu_errata/):** the live T1 CARAMEL-v2 packet re-render is a demo-corpus write blocked by the
concurrent agent; implement the renderer with fixtures here, defer the live re-render to D2.
