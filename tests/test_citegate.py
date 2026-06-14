"""Tests for caramel.citegate — cite-or-flag gate (P3-S01).

E-06.1 (uncited fails), E-06.2 (implements→dirty blocks), E-06.3 (honor_verdict review-assist),
E-06.4 (deterministic verdict file), E-06.5 (declared symbols only).
"""
from __future__ import annotations

import json

from caramel.citegate import (
    CiteFlagResult,
    check_cite_or_flag,
    write_verdict_file,
)
from caramel.model import Finding


def _f(fid, *, status="verified", type_="finding", implemented_by=None):
    return Finding(
        id=fid, type=type_, kind="convention", claim_role="generative", claim=f"c {fid}",
        verifiable=True, status=status, namespace="build", created_at_graph="2026-06-14",
        assumption_risk="r" if type_ == "assumption" else None,
        implemented_by=implemented_by or [],
    )


def _ib(path, symbol, relation="implements", honor_verdict=None):
    d = {"path": path, "symbol": symbol, "relation": relation}
    if honor_verdict:
        d["honor_verdict"] = honor_verdict
    return d


SYM = ("src/phys.py", "compute_critical_temp")


class TestCiteOrFlag:
    def test_cite_or_flag_blocks_uncited_domain_symbol(self) -> None:
        # E-06.1 / G-10: no implementer, no assumption -> uncited fail, symbol named
        r = check_cite_or_flag([SYM], {}, set())
        assert r.passed is False
        assert any("compute_critical_temp" in u for u in r.uncited)

    def test_cited_by_verified_finding_passes(self) -> None:
        findings = {"F-tc": _f("F-tc", implemented_by=[_ib(*SYM)])}
        r = check_cite_or_flag([SYM], findings, set())
        assert r.passed is True
        assert any("compute_critical_temp" in c for c in r.cited)

    def test_implements_dirty_finding_blocks_gate(self) -> None:
        # E-06.2: the only implementer is dirty -> blocked
        findings = {"F-tc": _f("F-tc", implemented_by=[_ib(*SYM)])}
        r = check_cite_or_flag([SYM], findings, {"F-tc"})
        assert r.passed is False
        assert any("compute_critical_temp" in b for b in r.blocked)

    def test_flagged_assumption_satisfies_gate(self) -> None:
        findings = {
            "F-asm": _f("F-asm", type_="assumption", implemented_by=[_ib(*SYM, relation="assumes")])
        }
        r = check_cite_or_flag([SYM], findings, set())
        assert r.passed is True
        assert any("compute_critical_temp" in f for f in r.flagged)

    def test_honor_verdict_is_review_assist_not_gate(self) -> None:
        # E-06.3 / G-11: verified implementer + honor_verdict neutral -> pass + review note, no block
        findings = {"F-tc": _f("F-tc", implemented_by=[_ib(*SYM, honor_verdict="neutral")])}
        r = check_cite_or_flag([SYM], findings, set())
        assert r.passed is True
        assert r.blocked == []
        assert any("neutral" in n for n in r.review_notes)

    def test_gate_uses_declared_domain_critical_symbols(self) -> None:
        # E-06.5: only the declared symbol is checked; an unrelated finding does not auto-add symbols
        findings = {"F-other": _f("F-other", implemented_by=[_ib("src/x.py", "other_sym")])}
        r = check_cite_or_flag([SYM], findings, set())
        # SYM is uncited; the gate did not invent a symbol from F-other
        assert any("compute_critical_temp" in u for u in r.uncited)
        assert all("other_sym" not in s for s in r.uncited + r.cited + r.blocked)

    def test_gate_emits_deterministic_verdict_file(self, tmp_path) -> None:
        findings = {"F-tc": _f("F-tc", implemented_by=[_ib(*SYM)])}
        r = check_cite_or_flag([SYM, ("src/a.py", "z"), ("src/a.py", "a")], findings, set())
        p1 = tmp_path / "v1.json"
        p2 = tmp_path / "v2.json"
        write_verdict_file(r, p1)
        write_verdict_file(r, p2)
        assert p1.read_text(encoding="utf-8") == p2.read_text(encoding="utf-8")
        data = json.loads(p1.read_text(encoding="utf-8"))
        assert "passed" in data and isinstance(data["symbols"], list)
        # symbols sorted deterministically
        keys = [s["symbol"] for s in data["symbols"]]
        assert keys == sorted(keys)
        assert isinstance(r, CiteFlagResult)


class TestCiteOrFlagCLI:
    def test_cli_blocks_uncited_and_writes_verdict(self, tmp_path) -> None:
        from pathlib import Path

        from typer.testing import CliRunner

        from caramel.cli import app

        fixtures = Path(__file__).parent / "fixtures"
        manifest = tmp_path / "symbols.md"
        manifest.write_text(
            "---\nsymbols:\n  - path: src/phys.py\n    symbol: compute_critical_temp\n---\n",
            encoding="utf-8",
        )
        out = tmp_path / "verdict.json"
        result = CliRunner().invoke(
            app,
            [
                "gate", "cite-or-flag",
                "--manifest", str(manifest),
                "--findings-dir", str(fixtures / "corpus"),
                "--out", str(out),
            ],
        )
        assert result.exit_code == 1  # uncited symbol -> gate blocks
        assert "compute_critical_temp" in result.output
        assert out.is_file()
