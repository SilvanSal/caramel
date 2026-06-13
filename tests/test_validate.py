"""Tests for caramel.validate — confidence-derivation enforcement wired end-to-end (S02).

Covers:
  - E-02.4: a finding whose stored `confidence` != derived value fails validation
  - G-08:   synthesis claiming `high` not licensed by its basis fails with
            error code `confidence_not_derivable`

These exercise the real path build_graph -> validate, the same pipe the CLI runs.
"""
from __future__ import annotations

from pathlib import Path

import frontmatter

from caramel.graph import build_graph
from caramel.model import Finding
from caramel.validate import validate

FIXTURES = Path(__file__).parent / "fixtures"


def _finding(**overrides: object) -> Finding:
    """A minimal evidence finding with a single supporting source (derives `medium`)."""
    base: dict = {
        "id": "F-test-conf",
        "type": "finding",
        "kind": "evidence",
        "claim_role": "generative",
        "claim": "The Courant number must be <= 1 for explicit Euler stability.",
        "verifiable": True,
        "status": "draft",
        "namespace": "build",
        "created_at_graph": "2026-06-13",
        "supported_by": [
            {"id": "S-001", "locator": "§3.2", "entailment": {"verdict": "support"}}
        ],
        "confidence_basis": {
            "aggregate_entailment": "support",
            "source_integrity": "green",
            "evidence_count": 1,
            "contradiction_scan": "none_found",
        },
    }
    base.update(overrides)
    return Finding(**base)


def _validate(finding: Finding):
    return validate(build_graph(finding))


class TestStoredConfidenceMustMatchDerived:
    """E-02.4: stored `confidence` must equal the value derived from `confidence_basis`."""

    def test_stored_confidence_must_match_derived(self) -> None:
        # single source -> derives `medium`; stored `high` is a self-report -> reject
        result = _validate(_finding(confidence="high"))
        assert result.ok is False
        assert any("confidence_not_derivable" in e for e in result.errors)

        # stored value equals derived -> passes the confidence check
        ok_result = _validate(_finding(confidence="medium"))
        assert ok_result.ok is True
        assert not any("confidence_not_derivable" in e for e in ok_result.errors)

    def test_absent_basis_is_not_a_confidence_error(self) -> None:
        # No confidence_basis and no confidence (legacy/draft) -> S02 stays silent; the
        # absence case belongs to the S06 verified-eligibility gate, not the derivation check.
        # (A kind:convention finding legitimately carries neither.)
        result = _validate(
            Finding(
                id="F-legacy",
                type="finding",
                kind="convention",
                claim_role="generative",
                claim="Use snake_case for module names.",
                verifiable=False,
                status="draft",
                namespace="build",
                created_at_graph="2026-06-13",
            )
        )
        assert not any("confidence_not_derivable" in e for e in result.errors)


class TestStructuralWiredIntoValidate:
    """E-01.3 end-to-end: validate() surfaces structural errors via the same pipe as the CLI."""

    def test_verified_evidence_without_entailment_fails_end_to_end(self) -> None:
        post = frontmatter.load(str(FIXTURES / "F-verified-no-entailment.md"))
        finding = Finding(**dict(post.metadata))
        result = _validate(finding)
        assert result.ok is False
        assert any(e.startswith("missing_entailment_verdict") for e in result.errors)


class TestG08SynthesisHighNotLicensed:
    """G-08: synthesis with parent_confidence_floor=medium cannot store confidence=high."""

    def test_g08_synthesis_high_not_licensed_fails(self) -> None:
        post = frontmatter.load(str(FIXTURES / "F-syn-g08.md"))
        finding = Finding(**dict(post.metadata))
        result = _validate(finding)
        assert result.ok is False
        assert any(e.startswith("confidence_not_derivable") for e in result.errors)


class TestG03ConjunctionClaimSplitRequired:
    """G-03: a two-predicate claim joined by a bare `and` is flagged split-required."""

    def test_g03_conjunction_claim_split_required(self) -> None:
        post = frontmatter.load(str(FIXTURES / "F-ising-bad-atom.md"))
        finding = Finding(**dict(post.metadata))
        result = _validate(finding)
        assert result.ok is False
        assert any(e.startswith("split-required") for e in result.errors)
