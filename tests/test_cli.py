"""CLI smoke tests — caramel validate / gate verify (S06).

Exercises the Typer app end-to-end over fixtures, including the verified-eligibility gate.
"""
from __future__ import annotations

from pathlib import Path

from typer.testing import CliRunner

from caramel.cli import app

runner = CliRunner()
FIXTURES = Path(__file__).parent / "fixtures"


class TestGateVerifyCommand:
    def test_gate_verify_ineligible_exits_nonzero_and_lists_items(self) -> None:
        # F-tobramycin-v2: invariant with no non_vacuity_check and no confidence_basis
        result = runner.invoke(app, ["gate", "verify", str(FIXTURES / "F-tobramycin-v2.md")])
        assert result.exit_code == 1
        assert "ineligible" in result.stdout
        # failing items are surfaced (combined stream in CliRunner)
        assert "confidence_basis_missing" in result.output

    def test_validate_g05_reports_invariant_non_vacuity_missing(self) -> None:
        result = runner.invoke(app, ["validate", str(FIXTURES / "F-tobramycin-v2.md")])
        assert result.exit_code == 1
        assert "invariant_non_vacuity_missing" in result.output

    def test_validate_passes_for_valid_draft_even_if_gate_ineligible(self) -> None:
        # F-valid-v02 is a valid draft: Tier-1 valid (exit 0) though not yet verified-eligible.
        result = runner.invoke(app, ["validate", str(FIXTURES / "F-valid-v02.md")])
        assert result.exit_code == 0
        assert "verdict=PASS" in result.output
        assert "gate=ineligible" in result.output  # reported, but does not fail validate
