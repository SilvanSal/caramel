"""FINDINGS-SPEC v0.2 pydantic models — full schema with enums and nested models.

Provides:
  - All enum types for ontology-cap enforcement (E-01.8)
  - Nested sub-models for ConfidenceBasis, SupportedBy, Entailment, etc.
  - Finding: the primary domain entity (Level-1 cross-field rules in T4)
  - Source: literature / evidence source entity

Out of scope here (later slices):
  - Confidence derivation algorithm (S02)
  - Atomicity heuristic (S04)
  - excerpt_sha256 recompute logic (S05)
  - Non-vacuity enforcement (S06)
  - Gate checklist aggregation (S06)
"""
from __future__ import annotations

from enum import Enum

from pydantic import BaseModel, ConfigDict, Field, model_validator
from typing_extensions import Self


# ---------------------------------------------------------------------------
# Enums
# ---------------------------------------------------------------------------


class NodeType(str, Enum):
    """Node types — 6 ontology caps (E-01.8)."""

    finding = "finding"
    source = "source"
    decision = "decision"
    assumption = "assumption"
    artifact = "artifact"
    trap = "trap"


class KindEnum(str, Enum):
    """Provenance kinds — 5 ontology caps (E-01.8)."""

    evidence = "evidence"
    synthesis = "synthesis"
    decision = "decision"
    assumption = "assumption"
    convention = "convention"


class ClaimRole(str, Enum):
    """Claim role: how the finding participates in inference."""

    generative = "generative"
    invariant = "invariant"
    constraint = "constraint"


class StatusEnum(str, Enum):
    """Finding lifecycle status."""

    draft = "draft"
    verified = "verified"
    disputed = "disputed"
    superseded = "superseded"
    retired = "retired"


class ConfidenceLevel(str, Enum):
    """Confidence level for a finding (S01 owns field type; derivation is S02)."""

    high = "high"
    medium = "medium"
    low = "low"
    contested = "contested"


class NamespaceEnum(str, Enum):
    """Knowledge namespace — partitions findings by concern."""

    build = "build"
    product = "product"


class EntailmentVerdict(str, Enum):
    """Logical entailment verdict between evidence and claim."""

    support = "support"
    partial = "partial"
    neutral = "neutral"
    contradict = "contradict"


class SourceIntegrity(str, Enum):
    """Assessed integrity of a source document."""

    green = "green"
    yellow = "yellow"
    red = "red"


class ContradictionScan(str, Enum):
    """State of contradiction scanning for a finding."""

    none_found = "none_found"
    draft = "draft"
    confirmed = "confirmed"


class ImplementedByRelation(str, Enum):
    """Relation type for implemented_by edges."""

    implements = "implements"
    constrains = "constrains"
    tests = "tests"
    assumes = "assumes"


class SourceFormat(str, Enum):
    """Declared format of a source's underlying material (drives E-01.4 hash required/optional)."""

    html = "html"
    arxiv = "arxiv"
    pdf = "pdf"
    excel = "excel"
    ocr = "ocr"
    diagram = "diagram"
    other = "other"


class ExtractionConfidence(str, Enum):
    """Declared confidence that the local excerpt was extracted faithfully from the source."""

    high = "high"
    medium = "medium"
    low = "low"
    unknown = "unknown"


class LocatorAmbiguity(str, Enum):
    """Declared ambiguity of resolving the finding's locator to the source passage."""

    none = "none"
    possible = "possible"
    ambiguous = "ambiguous"


class ContradictionStatus(str, Enum):
    """Status of a contradicts edge."""

    draft = "draft"
    confirmed = "confirmed"
    rejected = "rejected"


# ---------------------------------------------------------------------------
# Nested sub-models
# ---------------------------------------------------------------------------


class Entailment(BaseModel):
    """Entailment check result for a single SupportedBy link."""

    verdict: EntailmentVerdict
    method: str | None = None
    model: str | None = None
    checked_at: str | None = None


class SupportedBy(BaseModel):
    """A single piece of evidence supporting a finding."""

    id: str
    locator: str
    excerpt_sha256: str | None = None
    entailment: Entailment | None = None


