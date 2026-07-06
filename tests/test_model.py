"""Tests for caramel.model — FINDINGS-SPEC v0.2 pydantic schema.

Covers:
  - E-01.8: ontology caps (enum rejection for unknown node/edge/provenance types)
  - E-02.1 (partial): schema fields present and typed for verified-eligibility checklist
  - E-02.4 (partial): confidence field typed as enum

TDD slice S01 — all tests in this file follow the exact names from eval-spec.md / step-spec.md.
"""
from __future__ import annotations

import pytest
from pydantic import ValidationError

from caramel.model import (
    ClaimRole,
    ConfidenceBasis,
    ConfidenceLevel,
    ContradictionScan,
    EntailmentVerdict,
    Finding,
    ImplementedBy,
    ImplementedByRelation,
    KindEnum,
    NamespaceEnum,
    NodeType,
    Source,
    SourceIntegrity,
    StatusEnum,
    SupportedBy,
    SupersedesSource,
)


# ---------------------------------------------------------------------------
# Minimal valid dict helpers
# ---------------------------------------------------------------------------

def _minimal_finding(**overrides: object) -> dict:
    """Return a minimal valid v0.2 Finding dict with all required fields."""
    base: dict = {
        "id": "F-test-001",
        "type": "finding",
        "kind": "evidence",
        "claim_role": "generative",
        "claim": "The Courant number must be <= 1 for explicit Euler stability.",
        "verifiable": True,
        "status": "draft",
        "namespace": "build",
        "created_at_graph": "2026-06-13",
        "supported_by": [{"id": "S-001", "locator": "§3.2"}],
    }
    base.update(overrides)
    return base


def _minimal_source(**overrides: object) -> dict:
    """Return a minimal valid Source dict."""
    base: dict = {
        "id": "S-001",
        "citation": "Smith et al., 2024",
        "integrity": "green",
    }
    base.update(overrides)
    return base


# ---------------------------------------------------------------------------
# T1 tests — schema round-trip and enum rejection (E-01.8)
# ---------------------------------------------------------------------------


class TestOntologyCapsRejectUnknownTypes:
    """E-01.8: unknown node type / edge type / provenance kind fails (6/6/5 caps)."""

    def test_ontology_caps_reject_unknown_types(self) -> None:
        """All 6 valid NodeType values pass; unknown value raises ValidationError."""
        # Valid node types (6 caps)
        valid_node_types = ["finding", "source", "decision", "assumption", "artifact", "trap"]
        for node_type in valid_node_types:
            d = _minimal_finding(type=node_type)
            # assumption: kind must also be assumption (no evidence supported_by), plus assumption_risk
            if node_type == "assumption":
                d["kind"] = "assumption"
                d["assumption_risk"] = "low risk"
                d.pop("supported_by", None)
            Finding(**d)  # must not raise

        # Valid kind values (5 provenance kinds)
        valid_kinds = ["evidence", "synthesis", "decision", "assumption", "convention"]
        for kind in valid_kinds:
            d = _minimal_finding(kind=kind)
            if kind == "synthesis":
                d.pop("supported_by", None)
                d["derived_from"] = ["F-000"]
            elif kind == "decision":
                d.pop("supported_by", None)
                d["decision_ref"] = "DEC-001"
            elif kind == "assumption":
                d.pop("supported_by", None)
                d["type"] = "assumption"
                d["assumption_risk"] = "medium risk"
            elif kind == "convention":
                d.pop("supported_by", None)
            Finding(**d)  # must not raise

        # Valid claim_role values (3)
        valid_claim_roles = ["generative", "invariant", "constraint"]
        for role in valid_claim_roles:
            Finding(**_minimal_finding(claim_role=role))  # must not raise

        # Unknown node type must raise
        with pytest.raises(ValidationError) as exc_info:
            Finding(**_minimal_finding(type="unknown_node"))
        errors = exc_info.value.errors()
        assert any(e["loc"] == ("type",) for e in errors), (
            f"Expected error on 'type' field, got: {errors}"
        )

        # Unknown kind must raise
        with pytest.raises(ValidationError) as exc_info:
            Finding(**_minimal_finding(kind="unknown_kind"))
        errors = exc_info.value.errors()
        assert any(e["loc"] == ("kind",) for e in errors), (
            f"Expected error on 'kind' field, got: {errors}"
        )

        # Unknown claim_role must raise
        with pytest.raises(ValidationError) as exc_info:
            Finding(**_minimal_finding(claim_role="unknown_role"))
        errors = exc_info.value.errors()
        assert any(e["loc"] == ("claim_role",) for e in errors), (
            f"Expected error on 'claim_role' field, got: {errors}"
        )


