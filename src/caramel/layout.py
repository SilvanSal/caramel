"""Structured register-layout rendering (P5-S06).

Turns a finding's optional `layout:` block into an explicit field table + a worked packing example,
so a register-layout claim reaches the coder as structured fields (with the nominal zero fields
spelled out) instead of prose. Evidence: T1's inspected failures missed a nominal `NSJW==0` packing
that was present in the packet only as prose. Pure and deterministic — identical inputs give
byte-identical lines.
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

    reg_reset = _parse_int(layout.reset)
    if reg_reset is not None:
        lines.append(f"{indent}worked packing (reset {layout.reset}):")
        assembled = 0
        for f in layout.fields:
            parsed = parse_bits(f.bits)
            if parsed is None:
                continue
            hi, lo = parsed
            mask = (1 << (hi - lo + 1)) - 1
            value = (reg_reset >> lo) & mask
            assembled |= value << lo
            lines.append(f"{indent}  {f.name}[{f.bits}] = 0x{value:X}")
        digits = max(1, (layout.width + 3) // 4)
        match = "matches reset" if assembled == reg_reset else "named fields only; reserved bits differ"
        lines.append(f"{indent}  named fields assemble to 0x{assembled:0{digits}X} ({match})")
    return lines
