"""Deterministic confidence derivation (S02).

`confidence` is a pure function of `confidence_basis` (RF-018) — derived, never
self-reported. This module implements:

  - `fold_aggregate_entailment` — deterministic, order-independent fold over a finding's
    `supported_by[].entailment` verdicts (E-04.4).
  - `derive_confidence` — the documented derivation ladder (E-04.1, E-04.2, E-04.3).

Both are pure (no I/O, no module globals beyond the injected `k_high` default), so identical
inputs give byte-identical outputs — the non-negotiable-#3 determinism guarantee.

Source of the rule: `specs/knowledge-core/design.md` §"Confidence derivation rule".
"""
from __future__ import annotations

from collections.abc import Sequence

from caramel.config import K_HIGH
from caramel.model import (
    ConfidenceBasis,
    ConfidenceLevel,
    ContradictionScan,
    EntailmentVerdict,
    Finding,
    KindEnum,
    SourceIntegrity,
)

# Error code emitted when a stored value is not licensed by the derivation rule. The literal
# token is a contract (G-08 asserts it); keep it stable.
CONFIDENCE_NOT_DERIVABLE = "confidence_not_derivable"

# Fold priority: any contradict wins, then neutral, then partial, otherwise support.
# Higher number = higher precedence in the fold.
_ENTAILMENT_PRIORITY: dict[EntailmentVerdict, int] = {
    EntailmentVerdict.support: 0,
    EntailmentVerdict.partial: 1,
    EntailmentVerdict.neutral: 2,
    EntailmentVerdict.contradict: 3,
}


def fold_aggregate_entailment(
    verdicts: Sequence[EntailmentVerdict],
) -> EntailmentVerdict | None:
    """Fold per-source entailment verdicts into one aggregate verdict (E-04.4).

    Priority order: ``contradict > neutral > partial > support``. Implemented as a max over a
    fixed priority map so the result is independent of input order (non-negotiable #3). Returns
    ``None`` for an empty sequence — there is nothing to fold (e.g. a synthesis with no
    ``supported_by``).
    """
    if not verdicts:
        return None
    return max(verdicts, key=lambda v: _ENTAILMENT_PRIORITY[v])


def derive_confidence(
    basis: ConfidenceBasis,
    kind: KindEnum,
    *,
    k_high: int = K_HIGH,
) -> ConfidenceLevel:
    """Derive `confidence` from a `confidence_basis` (E-04.1/.2/.3).

    First-match-wins ladder, verbatim from design.md §"Confidence derivation rule":

        contested  if contradiction_scan == confirmed
        low        if aggregate_entailment in {neutral, contradict} OR source_integrity == red
        high       if aggregate_entailment == support AND source_integrity == green
                      AND evidence_count >= k_high AND contradiction_scan == none_found
                      AND (kind != synthesis OR parent_confidence_floor == high)
        medium     otherwise

    Pure function of its arguments — no I/O, no globals beyond the injected `k_high` default.
    """
    if basis.contradiction_scan == ContradictionScan.confirmed:
        return ConfidenceLevel.contested

    if (
        basis.aggregate_entailment in (EntailmentVerdict.neutral, EntailmentVerdict.contradict)
        or basis.source_integrity == SourceIntegrity.red
    ):
        return ConfidenceLevel.low

    parent_floor_ok = (
        kind != KindEnum.synthesis
        or basis.parent_confidence_floor == ConfidenceLevel.high
    )
    if (
        basis.aggregate_entailment == EntailmentVerdict.support
        and basis.source_integrity == SourceIntegrity.green
        and basis.evidence_count >= k_high
        and basis.contradiction_scan == ContradictionScan.none_found
        and parent_floor_ok
    ):
        return ConfidenceLevel.high

    return ConfidenceLevel.medium


def check_confidence(finding: Finding) -> list[str]:
    """Validate that a finding's stored `confidence` is licensed by its `confidence_basis`.

    Returns a list of error strings (each prefixed with ``confidence_not_derivable``), empty if
    the finding is consistent. Scope: confidence derivation only — a finding with **no**
    `confidence_basis` produces no error here (absence is the S06 verified-eligibility gate's
    concern, not S02).

    "Derive, never self-report" is applied at two levels: when the finding carries
    `supported_by[].entailment` verdicts, `aggregate_entailment` is **recomputed** from them and
    a disagreeing stored basis value is itself flagged; the recomputed verdict then drives the
    derivation.
    """
    basis = finding.confidence_basis
    if basis is None:
        return []

    errors: list[str] = []

    verdicts = [
        sb.entailment.verdict for sb in finding.supported_by if sb.entailment is not None
    ]
    if verdicts:
        folded = fold_aggregate_entailment(verdicts)
        if (
            basis.aggregate_entailment is not None
            and basis.aggregate_entailment != folded
        ):
            errors.append(
                f"{CONFIDENCE_NOT_DERIVABLE}: stored aggregate_entailment "
                f"'{basis.aggregate_entailment.value}' != folded '{folded.value}' "
                f"for {finding.id}"
            )
        basis = basis.model_copy(update={"aggregate_entailment": folded})

    derived = derive_confidence(basis, finding.kind)
    if finding.confidence is not None and finding.confidence != derived:
        errors.append(
            f"{CONFIDENCE_NOT_DERIVABLE}: stored '{finding.confidence.value}' "
            f"!= derived '{derived.value}' for {finding.id}"
        )

    return errors