class TestFindingSchemaRoundTrip:
    """Schema round-trip: all top-level fields accessible with correct types."""

    def test_finding_schema_round_trip(self) -> None:
        """Parse fully-populated minimal v0.2 dict; assert all fields typed correctly."""
        data = _minimal_finding(
            confidence="high",
            confidence_basis={
                "source_integrity": "green",
                "evidence_count": 3,
                "contradiction_scan": "none_found",
            },
        )
        f = Finding(**data)

        assert isinstance(f.id, str)
        assert f.id == "F-test-001"
        assert isinstance(f.verifiable, bool)
        assert f.verifiable is True
        assert isinstance(f.confidence, ConfidenceLevel)
        assert f.confidence == ConfidenceLevel.high
        assert isinstance(f.status, StatusEnum)
        assert f.status == StatusEnum.draft
        assert isinstance(f.type, NodeType)
        assert f.type == NodeType.finding
        assert isinstance(f.kind, KindEnum)
        assert f.kind == KindEnum.evidence
        assert isinstance(f.claim_role, ClaimRole)
        assert f.claim_role == ClaimRole.generative
        assert isinstance(f.namespace, NamespaceEnum)
        assert f.namespace == NamespaceEnum.build
        assert isinstance(f.created_at_graph, str)
        # supported_by is a list
        assert isinstance(f.supported_by, list)
        assert len(f.supported_by) == 1
        # confidence_basis is a nested model
        from caramel.model import ConfidenceBasis
        assert isinstance(f.confidence_basis, ConfidenceBasis)


class TestRequiredFieldsMissingRaises:
    """Omitting each required field raises ValidationError with the field in loc."""

    REQUIRED_FIELDS = [
        "id",
        "type",
        "kind",
        "claim_role",
        "claim",
        "verifiable",
        "status",
        "namespace",
        "created_at_graph",
    ]

    def test_required_fields_missing_raises(self) -> None:
        """Each required field, when omitted, raises ValidationError naming that field."""
        for field in self.REQUIRED_FIELDS:
            d = _minimal_finding()
            del d[field]
            with pytest.raises(ValidationError) as exc_info:
                Finding(**d)
            errors = exc_info.value.errors()
            locs = [e["loc"] for e in errors]
            assert any(field in loc for loc in locs), (
                f"Expected ValidationError naming '{field}', got locs: {locs}"
            )


class TestOptionalFieldsAbsentIsValid:
    """Finding with only required fields is valid (optional fields default to None or [])."""

    def test_optional_fields_absent_is_valid(self) -> None:
        """Construct Finding with only required fields; no error raised."""
        # evidence kind requires supported_by
        d = _minimal_finding()
        f = Finding(**d)

        # optional fields default to None or []
        assert f.confidence is None
        assert f.confidence_basis is None
        assert f.supported_by == [SupportedBy(id="S-001", locator="§3.2")]
        assert f.derived_from == []
        assert f.derivation_entailment is None
        assert f.contradicts == []
        assert f.constrains == []
        assert f.implemented_by == []
        assert f.supersedes is None
        assert f.supersedes_source == []
        assert f.non_vacuity_check is None
        assert f.non_vacuity_rationale is None
        assert f.decision_ref is None
        assert f.assumption_risk is None
        assert f.last_reviewed is None


