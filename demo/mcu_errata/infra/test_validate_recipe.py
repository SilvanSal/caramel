"""Tests for the CARAMEL-v6 recipe grounding gate (D6, V6-RUNBOOK §3).

Domain-semantic assertions: the gate must PASS a recipe whose every register/offset/value is
traceable to a cited T8 bound claim / evidence span / task / declared derivation / flagged
assumption, and must FAIL on an invented register, an unknown citation, a missing citation, a
bare assumption, a derivation resting on an ungrounded input, and stray prose in the final packet.
"""
from __future__ import annotations

import copy
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

import recipe_evidence as re_mod  # noqa: E402
import validate_recipe as vr  # noqa: E402

BUNDLE = re_mod.build_bundle("T8")


def _valid_recipe() -> dict:
    """A minimal, fully-grounded T8 recipe hand-built from the real bound claims/evidence."""
    return {
        "task_id": "T8",
        "summary": "XDMAC channel 0: byte memory-to-peripheral to a fixed address, erratum stride workaround.",
        "steps": [
            {
                "order": 1,
                "text": "Write XDMAC_CSA0 (offset 0x60) = 0x20400000 (SRAM source base).",
                "citations": ["p461-p462", "p51"],
            },
            {
                "order": 2,
                "text": "Write XDMAC_CDA0 (offset 0x64) = 0x40018034 (fixed peripheral destination).",
                "citations": ["p461-p462", "task"],
            },
            {
                "order": 3,
                "text": "Program XDMAC_CC0 (offset 0x78): DWIDTH=0 byte, DSYNC=1, TYPE=1, DAM=3.",
                "citations": ["p461-p462", "p518-p519"],
            },
            {
                "order": 4,
                "text": "Write XDMAC_CDS_MSP0 (offset 0x7C) = 0xFFFF0000: DDS_MSP bits 31:16 = 0xFFFF encode destination data stride -1.",
                "citations": ["p461-p462", "p520-p522", "p14"],
                "derivations": [
                    {"token": "0xFFFF0000", "from": ["-1"], "note": "two's-complement 16-bit -1 = 0xFFFF in DDS_MSP[31:16]"},
                    {"token": "0xFFFF", "from": ["-1"], "note": "two's-complement 16-bit -1"},
                ],
            },
            {
                "order": 5,
                "text": "Write XDMAC_CDUS0 (offset 0x84) = 0 (destination microblock stride 0).",
                "citations": ["p461-p462", "p14"],
            },
            {
                "order": 6,
                "text": "Base address XDMAC is 0x40078000.",
                "citations": ["p447"],
                "assumptions": [
                    {"token": "0x40078000", "reason": "XDMAC peripheral base is absent from every bound claim (coverage incomplete)."}
                ],
            },
        ],
    }


def test_grounded_recipe_passes() -> None:
    errors = vr.validate_recipe(_valid_recipe(), BUNDLE)
    assert errors == [], errors


def test_invented_register_is_ungrounded() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][0]["text"] = "Write XDMAC_FANTASY0 (offset 0x60) = 0x20400000."
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.UNGROUNDED_TOKEN) and "XDMAC_FANTASY0" in e for e in errors), errors


def test_invented_address_is_ungrounded() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][1]["text"] = "Write XDMAC_CDA0 (offset 0x64) = 0xDEADBEEF (destination)."
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(vr.UNGROUNDED_TOKEN in e and "0xDEADBEEF" in e for e in errors), errors


def test_unknown_citation_fails() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][0]["citations"] = ["p999"]
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.UNKNOWN_CITATION) for e in errors), errors


def test_missing_citation_fails() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][0]["citations"] = []
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.MISSING_CITATION) for e in errors), errors


def test_single_page_of_a_span_is_a_valid_citation() -> None:
    # The model routinely cites one page of a range span; p521 points into p520-p522 -> accepted.
    r = copy.deepcopy(_valid_recipe())
    r["steps"][3]["citations"] = ["p461-p462", "p521", "p14"]
    errors = vr.validate_recipe(r, BUNDLE)
    assert not any(e.startswith(vr.UNKNOWN_CITATION) for e in errors), errors


def test_channel0_instance_grounded_by_x_template() -> None:
    # EN0 is the channel-0 instance of the sourced enable bit ENx (F-024 / p451-p452) -> grounded.
    assert vr._grounded_token("EN0", BUNDLE.allowed_text())
    assert vr._grounded_token("XDMAC_CC0", BUNDLE.allowed_text())
    assert not vr._grounded_token("XDMAC_FANTASY0", BUNDLE.allowed_text())


def test_assumption_without_reason_fails() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][5]["assumptions"] = [{"token": "0x40078000", "reason": ""}]
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.BAD_ASSUMPTION) for e in errors), errors


def test_flagged_assumption_token_passes() -> None:
    # With the flag present the base address is allowed; remove the whole step and it stays clean too.
    errors = vr.validate_recipe(_valid_recipe(), BUNDLE)
    assert not any("0x40078000" in e for e in errors), errors


def test_derivation_with_ungrounded_input_fails() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][3]["derivations"] = [{"token": "0xFFFF0000", "from": ["0x1234"], "note": "bogus"}]
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.BAD_DERIVATION) for e in errors), errors


def test_scan_rendered_catches_stray_prose_token() -> None:
    r = _valid_recipe()
    good_md = "# CARAMEL Context\nWrite XDMAC_CSA0 offset 0x60 = 0x20400000.\n"
    assert vr.scan_rendered(good_md, BUNDLE, r) == []
    bad_md = good_md + "Also poke SECRET_REG at 0xCAFED00D.\n"
    errors = vr.scan_rendered(bad_md, BUNDLE, r)
    assert any("0xCAFED00D" in e for e in errors), errors
