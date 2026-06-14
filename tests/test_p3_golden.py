"""P3 golden cases — cite-or-flag (P3-S02).

G-10 (uncited domain symbol → fail, symbol named), G-11 (implemented_by→verified +
honor_verdict neutral → pass + review note, no block). Plus an R-01 determinism check.
"""
from __future__ import annotations

from caramel.citegate import check_cite_or_flag
from caramel.model import Finding

SYM = ("src/ising.py", "compute_critical_temp")


def _ising_finding(*, honor_verdict=None) -> Finding:
    ib = {"path": SYM[0], "symbol": SYM[1], "relation": "implements"}
    if honor_verdict:
        ib["honor_verdict"] = honor_verdict
    return Finding(
        id="F-ising-tc", type="finding", kind="convention", claim_role="invariant",
        claim="Ising critical temperature kT_c/J = 2/ln(1+sqrt(2)).", verifiable=True,
        status="verified", namespace="build", created_at_graph="2026-06-14",
        non_vacuity_check={"result": "fails on mutant"}, implemented_by=[ib],
    )


def test_g10_uncited_domain_symbol_fails() -> None:
    # no finding implements the symbol, no assumption -> fail, symbol named
    result = check_cite_or_flag([SYM], {}, set())
    assert result.passed is False
    assert any("compute_critical_temp" in u for u in result.uncited)


def test_g11_cited_with_honor_verdict_passes_with_note() -> None:
    findings = {"F-ising-tc": _ising_finding(honor_verdict="neutral")}
    result = check_cite_or_flag([SYM], findings, set())
    assert result.passed is True
    assert result.blocked == []
    assert any("neutral" in n for n in result.review_notes)  # surfaced, not blocking


def test_r01_cite_or_flag_is_deterministic() -> None:
    # R-01: identical inputs -> identical verdict (sorted, repeatable)
    findings = {"F-ising-tc": _ising_finding()}
    syms = [SYM, ("src/a.py", "z"), ("src/a.py", "a")]
    a = check_cite_or_flag(syms, findings, set())
    b = check_cite_or_flag(list(reversed(syms)), findings, set())
    assert a.symbols == b.symbols
    assert a.cited == b.cited and a.uncited == b.uncited and a.passed == b.passed
