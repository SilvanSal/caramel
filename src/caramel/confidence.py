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
    KindEnum,
    SourceIntegrity,
)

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