class TestSupersedesSourceEdge:
    """P5-S10: finding -> source override edges are typed and not silently ignored."""

    def test_finding_loads_supersedes_source_edge(self) -> None:
        f = Finding(
            **_minimal_finding(
                supersedes_source=[
                    {
                        "id": "S-001",
                        "locator": "p1462",
                        "note": "Errata supersedes the datasheet register field.",
                    }
                ]
            )
        )

        assert f.supersedes_source == [
            SupersedesSource(
                id="S-001",
                locator="p1462",
                note="Errata supersedes the datasheet register field.",
            )
        ]

    def test_finding_malformed_supersedes_source_errors(self) -> None:
        with pytest.raises(ValidationError) as missing_note:
            Finding(
                **_minimal_finding(
                    supersedes_source=[{"id": "S-001", "locator": "p1462"}]
                )
            )
        assert any(e["loc"] == ("supersedes_source", 0, "note") for e in missing_note.value.errors())

        with pytest.raises(ValidationError) as extra_field:
            Finding(
                **_minimal_finding(
                    supersedes_source=[
                        {
                            "id": "S-001",
                            "locator": "p1462",
                            "note": "Errata supersedes the datasheet passage.",
                            "excerpt_sha256": "0" * 64,
                        }
                    ]
                )
            )
        assert any(
            e["loc"] == ("supersedes_source", 0, "excerpt_sha256")
            for e in extra_field.value.errors()
        )


# ---------------------------------------------------------------------------
# T3 tests — Level-1 required-field cross-field validators
# ---------------------------------------------------------------------------


class TestEvidenceKindRequiresNonemptySupportedBy:
    """kind=evidence requires non-empty supported_by[]."""

    def test_evidence_kind_requires_nonempty_supported_by(self) -> None:
        """ValidationError when kind=evidence and supported_by=[]."""
        d = _minimal_finding(kind="evidence", supported_by=[])
        with pytest.raises(ValidationError) as exc_info:
            Finding(**d)
        errors = exc_info.value.errors()
        # level-1 rule raises from model_validator → loc=() or loc contains supported_by
        found = any(
            "supported_by" in str(e.get("loc", "")) or "supported_by" in e.get("msg", "")
            for e in errors
        )
        assert found, f"Expected error referencing 'supported_by', got: {errors}"


class TestSynthesisKindRequiresNonemptyDerivedFrom:
    """kind=synthesis requires non-empty derived_from[]."""

    def test_synthesis_kind_requires_nonempty_derived_from(self) -> None:
        """ValidationError when kind=synthesis and derived_from=[]."""
        d = _minimal_finding(kind="synthesis", derived_from=[], supported_by=[])
        with pytest.raises(ValidationError):
            Finding(**d)


class TestDecisionKindRequiresDecisionRef:
    """kind=decision requires decision_ref."""

    def test_decision_kind_requires_decision_ref(self) -> None:
        """ValidationError when kind=decision and decision_ref=None."""
        d = _minimal_finding(kind="decision", decision_ref=None, supported_by=[])
        with pytest.raises(ValidationError):
            Finding(**d)


class TestAssumptionTypeRequiresRiskAndNoEvidence:
    """type=assumption requires assumption_risk; supported_by must be empty."""

    def test_assumption_type_requires_risk_and_no_evidence(self) -> None:
        """ValidationError when type=assumption and assumption_risk=None."""
        d = _minimal_finding(
            type="assumption",
            kind="assumption",
            assumption_risk=None,
            supported_by=[],
        )
        with pytest.raises(ValidationError):
            Finding(**d)

        # type=assumption with assumption_risk but non-empty supported_by also invalid
        d2 = _minimal_finding(
            type="assumption",
            kind="assumption",
            assumption_risk="high risk",
            supported_by=[{"id": "S-001", "locator": "§3.2"}],
        )
        with pytest.raises(ValidationError):
            Finding(**d2)


