"""P5-S06 — structured register-layout rendering in packets.

Eval E-P5-06.1 .. .6. A register-layout claim reaches the coder as an explicit field table, not
prose. A finding with no `layout` renders byte-identically to pre-S06.

P5-S09 (B-post B1) fixes the worked packing example: it is composed only from task-target field
values (`LayoutField.target`), never from reset — a reset decomposition regressed T1 to 0/5. When no
field carries a target the example is omitted and the field table stands alone. Eval E-P5-09.1..4.
"""
from __future__ import annotations

from pathlib import Path

import frontmatter

from caramel.layout import field_width, parse_bits, render_layout_lines
from caramel.model import Finding, Layout, SliceManifest
from caramel.packet import render_packet
from caramel.route import build_corpus_graph, route

FIXTURES = Path(__file__).parent / "fixtures"

_LAYOUT = {
    "register": "MCAN_DBTP",
    "offset": "0x0C",
    "width": 32,
    "reset": "0x00000A33",
    "fields": [
        {"name": "TDC", "bits": "23"},
        {"name": "DBRP", "bits": "20:16"},
        {"name": "DTSEG1", "bits": "12:8"},
        {"name": "DTSEG2", "bits": "7:4"},
        {"name": "DSJW", "bits": "2:0"},
    ],
}

# The T1 case: a task whose target values differ from reset. NSJW resets to 3 but the 40 MHz task
# needs NSJW = 0 (results-followup.md §D-phase). The worked example must show the target, never
# the reset word (0x06000A03 decomposes to NSJW = 3, the exact value the S06 renderer wrongly showed).
_LAYOUT_TARGET = {
    "register": "MCAN_BTP",
    "offset": "0x1C",
    "width": 32,
    "reset": "0x06000A03",
    "fields": [
        {"name": "NSJW", "bits": "31:25", "reset": "0x3", "target": "0x0"},
        {"name": "BRP", "bits": "24:16", "target": "0x9"},
        {"name": "TSEG1", "bits": "12:8", "target": "0xD"},
        {"name": "TSEG2", "bits": "6:4", "target": "0x2"},
    ],
}


def _f(fid: str, *, layout: dict | None = None) -> Finding:
    return Finding(
        id=fid,
        type="finding",
        kind="convention",
        claim_role="generative",
        claim=f"claim for {fid}",
        verifiable=True,
        status="verified",
        namespace="build",
        created_at_graph="2026-07-05",
        layout=layout,
    )


def _routed(corpus, manifest):
    return route(build_corpus_graph(corpus), manifest)


# --- E-P5-06.1 field table ----------------------------------------------------


def test_layout_finding_renders_field_table() -> None:
    lines = render_layout_lines(Layout(**_LAYOUT))
    text = "\n".join(lines)
    assert "| field | bits | width | reset |" in text
    assert "| DBRP | 20:16 | 5 |" in text  # derived width
    assert "| TDC | 23 | 1 |" in text
    assert "| DSJW | 2:0 | 3 |" in text


# --- E-P5-09.1 worked packing omitted when no target (T1 regression lock) ------


def test_worked_packing_omitted_when_no_target() -> None:
    text = "\n".join(render_layout_lines(Layout(**_LAYOUT)))
    # The field table (with its reset column) stands alone; no worked example at all.
    assert "| field | bits | width | reset |" in text
    assert "| DTSEG1 | 12:8 | 5 | - |" in text
    assert "worked packing" not in text
    # the reset word must never be decomposed into a packed example value (the S06 anchor bug)
    assert "DTSEG1[12:8] = 0xA" not in text
    assert "0x00000A33 (matches reset)" not in text


# --- E-P5-09.2 worked packing uses task-target values -------------------------


def test_worked_packing_uses_task_target_values() -> None:
    text = "\n".join(render_layout_lines(Layout(**_LAYOUT_TARGET)))
    assert "worked packing (task target):" in text
    assert "NSJW[31:25] = 0x0" in text
    assert "BRP[24:16] = 0x9" in text
    assert "TSEG1[12:8] = 0xD" in text
    # assembled from targets only: BRP 0x9<<16 | TSEG1 0xD<<8 | TSEG2 0x2<<4 = 0x00090D20
    assert "named target fields assemble to 0x00090D20" in text


