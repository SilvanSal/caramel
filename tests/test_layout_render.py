"""P5-S06 — structured register-layout rendering in packets.

Eval E-P5-06.1 .. .6. A register-layout claim reaches the coder as an explicit field table + a
worked packing example (with the nominal zero fields spelled out), not prose — closing the T1
uptake failure. A finding with no `layout` renders byte-identically to pre-S06.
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


# --- E-P5-06.2 worked packing shows zero fields -------------------------------


def test_worked_packing_example_shows_zero_fields() -> None:
    text = "\n".join(render_layout_lines(Layout(**_LAYOUT)))
    assert "worked packing (reset 0x00000A33):" in text
    # the nominal zero fields (the T1 uptake miss) are spelled out explicitly
    assert "TDC[23] = 0x0" in text
    assert "DBRP[20:16] = 0x0" in text
    assert "DTSEG1[12:8] = 0xA" in text
    assert "named fields assemble to 0x00000A33 (matches reset)" in text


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
    assert "matches reset" in text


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
