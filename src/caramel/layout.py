"""Structured register-layout rendering (P5-S06; worked-packing fixed in P5-S09/B-post B1).

Turns a finding's optional `layout:` block into an explicit field table and, when the claim states
task-target field values, a worked packing example — so a register-layout claim reaches the coder as
structured fields instead of prose. Pure and deterministic: identical inputs give byte-identical
lines.

Worked-packing invariant (P5-S09): the example is composed ONLY from `LayoutField.target` values
(what the bound claim states for the task at hand), never from reset. The original S06 renderer
decomposed the register reset word into the example; on a task whose correct field values differ
from reset that anchored the subject on reset values and regressed T1 to 0/5 (results-followup.md
§D-phase). If no field carries a target the worked example is omitted and the field table — whose
`reset` column is the only place reset values appear — stands alone.
"""
from __future__ import annotations

from caramel.model import Layout


def parse_bits(bits: str) -> tuple[int, int] | None:
    """Parse a `"hi:lo"` or single `"n"` bit spec into ``(hi, lo)``; ``None`` if malformed."""
    text = bits.strip()
    if ":" in text:
        parts = text.split(":")
        if len(parts) != 2:
            return None
        try:
            hi, lo = int(parts[0]), int(parts[1])
        except ValueError:
            return None
        if hi < lo:
            return None
        return hi, lo
    try:
        n = int(text)
    except ValueError:
        return None
    return n, n


def field_width(bits: str) -> int | None:
    """Bit width implied by *bits* (`"20:16"` → 5, `"23"` → 1); ``None`` if malformed."""
    parsed = parse_bits(bits)
    return None if parsed is None else parsed[0] - parsed[1] + 1


def _parse_int(value: str | None) -> int | None:
    """Parse a hex (`0x…`) or decimal integer literal; ``None`` if absent/unparseable."""
    if value is None:
        return None
    text = value.strip()
    try:
        return int(text, 16) if text.lower().startswith("0x") else int(text)
    except ValueError:
        return None


def render_layout_lines(layout: Layout, indent: str = "  ") -> list[str]:
    """Render *layout* as indented field-table + worked-packing lines. Deterministic."""
    detail = []
    if layout.offset:
        detail.append(f"offset {layout.offset}")
    detail.append(f"width {layout.width}")
    if layout.reset:
        detail.append(f"reset {layout.reset}")
    lines = [f"{indent}layout: {layout.register_name} ({', '.join(detail)})"]
    lines.append(f"{indent}| field | bits | width | reset |")
    lines.append(f"{indent}| --- | --- | --- | --- |")
    for f in layout.fields:
        width = field_width(f.bits)
        width_cell = str(width) if width is not None else "?"
        reset_cell = f.reset if f.reset is not None else "-"
        lines.append(f"{indent}| {f.name} | {f.bits} | {width_cell} | {reset_cell} |")

    lines += _worked_packing_lines(layout, indent)
    return lines


def _worked_packing_lines(layout: Layout, indent: str) -> list[str]:
    """Worked packing example composed ONLY from task-target field values.

    Never reads reset: a reset decomposition anchors the subject on reset values on any task whose
    correct values differ from reset (the S06→T1 0/5 regression, P5-S09/B-post B1). Fields with no
    parseable `target`/`bits` are skipped; if none survive, the example is omitted entirely.
    """
    targets = [
        (f, parsed, value)
        for f in layout.fields
        if (parsed := parse_bits(f.bits)) is not None
        and (value := _parse_int(f.target)) is not None
    ]
    if not targets:
        return []
    lines = [f"{indent}worked packing (task target):"]
    assembled = 0
    for f, (hi, lo), value in targets:
        masked = value & ((1 << (hi - lo + 1)) - 1)
        assembled |= masked << lo
        lines.append(f"{indent}  {f.name}[{f.bits}] = 0x{masked:X}")
    digits = max(1, (layout.width + 3) // 4)
    lines.append(f"{indent}  named target fields assemble to 0x{assembled:0{digits}X}")
    return lines