# --- E-P5-09.3 reset is never packed when reset != target (B1-mandated T1 case) -


def test_worked_packing_never_packs_reset_when_reset_differs() -> None:
    text = "\n".join(render_layout_lines(Layout(**_LAYOUT_TARGET)))
    # NSJW resets to 3 but the task target is 0: the example shows 0, never 3.
    assert "NSJW[31:25] = 0x0" in text
    assert "NSJW[31:25] = 0x3" not in text
    # reset may appear only in the table (header + reset column), never as a packed/assembled value
    assert "reset 0x06000A03)" in text  # header, allowed
    assert "| NSJW | 31:25 | 7 | 0x3 |" in text  # reset column, allowed
    assert "= 0x06000A03" not in text
    assert "assemble to 0x06000A03" not in text
    assert "matches reset" not in text


# --- E-P5-09.4 target worked packing is deterministic -------------------------


def test_target_worked_packing_deterministic() -> None:
    a = render_layout_lines(Layout(**_LAYOUT_TARGET))
    b = render_layout_lines(Layout(**_LAYOUT_TARGET))
    assert a == b


# --- E-P5-06.3 byte-identity regression lock ----------------------------------


def test_non_layout_packet_byte_identical_to_pre_s06() -> None:
    corpus = {f.id: f for f in (_f("F-a"), _f("F-b"))}
    manifest = SliceManifest(slice="t", seeds=["F-a", "F-b"])
    text = render_packet(corpus, manifest, _routed(corpus, manifest))
    assert "layout:" not in text
    assert "| field | bits |" not in text
    # exact pre-S06 shape: claim lines only
    assert text.count("claim for F-") == 2


# --- E-P5-06.4 flat + bound formats -------------------------------------------


def test_layout_renders_in_flat_and_bound_formats() -> None:
    corpus = {"F-reg": _f("F-reg", layout=_LAYOUT)}
    flat = SliceManifest(slice="t", seeds=["F-reg"])
    flat_text = render_packet(corpus, flat, _routed(corpus, flat))
    assert "| field | bits | width | reset |" in flat_text

    from caramel.model import BindingKind, SliceBinding

    bound = SliceManifest(
        slice="t", seeds=["F-reg"],
        bindings=[SliceBinding(id="F-reg", binding=BindingKind.applies, reason="in scope")],
    )
    bound_text = render_packet(corpus, bound, _routed(corpus, bound))
    assert "| field | bits | width | reset |" in bound_text


# --- E-P5-06.5 determinism ----------------------------------------------------


def test_layout_render_deterministic() -> None:
    a = render_layout_lines(Layout(**_LAYOUT))
    b = render_layout_lines(Layout(**_LAYOUT))
    assert a == b


def test_layout_fixture_loads_and_renders() -> None:
    finding = Finding(**dict(frontmatter.load(str(FIXTURES / "F-mcan-dbtp-layout.md")).metadata))
    assert finding.layout is not None
    assert finding.layout.register_name == "MCAN_DBTP"
    text = "\n".join(render_layout_lines(finding.layout))
    # fixture states no task targets ⇒ field table only, no reset-decomposed worked example
    assert "| field | bits | width | reset |" in text
    assert "worked packing" not in text


# --- E-P5-06.6 bits parsing edge cases ----------------------------------------


def test_bits_parse_edge_cases() -> None:
    assert parse_bits("31:25") == (31, 25)
    assert parse_bits("7") == (7, 7)
    assert field_width("31:0") == 32
    assert field_width("0") == 1
    # malformed → None (rendered as "?"), never a crash
    assert parse_bits("hi:lo") is None
    assert parse_bits("3:7") is None  # lo > hi
    assert field_width("garbage") is None
    lines = render_layout_lines(
        Layout(register="R", fields=[{"name": "BAD", "bits": "x:y"}])
    )
    assert "| BAD | x:y | ? |" in "\n".join(lines)
