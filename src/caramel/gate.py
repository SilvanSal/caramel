"""Verified-eligibility gate (S06).

The `verified`-eligibility verdict is **computed, not prompted** (E-02.3): `verify_eligibility`
composes the deterministic Tier-1 checks (S02–S05 + non-vacuity) into a 7-item checklist and
returns the named items that fail. No LLM, no network. A finding is verified-eligible iff every
item passes.

`GateResult.failing_items` (gate-ineligible) is kept distinct from `ValidationResult.errors`
(structurally invalid): the `structurally_invalid` roll-up item links the two without duplicating
the specific schema error codes into the gate output.
"""
from __future__ import annotations

from dataclasses import dataclass, field
from pathlib import Path

from caramel.atomicity import check_atomicity
from caramel.confidence import check_confidence
from caramel.excerpt import check_excerpt_hashes
from caramel.model import (
    ContradictionScan,
    ContradictionStatus,
    EntailmentVerdict,
    Finding,
    KindEnum,
)
from caramel.structural import check_non_vacuity, check_structural

DEFAULT_SOURCES_DIR = Path("knowledge/sources")


SELF_CHECKED_ONLY = "verification_self_checked_only"


@dataclass
class GateResult:
    eligible: bool
    failing_items: list[str]
    # Non-blocking honesty signals (kept distinct from failing_items, which gates eligibility).
    review_notes: list[str] = field(default_factory=list)


def verify_eligibility(
    finding: Finding,
    sources_dir: Path | str = DEFAULT_SOURCES_DIR,
) -> GateResult:
    """Run the `verified`-eligibility checklist over *finding* (E-02.1, E-02.3).

    Returns a deterministic, ordered list of failing item names; ``eligible`` is True only when
    every item passes. Pure composition of the offline Tier-1 checks — no prompt, no network.
    """
    items: list[str] = []

    # 1 — the claim is a single atomic predicate.
    if check_atomicity(finding):
        items.append("not_atomic")

    # 2 — the claim is verifiable.
    if not finding.verifiable:
        items.append("not_verifiable")

    # 3 — every cited source's entailment is `support` (vacuous for synthesis: no supported_by).
    if any(
        sb.entailment is None or sb.entailment.verdict != EntailmentVerdict.support
        for sb in finding.supported_by
    ):
        items.append("entailment_not_all_support")

    # 4 — the confidence basis is populated.
    if finding.confidence_basis is None:
        items.append("confidence_basis_missing")

    # 5 — no confirmed contradiction (scan or an inline contradicts edge).
    basis_confirmed = (
        finding.confidence_basis is not None
        and finding.confidence_basis.contradiction_scan == ContradictionScan.confirmed
    )
    edge_confirmed = any(c.status == ContradictionStatus.confirmed for c in finding.contradicts)
    if basis_confirmed or edge_confirmed:
        items.append("confirmed_contradiction")

    # 6 — a synthesis must carry a `support` derivation entailment.
    if finding.kind == KindEnum.synthesis:
        de = finding.derivation_entailment
        if de is None or de.verdict != EntailmentVerdict.support:
            items.append("synthesis_derivation_unsupported")

    # 7 — the stored confidence matches the value derived from the basis.
    if check_confidence(finding):
        items.append("confidence_mismatch")

    # roll-up — the finding must be structurally valid at all (Tier-1 errors). Kept as one item so
    # the gate's failing_items stays distinct from ValidationResult's specific error codes.
    structurally_invalid = bool(
        check_structural(finding)
        or check_non_vacuity(finding)
        or check_atomicity(finding)
        or check_excerpt_hashes(finding, sources_dir)
        or check_confidence(finding)
    )
    if structurally_invalid:
        items.append("structurally_invalid")

    # Non-blocking honesty note: a recorded self-check is not an independent one (P5-S07). Eligibility
    # is unchanged — the note is a review signal, never a gate. An absent verification claims nothing.
    review_notes: list[str] = []
    if finding.verification is not None and not finding.verification.independent:
        checker = finding.verification.checked_by or "author"
        review_notes.append(
            f"{SELF_CHECKED_ONLY}: {finding.id} entailment was checked by '{checker}' but not "
            f"independently of the author - needs a second-agent review"
        )

    return GateResult(eligible=not items, failing_items=items, review_notes=review_notes)
