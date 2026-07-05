"""P5-S07 — independent verification pass.

Eval E-P5-07.1 .. .5. A finding records whether its entailment check was independent of the
author; `gate verify` surfaces a self-check as a non-blocking review note — the honesty signal the
errata report's "verification passes were self-checks" bullet asked for.
"""
from __future__ import annotations

from pathlib import Path

from caramel.gate import SELF_CHECKED_ONLY, verify_eligibility
from caramel.model import Finding

FIXTURES = Path(__file__).parent / "fixtures"
SOURCES = FIXTURES / "sources"


def _eligible_finding(*, verification: dict | None) -> Finding:
    """A verified evidence finding citing S-vendor (gate-eligible), with a verification block."""
    return Finding(
        id="F-verif",
        type="finding",
        kind="evidence",
        claim_role="generative",
        claim="Register FOO is at offset 0x0C.",
        verifiable=True,
        status="verified",
        namespace="build",
        created_at_graph="2026-07-05",
        confidence="medium",
        supported_by=[
            {"id": "S-vendor", "locator": "p1",
             "excerpt_sha256": "602dcf30a473e3c428b34cb8eb08792f84cff5e2e9d1902b54eaab1d2e8b8c96",
             "entailment": {"verdict": "support"}}
        ],
        confidence_basis={
            "aggregate_entailment": "support", "source_integrity": "green",
            "evidence_count": 1, "contradiction_scan": "none_found",
        },
        verification=verification,
    )


# --- E-P5-07.1 self-checked → note --------------------------------------------


def test_self_checked_only_surfaces_review_note() -> None:
    result = verify_eligibility(
        _eligible_finding(verification={"checked_by": "author-agent", "independent": False}), SOURCES
    )
    assert any(n.startswith(SELF_CHECKED_ONLY) for n in result.review_notes)
    assert "author-agent" in result.review_notes[0]
    assert result.eligible is True  # note does not block


# --- E-P5-07.2 independent → no note ------------------------------------------


def test_independent_verification_no_note() -> None:
    result = verify_eligibility(
        _eligible_finding(verification={"checked_by": "second-agent", "independent": True}), SOURCES
    )
    assert result.review_notes == []
    assert result.eligible is True


# --- E-P5-07.3 absent → no note (existing corpus quiet) -----------------------


def test_absent_verification_no_note() -> None:
    result = verify_eligibility(_eligible_finding(verification=None), SOURCES)
    assert result.review_notes == []


# --- E-P5-07.4 note never blocks ----------------------------------------------


def test_review_note_never_blocks() -> None:
    # self-checked AND independently ineligible for a real reason: still ineligible for that reason,
    # and the self-check note is present but is not itself a failing item.
    bad = Finding(
        id="F-bad",
        type="finding",
        kind="evidence",
        claim_role="generative",
        claim="A claim with no confidence basis.",
        verifiable=True,
        status="draft",
        namespace="build",
        created_at_graph="2026-07-05",
        supported_by=[{"id": "S-vendor", "locator": "p1"}],
        verification={"checked_by": "author", "independent": False},
    )
    result = verify_eligibility(bad, SOURCES)
    assert result.eligible is False
    assert "confidence_basis_missing" in result.failing_items
    assert SELF_CHECKED_ONLY not in result.failing_items  # note is not a failing item
    assert any(n.startswith(SELF_CHECKED_ONLY) for n in result.review_notes)


# --- E-P5-07.5 CLI prints the note --------------------------------------------


def test_cli_gate_verify_prints_review_note(tmp_path: Path) -> None:
    from typer.testing import CliRunner

    from caramel.cli import app

    finding_md = tmp_path / "F-verif.md"
    finding_md.write_text(
        "---\nid: F-selfcheck\ntype: finding\nkind: convention\nclaim_role: generative\n"
        'claim: "a rule"\nverifiable: true\nstatus: verified\nnamespace: build\n'
        'created_at_graph: "2026-07-05"\nverification:\n  checked_by: author\n  independent: false\n---\n',
        encoding="utf-8",
    )
    res = CliRunner().invoke(app, ["gate", "verify", str(finding_md), "--sources-dir", str(tmp_path)])
    assert SELF_CHECKED_ONLY in res.output
