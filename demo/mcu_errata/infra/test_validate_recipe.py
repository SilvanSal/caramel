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
                "register": "XDMAC_CC0",
                "offset": "0x78",
                "value": "0x000D0051",
                "text": "Write XDMAC_CC0 (offset 0x78) = 0x000D0051: TYPE bit 0 = 1, DSYNC bit 4 = 1, SWREQ bit 6 = 1, SAM bits 17:16 = 1, DAM bits 19:18 = 3.",
                "citations": ["p461-p462", "p518-p519"],
                "field_breakdown": [
                    {"field": "TYPE", "bits": "0", "value": "1", "contribution": "0x00000001", "citation": "p518-p519"},
                    {"field": "MBSIZE", "bits": "2:1", "value": "0", "contribution": "0x00000000", "citation": "p518-p519"},
                    {"field": "DSYNC", "bits": "4", "value": "1", "contribution": "0x00000010", "citation": "p518-p519"},
                    {"field": "SWREQ", "bits": "6", "value": "1", "contribution": "0x00000040", "citation": "p518-p519"},
                    {"field": "CSIZE", "bits": "10:8", "value": "0", "contribution": "0x00000000", "citation": "p518-p519"},
                    {"field": "DWIDTH", "bits": "12:11", "value": "0", "contribution": "0x00000000", "citation": "p518-p519"},
                    {"field": "SIF", "bits": "13", "value": "0", "contribution": "0x00000000", "citation": "p518-p519"},
                    {"field": "DIF", "bits": "14", "value": "0", "contribution": "0x00000000", "citation": "p518-p519"},
                    {"field": "SAM", "bits": "17:16", "value": "1", "contribution": "0x00010000", "citation": "p518-p519"},
                    {"field": "DAM", "bits": "19:18", "value": "3", "contribution": "0x000C0000", "citation": "p518-p519"},
                    {"field": "PERID", "bits": "30:24", "value": "0", "contribution": "0x00000000", "citation": "p518-p519"},
                ],
                "derivations": [
                    {"token": "0x000D0051", "from": ["TYPE", "1", "DSYNC", "SWREQ", "SAM", "DAM", "3"], "note": "packed XDMAC_CC0 field word"}
                ],
            },
            {
                "order": 4,
                "register": "XDMAC_CDS_MSP0",
                "offset": "0x7C",
                "value": "0xFFFF0000",
                "text": "Write XDMAC_CDS_MSP0 (offset 0x7C) = 0xFFFF0000: DDS_MSP bits 31:16 = 0xFFFF encode destination data stride -1.",
                "citations": ["p461-p462", "p520-p522", "p14"],
                "field_breakdown": [
                    {"field": "DDS_MSP", "bits": "31:16", "value": "-1", "contribution": "0xFFFF0000", "citation": "p520-p522"},
                    {"field": "SDS_MSP", "bits": "15:0", "value": "0", "contribution": "0x00000000", "citation": "p520-p522"},
                ],
                "derivations": [
                    {"token": "0xFFFF0000", "from": ["-1"], "note": "two's-complement 16-bit -1 = 0xFFFF in DDS_MSP[31:16]"},
                    {"token": "0xFFFF", "from": ["-1"], "note": "two's-complement 16-bit -1"},
                ],
            },
            {
                "order": 5,
                "register": "XDMAC_CDUS0",
                "offset": "0x84",
                "value": "0x00000000",
                "text": "Write XDMAC_CDUS0 (offset 0x84) = 0 (destination microblock stride 0).",
                "citations": ["p461-p462", "p14"],
            },
            {
                "order": 6,
                "text": "Base address XDMAC is 0x40078000.",
                "citations": ["p51"],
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
    r["steps"][5]["text"] = "Use helper register XDMAC_HELPER0."
    r["steps"][5]["assumptions"] = [{"token": "XDMAC_HELPER0", "reason": ""}]
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.BAD_ASSUMPTION) for e in errors), errors


def test_flagged_assumption_token_passes() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][5]["text"] = "Use helper register XDMAC_HELPER0."
    r["steps"][5]["assumptions"] = [{"token": "XDMAC_HELPER0", "reason": "Hypothetical helper used only in this test."}]
    errors = vr.validate_recipe(r, BUNDLE)
    assert not any("XDMAC_HELPER0" in e for e in errors), errors


def test_derivation_with_ungrounded_input_fails() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][3]["derivations"] = [{"token": "0xFFFF0000", "from": ["0x1234"], "note": "bogus"}]
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.BAD_DERIVATION) for e in errors), errors


def test_bit_position_absent_from_delivered_span_fails() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][2]["text"] = "Write XDMAC_CC0 (offset 0x78) = 0x000D0051: DAM bits 7:5 = 3."
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.BIT_POSITION_NOT_DELIVERED) and "7:5" in e for e in errors), errors


def test_t8_rejects_wrong_source_addressing_mode() -> None:
    r = copy.deepcopy(_valid_recipe())
    for field in r["steps"][2]["field_breakdown"]:
        if field["field"] == "SAM":
            field["value"] = "3"
            field["contribution"] = "0x00030000"
    r["steps"][2]["value"] = "0x000F0051"
    errors = vr.validate_recipe(r, BUNDLE)
    assert any(e.startswith(vr.BAD_T8_SEMANTICS) and "SAM" in e for e in errors), errors


def test_normalize_packed_values_recomputes_from_field_breakdown() -> None:
    r = copy.deepcopy(_valid_recipe())
    r["steps"][2]["value"] = "0x000C0C01"
    r["steps"][2]["text"] = "Write XDMAC_CC0 with value 0x000C0C01."
    normalized = vr.normalize_packed_values(r)
    assert normalized["steps"][2]["value"] == "0x000D0051"
    assert "0x000D0051" in normalized["steps"][2]["text"]


def test_scan_rendered_catches_stray_prose_token() -> None:
    r = _valid_recipe()
    good_md = "# CARAMEL Context\nWrite XDMAC_CSA0 offset 0x60 = 0x20400000.\n"
    assert vr.scan_rendered(good_md, BUNDLE, r) == []
    bad_md = good_md + "Also poke SECRET_REG at 0xCAFED00D.\n"
    errors = vr.scan_rendered(bad_md, BUNDLE, r)
    assert any("0xCAFED00D" in e for e in errors), errors