class ConfidenceBasis(BaseModel):
    """Inputs to the confidence derivation algorithm (algorithm itself is S02)."""

    aggregate_entailment: EntailmentVerdict | None = None
    source_integrity: SourceIntegrity
    evidence_count: int = Field(ge=0)
    contradiction_scan: ContradictionScan
    parent_confidence_floor: ConfidenceLevel | None = None
    human_signoff: bool = False


class ImplementedBy(BaseModel):
    """Link from a finding to the code that implements or is constrained by it."""

    path: str
    symbol: str
    relation: ImplementedByRelation
    honor_verdict: EntailmentVerdict | None = None


class ContradictsEdge(BaseModel):
    """Edge representing a claimed contradiction between two findings."""

    id: str
    status: ContradictionStatus
    proposed_by: str | None = None


class DerivationEntailment(BaseModel):
    """Entailment check for synthesis derivation chain (check logic is S06)."""

    verdict: EntailmentVerdict
    method: str | None = None
    checked_at: str | None = None


class NonVacuityCheck(BaseModel):
    """Non-vacuity check result (enforcement logic is S06)."""

    result: str | None = None
    method: str | None = None
    checked_at: str | None = None


# ---------------------------------------------------------------------------
# Source entity
# ---------------------------------------------------------------------------


class Source(BaseModel):
    """A literature or evidence source referenced by findings."""

    id: str
    citation: str
    doi: str | None = None
    retrieved_at: str | None = None
    integrity: SourceIntegrity
    full_text_ingested: bool = False
    # Difficult-source / human-check metadata (declarative; current-decisions §9). caramel reads
    # these flags but never parses the underlying document.
    source_format: SourceFormat | None = None
    extraction_confidence: ExtractionConfidence | None = None
    locator_ambiguity: LocatorAmbiguity | None = None
    human_checked: bool = False
    human_check_reason: str | None = None


# ---------------------------------------------------------------------------
# Finding — primary domain entity
# ---------------------------------------------------------------------------


class Finding(BaseModel):
    """Full FINDINGS-SPEC v0.2 finding node with Level-1 cross-field validation.

    Required fields enforce the minimum complete finding.
    Optional fields default to None or [] for draft findings.
    Level-1 cross-field rules (kind/type constraints) are enforced by
    _check_level1_rules model_validator.
    """

    model_config = ConfigDict(use_enum_values=False)

    # --- Required fields ---
    id: str
    type: NodeType
    kind: KindEnum
    claim_role: ClaimRole
    claim: str
    verifiable: bool
    status: StatusEnum
    namespace: NamespaceEnum
    created_at_graph: str

    # --- Optional fields ---
    confidence: ConfidenceLevel | None = None
    confidence_basis: ConfidenceBasis | None = None
    supported_by: list[SupportedBy] = Field(default_factory=list)
    derived_from: list[str] = Field(default_factory=list)
    derivation_entailment: DerivationEntailment | None = None
    contradicts: list[ContradictsEdge] = Field(default_factory=list)
    constrains: list[str] = Field(default_factory=list)
    implemented_by: list[ImplementedBy] = Field(default_factory=list)
    supersedes: str | None = None
    non_vacuity_check: NonVacuityCheck | None = None
    non_vacuity_rationale: str | None = None
    decision_ref: str | None = None
    assumption_risk: str | None = None
    last_reviewed: str | None = None

    @model_validator(mode="after")
    def _check_level1_rules(self) -> Self:
        """Enforce Level-1 cross-field rules for kind/type constraints."""
        errors = []
        if self.kind == KindEnum.evidence and not self.supported_by:
            errors.append("kind 'evidence' requires non-empty supported_by[]")
        if self.kind == KindEnum.synthesis and not self.derived_from:
            errors.append("kind 'synthesis' requires non-empty derived_from[]")
        if self.kind == KindEnum.decision and self.decision_ref is None:
            errors.append("kind 'decision' requires decision_ref")
        if self.type == NodeType.assumption:
            if self.assumption_risk is None:
                errors.append("type 'assumption' requires assumption_risk")
            if self.supported_by:
                errors.append("type 'assumption' must have empty supported_by[]")
        if not self.verifiable and self.kind == KindEnum.evidence:
            errors.append(
                "verifiable:false cannot be kind 'evidence'; "
                "legal alternatives: kind 'decision', 'convention', or type 'assumption'"
            )
        if errors:
            raise ValueError("; ".join(errors))
        return self
