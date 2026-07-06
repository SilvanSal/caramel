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
    procedure = "procedure"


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


class BindingKind(str, Enum):
    """Adjudicated applicability of a finding to a specific slice (P3-S03).

    `adjacent` = verified and true in its own scope, but adjudicated NOT applicable to this
    slice; the router quarantines it so a true-but-wrong-scope claim cannot be silently used.
    """

    applies = "applies"
    adjacent = "adjacent"


class CoverageEnum(str, Enum):
    """Declared coverage of a slice by its routed claims (P3-S03).

    `incomplete` = the eligible claims do not uniquely determine the implementation; the gate
    then requires an explicit assumption flag on every domain-critical symbol.
    """

    complete = "complete"
    incomplete = "incomplete"
    unassessed = "unassessed"


class BindingStatus(str, Enum):
    """Whether a slice's manifest carries binding adjudications (P3-S04 anchor).

    Producer (`route`) and consumers (`packet`, gap-spec dispatch) both key off this value;
    anchoring it here prevents the silent-format-fallback drift a raw string invites.
    """

    bound = "bound"
    unadjudicated = "unadjudicated"


class ReliabilityTier(str, Enum):
    """Source reliability tier — closed enum, most → least reliable (FINDINGS-SPEC v0.3).

    Every source carries one. Ordering is load-bearing: `reliability.tier_confidence_cap` maps it
    to the highest confidence a finding resting on this source may reach. See
    `gap-filling.md §Source reliability`.
    """

    primary_vendor = "primary_vendor"
    standard_body = "standard_body"
    peer_reviewed = "peer_reviewed"
    reputable_secondary = "reputable_secondary"
    expert_attestation = "expert_attestation"
    community = "community"
    uncorroborated = "uncorroborated"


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


class SupersedesSource(BaseModel):
    """A source passage this finding explicitly overrides or supersedes."""

    model_config = ConfigDict(extra="forbid")

    id: str
    locator: str
    note: str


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


class ProcedureStep(BaseModel):
    """One ordered step of a `claim_role: procedure` finding (P3-S03).

    `cites` names the declarative findings the step relies on; they join the routing closure.
    """

    order: int = Field(ge=1)
    text: str
    cites: list[str] = Field(default_factory=list)


class SliceBinding(BaseModel):
    """A recorded claim-to-slice applicability adjudication (P3-S03)."""

    id: str
    binding: BindingKind
    reason: str
    proposed_by: str | None = None


class SliceManifest(BaseModel):
    """A slice manifest: seeds plus optional binding/coverage adjudications (P3-S03).

    Level-1 rules (P3-S04): a coverage adjudication (`complete`/`incomplete`) requires a binding
    pass — otherwise the flat packet and the coverage-enforcing gate would contradict each other;
    `incomplete` requires a `coverage_note` naming exactly what is missing (it becomes the
    gap-spec research question, so a blank note would surface a meaningless question).
    """

    slice: str = ""
    seeds: list[str] = Field(default_factory=list)
    bindings: list[SliceBinding] = Field(default_factory=list)
    coverage: CoverageEnum = CoverageEnum.unassessed
    coverage_note: str | None = None

    @model_validator(mode="after")
    def _check_coverage_rules(self) -> Self:
        errors = []
        if self.coverage != CoverageEnum.unassessed and not self.bindings:
            errors.append(
                f"coverage '{self.coverage.value}' requires a binding adjudication "
                "(bindings[] non-empty); an unbound slice is 'unassessed'"
            )
        if self.coverage == CoverageEnum.incomplete and not (
            self.coverage_note and self.coverage_note.strip()
        ):
            errors.append("coverage 'incomplete' requires a coverage_note naming what is missing")
        if errors:
            raise ValueError("; ".join(errors))
        return self

    def adjacent_ids(self) -> set[str]:
        return {b.id for b in self.bindings if b.binding == BindingKind.adjacent}

    def binding_reasons(self) -> dict[str, str]:
        return {b.id: b.reason for b in self.bindings}


