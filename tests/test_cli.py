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


class TestExitCodeAndSourcesDir:
    """E-01.1 exit-code contract + the --sources-dir option (S07)."""

    def test_validate_exit_code_matches_rule_outcome(self) -> None:
        # a Tier-1 failure (non-vacuity) -> exit 1 with the machine-readable error code
        bad = runner.invoke(app, ["validate", str(FIXTURES / "F-tobramycin-v2.md")])
        assert bad.exit_code == 1
        assert "invariant_non_vacuity_missing" in bad.output
        # a clean valid finding -> exit 0
        ok = runner.invoke(app, ["validate", str(FIXTURES / "F-valid-v02.md")])
        assert ok.exit_code == 0

    def test_sources_dir_option_makes_g01_validate_and_gate_clean(self) -> None:
        src = str(FIXTURES / "sources")
        v = runner.invoke(
            app, ["validate", "--sources-dir", src, str(FIXTURES / "F-ising-tc.md")]
        )
        assert v.exit_code == 0
        assert "verdict=PASS" in v.output and "gate=eligible" in v.output
        g = runner.invoke(
            app, ["gate", "verify", "--sources-dir", src, str(FIXTURES / "F-ising-tc.md")]
        )
        assert g.exit_code == 0
        assert "eligible" in g.output
