"""P5-S05 — external research rung containment (offline).

Eval E-P5-05.1 .. .6. The research rung is the one most able to launder a guess, so these tests
assert the containment: a researched claim is a DRAFT that cannot route until entailment is
independently verified, and a fabricated source is rejected by the excerpt floor. No network.

The runner lives in the protocol/demo layer (`demo/_protocol/research_runner.py`); it is imported
here only to exercise its offline materialize/escalate helpers against the real caramel gate.
"""
from __future__ import annotations

import importlib.util
import json
import socket
import sys
from pathlib import Path

import frontmatter

from caramel.gate import verify_eligibility
from caramel.graph import build_graph
from caramel.model import Finding
from caramel.validate import validate

_RUNNER_PATH = (
    Path(__file__).resolve().parents[1] / "demo" / "_protocol" / "research_runner.py"
)
_spec = importlib.util.spec_from_file_location("research_runner", _RUNNER_PATH)
research_runner = importlib.util.module_from_spec(_spec)
sys.modules["research_runner"] = research_runner  # dataclass introspection needs this
_spec.loader.exec_module(research_runner)  # type: ignore[union-attr]


_FOUND = {
    "source": {
        "citation": "Bosch M_CAN User Manual rev 3.3.0 (2021), §MCAN_FBTP.",
        "tier": "primary_vendor",
        "locator": "p1",
        "quote": "In the rev-A M_CAN the data-phase register FBTP places FTSEG1 at bits 12 through 8.",
        "proposed_claim": "The rev-A M_CAN FBTP register places FTSEG1 at bits 12 through 8.",
    },
    "rejected": [
        {"citation": "Anonymous forum thread 9931", "reason": "not authoritative; contradicts the manual"},
    ],
    "question": "what are the rev-A FBTP internal field positions?",
}


def _load(path: Path) -> Finding:
    return Finding(**dict(frontmatter.load(str(path)).metadata))


# --- E-P5-05.1 found → draft claim + source with rejected log -----------------


def test_found_result_materializes_draft_claim_and_source(tmp_path: Path) -> None:
    res = research_runner.materialize_found(
        "fbtp", _FOUND, findings_dir=tmp_path / "f", sources_dir=tmp_path / "s", at="2026-07-05"
    )
    assert res.source_path.exists() and res.claim_path.exists()
    finding = _load(res.claim_path)
    assert finding.status.value == "draft"
    assert finding.supported_by[0].id == res.source_id
    # rejected-source log recorded in the source body
    body = frontmatter.load(str(res.source_path)).content
    assert "Rejected sources" in body and "forum thread 9931" in body
    # researched source keeps its ladder tier visible
    src_meta = frontmatter.load(str(res.source_path)).metadata
    assert src_meta["reliability"]["tier"] == "primary_vendor"


# --- E-P5-05.2 draft is valid but not verified-eligible -----------------------


def test_researched_draft_is_not_verified_eligible(tmp_path: Path) -> None:
    res = research_runner.materialize_found(
        "fbtp", _FOUND, findings_dir=tmp_path / "f", sources_dir=tmp_path / "s", at="2026-07-05"
    )
    assert res.validate_ok is True  # well-formed Tier-1 finding
    assert res.gate_eligible is False  # but cannot route — no entailment verification yet
    assert "entailment_not_all_support" in res.gate_items


# --- E-P5-05.3 independent entailment verification promotes -------------------


def test_entailment_verification_promotes_to_routable(tmp_path: Path) -> None:
    res = research_runner.materialize_found(
        "fbtp", _FOUND, findings_dir=tmp_path / "f", sources_dir=tmp_path / "s", at="2026-07-05"
    )
    data = dict(frontmatter.load(str(res.claim_path)).metadata)
    # the independent gate step: entailment confirmed support + promoted to verified + basis
    data["status"] = "verified"
    data["confidence"] = "medium"
    data["supported_by"][0]["entailment"] = {"verdict": "support"}
    data["confidence_basis"] = {
        "aggregate_entailment": "support",
        "source_integrity": "green",
        "evidence_count": 1,
        "contradiction_scan": "none_found",
    }
    finding = Finding(**data)
    assert validate(build_graph(finding), res.source_path.parent).ok is True
    assert verify_eligibility(finding, res.source_path.parent).eligible is True


# --- E-P5-05.4 fabricated source rejected by the excerpt floor ----------------


def test_fabricated_source_rejected_by_excerpt_floor(tmp_path: Path) -> None:
    # A claim citing a source that was never written (no local S-*.md) with a claimed hash:
    # the excerpt floor recomputes from local material and finds nothing ⇒ rejected. No claim.
    fabricated = Finding(
        id="F-ghost",
        type="finding",
        kind="evidence",
        claim_role="generative",
        claim="A fact no serious source states.",
        verifiable=True,
        status="verified",
        namespace="build",
        created_at_graph="2026-07-05",
        confidence="medium",
        supported_by=[
            {"id": "S-research-ghost", "locator": "p1", "excerpt_sha256": "0" * 64,
             "entailment": {"verdict": "support"}}
        ],
        confidence_basis={
            "aggregate_entailment": "support", "source_integrity": "green",
            "evidence_count": 1, "contradiction_scan": "none_found",
        },
    )
    result = validate(build_graph(fabricated), tmp_path / "empty-sources")
    assert result.ok is False
    assert any(e.startswith("missing_local_evidence") for e in result.errors), result.errors


# --- E-P5-05.5 not_found escalates to ask_expert ------------------------------


def test_not_found_escalates_to_ask_expert(tmp_path: Path) -> None:
    result = {"result": "not_found", "escalate_question": "what is the rev-A FBTP field layout?"}
    path = research_runner.escalate_not_found(result, "fbtp", tmp_path / "out")
    entry = json.loads(path.read_text(encoding="utf-8"))
    assert entry["question"] == "what is the rev-A FBTP field layout?"
    assert entry["resolution_options"] == ["ask_expert"]
    assert entry["escalated_from"] == "external_research"
    # no claim file was written on the not_found path
    assert list((tmp_path / "out").glob("F-*.md")) == []


# --- E-P5-05.6 deterministic + offline ----------------------------------------


def test_materialize_deterministic_and_offline(tmp_path: Path, monkeypatch) -> None:
    def _no_socket(*a, **k):  # noqa: ANN002, ANN003
        raise AssertionError("network access attempted in the research materialize path")

    monkeypatch.setattr(socket, "socket", _no_socket)
    r1 = research_runner.materialize_found(
        "det", _FOUND, findings_dir=tmp_path / "f1", sources_dir=tmp_path / "s1", at="2026-07-05"
    )
    r2 = research_runner.materialize_found(
        "det", _FOUND, findings_dir=tmp_path / "f2", sources_dir=tmp_path / "s2", at="2026-07-05"
    )
    assert r1.claim_path.read_bytes() == r2.claim_path.read_bytes()
    assert r1.source_path.read_bytes() == r2.source_path.read_bytes()
    assert b"\r" not in r1.source_path.read_bytes()