class Reliability(BaseModel):
    """Reliability of a source (FINDINGS-SPEC v0.3, `gap-filling.md §Source reliability`).

    Derived-never-self-reported at the finding level: a finding's confidence is capped by the
    tier of its weakest load-bearing source. `corroborated_by` names independent sources stating
    the same fact — its presence lifts the single-weak-source warning, not the tier cap.
    """

    tier: ReliabilityTier
    corroborated_by: list[str] = Field(default_factory=list)
    rationale: str | None = None


class Scope(BaseModel):
    """Applicability envelope of a finding (FINDINGS-SPEC v0.3). Shape piloted on F-same70-029.

    All fields optional so a scope block may declare only the axes that matter. A finding with no
    `scope` routes unconditionally (no silent behavior change); S02 consumes these axes to
    quarantine a finding whose scope excludes the task.
    """

    device_family: str | None = None
    silicon_revisions: list[str] = Field(default_factory=list)
    condition: str | None = None


class Verification(BaseModel):
    """Who checked a finding's entailment and whether the check was independent (v0.3, P5-S07).

    `independent == false` means the author checked their own work; `gate verify` surfaces that as
    a non-blocking review note so a self-check is never mistaken for an independent one.
    """

    checked_by: str | None = None
    independent: bool = False


class LayoutField(BaseModel):
    """One field of a register-layout finding (FINDINGS-SPEC v0.3, P5-S06).

    `bits` is `"hi:lo"` or a single `"n"`; width is derived, never stored. `reset` is the optional
    per-field reset value (display only). `target` is the optional task-target value the bound claim
    states for this field; it — never `reset` — drives the worked packing example (P5-S09/B-post B1:
    a reset decomposition anchored the subject on reset values and regressed T1 to 0/5).
    """

    name: str
    bits: str
    reset: str | None = None
    target: str | None = None


class Layout(BaseModel):
    """Structured register layout a packet renders as a field table + worked packing example.

    Optional on a finding (like `scope`): a finding with no `layout` renders as prose exactly as
    before. Consumed by `layout.render_layout_lines` (P5-S06). The YAML key is `register`; the
    attribute is `register_name` to avoid shadowing a pydantic `BaseModel` attribute.
    """

    model_config = ConfigDict(populate_by_name=True)

    register_name: str = Field(alias="register")
    offset: str | None = None
    width: int = 32
    reset: str | None = None
    fields: list[LayoutField] = Field(default_factory=list)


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
    # Reliability tier (v0.3). Optional for backward compatibility: a source with no block
    # contributes no confidence cap and no weak-source warning.
    reliability: Reliability | None = None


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
    supersedes_source: list[SupersedesSource] = Field(default_factory=list)
    steps: list[ProcedureStep] = Field(default_factory=list)
    non_vacuity_check: NonVacuityCheck | None = None
    non_vacuity_rationale: str | None = None
    decision_ref: str | None = None
    assumption_risk: str | None = None
    last_reviewed: str | None = None
    # Applicability + temporal validity (v0.3). Absent scope/validity ⇒ routes unconditionally.
    scope: Scope | None = None
    valid_from: str | None = None
    valid_to: str | None = None
    # Structured register layout (v0.3, P5-S06). Absent ⇒ rendered as prose exactly as before.
    layout: Layout | None = None
    # Independent-verification record (v0.3, P5-S07). Absent ⇒ no check claimed.
    verification: Verification | None = None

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
        if self.claim_role == ClaimRole.procedure:
            if not self.steps:
                errors.append("claim_role 'procedure' requires non-empty steps[]")
            else:
                orders = [s.order for s in self.steps]
                if orders != sorted(orders) or len(set(orders)) != len(orders):
                    errors.append("procedure steps[] must have strictly ascending unique order")
        elif self.steps:
            errors.append("steps[] is only legal on claim_role 'procedure'")
        if errors:
            raise ValueError("; ".join(errors))
        return self
