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
