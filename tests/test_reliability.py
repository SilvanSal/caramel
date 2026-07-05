"""P5-S01 — source reliability cap + weak-source flag, scope + temporal schema.

Eval rows E-P5-01.1 .. .7. The cap extends "derive, never self-report" to source quality; the
warning keeps a lone weak source visible instead of laundered into `verified`.
"""
from __future__ import annotations

from pathlib import Path

import frontmatter
import pytest
from pydantic import ValidationError

from caramel.graph import build_graph
from caramel.model import ConfidenceLevel, Finding, ReliabilityTier, Scope, Source
from caramel.reliability import (
    CONFIDENCE_EXCEEDS_SOURCE_RELIABILITY,
    RELIABILITY_TIER_INVALID,
    REVIEW_REQUIRED,
    check_reliability,
    tier_confidence_cap,
)
from caramel.validate import validate

FIXTURES = Path(__file__).parent / "fixtures"
SOURCES = FIXTURES / "sources"


def _finding(
    *,
    source_id: str,
    confidence: str,
    fid: str = "F-rel-test",
    extra_sources: list[str] | None = None,
) -> Finding:
    """A minimal verified evidence finding citing one (or more) fixture source(s)."""
    supported = [{"id": source_id, "locator": "p1", "entailment": {"verdict": "support"}}]
    for sid in extra_sources or []:
        supported.append({"id": sid, "locator": "p1", "entailment": {"verdict": "support"}})
    return Finding(
        id=fid,
        type="finding",
        kind="evidence",
        claim_role="generative",
        claim="Register FOO is at offset 0x0C.",
        verifiable=True,
        status="verified",
        namespace="build",
        created_at_graph="2026-07-05",
        confidence=confidence,
        supported_by=supported,
    )


# --- E-P5-01.1 tier from a closed enum ---------------------------------------


def test_source_tier_from_closed_enum() -> None:
    good = Source(
        id="S-x",
        citation="c",
        integrity="green",
        reliability={"tier": "primary_vendor", "rationale": "vendor doc"},
    )
    assert good.reliability is not None
    assert good.reliability.tier == ReliabilityTier.primary_vendor
    with pytest.raises(ValidationError):
        Source(id="S-x", citation="c", integrity="green", reliability={"tier": "blogpost"})


def test_invalid_tier_in_cited_source_is_validator_error() -> None:
    errors, _ = check_reliability(_finding(source_id="S-badtier", confidence="medium"), SOURCES)
    assert any(e.startswith(RELIABILITY_TIER_INVALID) for e in errors), errors


# --- E-P5-01.2 / .3 confidence cap -------------------------------------------


def test_confidence_capped_by_uncorroborated_source() -> None:
    # S-forum is `community` (a lone-weak tier capped at medium); stored `high` is not licensed.
    errors, _ = check_reliability(_finding(source_id="S-forum", confidence="high"), SOURCES)
    assert any(e.startswith(CONFIDENCE_EXCEEDS_SOURCE_RELIABILITY) for e in errors), errors


def test_weak_source_permits_medium_confidence() -> None:
    errors, _ = check_reliability(_finding(source_id="S-forum", confidence="medium"), SOURCES)
    assert not any(e.startswith(CONFIDENCE_EXCEEDS_SOURCE_RELIABILITY) for e in errors), errors


def test_strong_tier_permits_high_confidence() -> None:
    errors, warnings = check_reliability(_finding(source_id="S-vendor", confidence="high"), SOURCES)
    assert errors == []
    assert warnings == []
    assert tier_confidence_cap(ReliabilityTier.primary_vendor) == ConfidenceLevel.high


def test_weakest_source_drives_the_cap() -> None:
    # primary_vendor (cap high) + community (cap medium) -> weakest wins, high is unlicensed.
    finding = _finding(source_id="S-vendor", confidence="high", extra_sources=["S-forum"])
    errors, _ = check_reliability(finding, SOURCES)
    assert any(e.startswith(CONFIDENCE_EXCEEDS_SOURCE_RELIABILITY) for e in errors), errors


# --- E-P5-01.4 / .5 single-weak-source warning -------------------------------


def test_single_weak_source_surfaces_review_required() -> None:
    _errors, warnings = check_reliability(
        _finding(source_id="S-forum", confidence="medium"), SOURCES
    )
    assert any(w.startswith(REVIEW_REQUIRED) for w in warnings), warnings


def test_corroborated_weak_source_no_warning() -> None:
    # S-uncorr-corr is uncorroborated but names a corroborating source -> no lone-weak flag.
    _errors, warnings = check_reliability(
        _finding(source_id="S-uncorr-corr", confidence="medium"), SOURCES
    )
    assert not any(w.startswith(REVIEW_REQUIRED) for w in warnings), warnings


def test_two_weak_sources_are_not_single() -> None:
    finding = _finding(source_id="S-forum", confidence="medium", extra_sources=["S-uncorr-corr"])
    _errors, warnings = check_reliability(finding, SOURCES)
    assert not any(w.startswith(REVIEW_REQUIRED) for w in warnings), warnings


# --- E-P5-01.6 scope + temporal fields ---------------------------------------


def test_scope_and_validity_fields_parse() -> None:
    finding = Finding(**dict(frontmatter.load(str(FIXTURES / "F-scope-temporal.md")).metadata))
    assert isinstance(finding.scope, Scope)
    assert finding.scope.device_family == "SAM E70/S70/V70/V71"
    assert finding.scope.silicon_revisions == ["B"]
    assert finding.valid_from == "2026-01-01"
    assert finding.valid_to == "2027-01-01"


def test_finding_without_scope_defaults_to_none() -> None:
    finding = _finding(source_id="S-vendor", confidence="high")
    assert finding.scope is None
    assert finding.valid_from is None and finding.valid_to is None


# --- E-P5-01.7 backward compatibility ----------------------------------------


def test_source_without_reliability_no_cap_no_warning() -> None:
    # S-onsager declares no reliability block -> contributes neither cap nor flag.
    errors, warnings = check_reliability(_finding(source_id="S-onsager", confidence="high"), SOURCES)
    assert errors == []
    assert warnings == []


def test_scope_temporal_fixture_validates_end_to_end() -> None:
    finding = Finding(**dict(frontmatter.load(str(FIXTURES / "F-scope-temporal.md")).metadata))
    result = validate(build_graph(finding), SOURCES)
    # single primary_vendor source derives `medium`; scope/validity are inert to Tier-1.
    assert result.ok is True, result.errors
