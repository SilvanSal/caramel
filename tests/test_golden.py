"""Golden-case corpus + R-01 regression lock (S07).

The five P1 deterministic Tier-1 golden cases (G-01/02/03/05/08) driven end-to-end through
build_graph -> validate (+ verify_eligibility for G-01) against the fixture sources. R-01 asserts
their verdicts are stable; identical inputs must yield identical verdicts every run.

G-04, G-06..G-13 are P2/P3 (routing / JTMS / cite-or-flag) and are intentionally absent from P1.
"""
from __future__ import annotations

from pathlib import Path

import frontmatter
import pytest

from caramel.gate import verify_eligibility
from caramel.graph import build_graph
from caramel.model import Finding
from caramel.validate import validate

FIXTURES = Path(__file__).parent / "fixtures"
SOURCES = FIXTURES / "sources"


def _load(name: str) -> Finding:
    return Finding(**dict(frontmatter.load(str(FIXTURES / name)).metadata))


def _tamper_hash(finding: Finding) -> Finding:
    """G-02: same as G-01 but with a non-matching excerpt_sha256."""
    data = finding.model_dump()
    data["supported_by"][0]["excerpt_sha256"] = "0" * 64
    return Finding(**data)


# (case_id, finding, expected_error_code_prefix_or_None)
def _cases() -> list[tuple[str, Finding, str | None]]:
    g01 = _load("F-ising-tc.md")
    return [
        ("G-01", g01, None),  # clean -> validate ok
        ("G-02", _tamper_hash(g01), "excerpt_hash_mismatch"),
        ("G-03", _load("F-ising-bad-atom.md"), "split-required"),
        ("G-05", _load("F-tobramycin-v2.md"), "invariant_non_vacuity_missing"),
        ("G-08", _load("F-syn-g08.md"), "confidence_not_derivable"),
    ]


@pytest.mark.parametrize("case_id,finding,expected", _cases(), ids=lambda v: v if isinstance(v, str) else "")
def test_golden_cases_stable_across_slices(case_id: str, finding: Finding, expected: str | None) -> None:
    """R-01: each P1 golden case yields its exact, deterministic verdict."""
    result = validate(build_graph(finding), SOURCES)
    if expected is None:
        assert result.ok is True
        assert result.errors == []
    else:
        assert result.ok is False
        assert any(e.startswith(expected) for e in result.errors), result.errors
    # determinism: a second run is byte-identical
    again = validate(build_graph(finding), SOURCES)
    assert again.errors == result.errors and again.ok == result.ok


# --- per-case named tests for eval-name traceability ---


def test_g01_hash_match_passes_and_is_eligible() -> None:
    f = _load("F-ising-tc.md")
    assert validate(build_graph(f), SOURCES).ok is True
    gate = verify_eligibility(f, SOURCES)
    assert gate.eligible is True and gate.failing_items == []
    assert f.confidence.value == "medium"  # single-source support derives medium


def test_g02_hash_mismatch_fails() -> None:
    f = _tamper_hash(_load("F-ising-tc.md"))
    r = validate(build_graph(f), SOURCES)
    assert r.ok is False and any(e.startswith("excerpt_hash_mismatch") for e in r.errors)


def test_g03_conjunction_split_required() -> None:
    r = validate(build_graph(_load("F-ising-bad-atom.md")), SOURCES)
    assert any(e.startswith("split-required") for e in r.errors)


def test_g05_invariant_non_vacuity_missing() -> None:
    r = validate(build_graph(_load("F-tobramycin-v2.md")), SOURCES)
    assert any(e.startswith("invariant_non_vacuity_missing") for e in r.errors)


def test_g08_confidence_not_derivable() -> None:
    r = validate(build_graph(_load("F-syn-g08.md")), SOURCES)
    assert any(e.startswith("confidence_not_derivable") for e in r.errors)