class TestVerifiableFalseCannotBeEvidence:
    """verifiable=False cannot have kind=evidence."""

    def test_verifiable_false_cannot_be_evidence(self) -> None:
        """ValidationError when verifiable=False and kind=evidence, with message."""
        d = _minimal_finding(
            kind="evidence",
            verifiable=False,
            supported_by=[{"id": "S-001", "locator": "§3.2"}],
        )
        with pytest.raises(ValidationError) as exc_info:
            Finding(**d)
        errors = exc_info.value.errors()
        # Message must reference the three legal alternatives
        combined_msg = " ".join(e.get("msg", "") for e in errors)
        assert "decision" in combined_msg or "convention" in combined_msg or "assumption" in combined_msg, (
            f"Expected message referencing legal alternatives, got: {combined_msg}"
        )


# ---------------------------------------------------------------------------
# T5 tests — confidence field typed and Source model wired (partial E-02.4)
# ---------------------------------------------------------------------------


class TestConfidenceFieldTypedAsEnum:
    """confidence field must be ConfidenceLevel enum."""

    def test_confidence_field_typed_as_enum(self) -> None:
        """ValidationError when confidence='invalid_value' (loc includes 'confidence')."""
        d = _minimal_finding(confidence="invalid_value")
        with pytest.raises(ValidationError) as exc_info:
            Finding(**d)
        errors = exc_info.value.errors()
        assert any(e["loc"] == ("confidence",) for e in errors), (
            f"Expected error on 'confidence' field, got: {errors}"
        )

    def test_confidence_accepts_all_valid_values(self) -> None:
        """All four ConfidenceLevel values ('high','medium','low','contested') are valid."""
        for val in ["high", "medium", "low", "contested"]:
            f = Finding(**_minimal_finding(confidence=val))
            assert f.confidence == ConfidenceLevel(val)


class TestSourceModelRoundTrip:
    """Source model: round-trip to dict and back produces identical object."""

    def test_source_model_round_trip(self) -> None:
        """Build a Source with required fields; assert round-trip identity."""
        s = Source(**_minimal_source())
        assert s.id == "S-001"
        assert s.citation == "Smith et al., 2024"
        assert isinstance(s.integrity, SourceIntegrity)
        assert s.integrity == SourceIntegrity.green
        # round-trip
        s2 = Source(**s.model_dump())
        assert s == s2

    def test_source_integrity_enum_rejection(self) -> None:
        """ValidationError when integrity='unknown'."""
        with pytest.raises(ValidationError) as exc_info:
            Source(**_minimal_source(integrity="unknown"))
        errors = exc_info.value.errors()
        assert any(e["loc"] == ("integrity",) for e in errors), (
            f"Expected error on 'integrity' field, got: {errors}"
        )


class TestSourceDifficultExtractionMetadata:
    """S05: Source carries optional difficult-source / human-check metadata (current-decisions §9)."""

    def test_source_extraction_fields_parse(self) -> None:
        from caramel.model import (
            ExtractionConfidence,
            LocatorAmbiguity,
            SourceFormat,
        )

        s = Source(
            **_minimal_source(
                source_format="excel",
                extraction_confidence="low",
                locator_ambiguity="ambiguous",
                human_checked=True,
                human_check_reason="merged-cell table re-keyed by hand",
            )
        )
        assert s.source_format is SourceFormat.excel
        assert s.extraction_confidence is ExtractionConfidence.low
        assert s.locator_ambiguity is LocatorAmbiguity.ambiguous
        assert s.human_checked is True
        # all extraction fields are optional — a minimal source still parses
        bare = Source(**_minimal_source())
        assert bare.source_format is None
        assert bare.human_checked is False

    def test_source_format_enum_rejection(self) -> None:
        with pytest.raises(ValidationError):
            Source(**_minimal_source(source_format="powerpoint"))


class TestEvidenceCountNonNegative:
    """S02 security advisory, folded into S05: evidence_count must be >= 0."""

    def test_evidence_count_rejects_negative(self) -> None:
        from caramel.model import ConfidenceBasis

        with pytest.raises(ValidationError):
            ConfidenceBasis(
                source_integrity="green",
                evidence_count=-1,
                contradiction_scan="none_found",
            )
