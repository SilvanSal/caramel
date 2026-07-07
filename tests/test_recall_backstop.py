"""D7 recall backstop offline contract tests."""
from __future__ import annotations

import importlib.util
import sys
from pathlib import Path


_MODULE_PATH = (
    Path(__file__).resolve().parents[1] / "demo" / "mcu_errata" / "infra" / "recall_backstop.py"
)
_spec = importlib.util.spec_from_file_location("recall_backstop", _MODULE_PATH)
recall_backstop = importlib.util.module_from_spec(_spec)
sys.modules["recall_backstop"] = recall_backstop
_spec.loader.exec_module(recall_backstop)  # type: ignore[union-attr]


class FakeNavigator:
    def __init__(self, excerpts: list[object]) -> None:
        self.excerpts = excerpts

    def navigate(self, residual: str) -> object:
        return recall_backstop.NavigationResult(
            selections=[
                recall_backstop.Selection(
                    doc_id="same70-datasheet",
                    doc_name="SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt",
                    pages="51",
                    reason=f"memory map is relevant to {residual}",
                )
            ],
            excerpts=self.excerpts,
            usage=recall_backstop.Usage(),
        )


def test_found_candidate_keeps_verbatim_quote(monkeypatch) -> None:
    quote = "XDMAC 58 0x40078000"
    excerpt = recall_backstop.PageExcerpt(
        doc_id="same70-datasheet",
        doc_name="SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt",
        page=51,
        content=f"Product Mapping\n{quote}\nQSPI 43 0x4007C000",
    )

    def fake_synthesize(residual: str, navigation: object, *, model: str) -> tuple[dict[str, object], object]:
        return (
            {
                "outcome": "FOUND",
                "candidate_fact": "The XDMAC peripheral base address is 0x40078000.",
                "quote": quote,
                "locator": "datasheet p51",
                "notes": "",
            },
            recall_backstop.Usage(),
        )

    monkeypatch.setattr(recall_backstop, "synthesize_candidate", fake_synthesize)
    result = recall_backstop.run_backstop(
        "XDMAC peripheral base address",
        navigator=FakeNavigator([excerpt]),
    )

    assert result["outcome"] == "FOUND"
    assert result["candidate"]["locator"] == "datasheet p51"
    assert result["candidate"]["provenance"] == "in_corpus_backstop"
    assert result["candidate"]["status"] == "candidate_unverified"
    assert result["provenance"]["proposal_only"] is True
    assert result["navigation_trace"]["retrieved_pages"][0]["locator"] == "datasheet p51"


def test_not_found_control_writes_no_candidate(monkeypatch) -> None:
    excerpt = recall_backstop.PageExcerpt(
        doc_id="same70-errata",
        doc_name="SAM-E70-S70-V70-V71-Errata-DS80000767J.txt",
        page=16,
        content="The register was renamed from MCAN_FBTP to MCAN_DBTP.",
    )

    def fake_synthesize(residual: str, navigation: object, *, model: str) -> tuple[dict[str, object], object]:
        return (
            {
                "outcome": "NOT_FOUND_IN_CORPUS",
                "notes": "The excerpts do not enumerate rev-A MCAN_FBTP internal bit positions.",
            },
            recall_backstop.Usage(),
        )

    monkeypatch.setattr(recall_backstop, "synthesize_candidate", fake_synthesize)
    result = recall_backstop.run_backstop(
        "rev-A MCAN_FBTP internal register layout",
        navigator=FakeNavigator([excerpt]),
    )

    assert result["outcome"] == "NOT_FOUND_IN_CORPUS"
    assert result["candidate"] is None


def test_found_with_nonverbatim_quote_is_rejected(monkeypatch) -> None:
    excerpt = recall_backstop.PageExcerpt(
        doc_id="same70-datasheet",
        doc_name="SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt",
        page=51,
        content="XDMAC\n58\n0x40078000",
    )

    def fake_synthesize(residual: str, navigation: object, *, model: str) -> tuple[dict[str, object], object]:
        return (
            {
                "outcome": "FOUND",
                "candidate_fact": "The XDMAC peripheral base address is 0x40078000.",
                "quote": "XDMAC is at base address 0x40078000",
                "locator": "datasheet p51",
                "notes": "",
            },
            recall_backstop.Usage(),
        )

    monkeypatch.setattr(recall_backstop, "synthesize_candidate", fake_synthesize)
    result = recall_backstop.run_backstop(
        "XDMAC peripheral base address",
        navigator=FakeNavigator([excerpt]),
    )

    assert result["outcome"] == "NOT_FOUND_IN_CORPUS"
    assert result["candidate"] is None
    assert result["raw_candidate_json"]["rejected_candidate_reason"] == (
        "candidate quote was not verbatim in retrieved pages"
    )
