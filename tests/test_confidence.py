"""Tests for caramel.confidence — deterministic confidence derivation (S02).

Covers:
  - E-04.4: aggregate_entailment deterministic fold (contradict > neutral > partial > support)
  - E-04.1: confidence is a pure function of confidence_basis per the documented rule
  - E-04.2: high requires evidence_count >= K_high AND support AND none_found
  - E-04.3: neutral aggregate abstains (no fabricated medium/high)

TDD slice S02 — test names match eval-spec.md / step-spec.md verbatim.
"""
from __future__ import annotations

import random

from caramel.confidence import fold_aggregate_entailment
from caramel.model import EntailmentVerdict as EV


# ---------------------------------------------------------------------------
# T1 — aggregate_entailment deterministic fold (E-04.4)
# ---------------------------------------------------------------------------


class TestAggregateEntailmentFold:
    """E-04.4: fold over supported_by[].entailment verdicts, priority
    contradict > neutral > partial > support; order-independent; empty → None."""

    def test_aggregate_entailment_folds_supported_by_verdicts(self) -> None:
        assert fold_aggregate_entailment([EV.support, EV.support]) is EV.support
        assert fold_aggregate_entailment([EV.support, EV.partial]) is EV.partial
        assert fold_aggregate_entailment([EV.partial, EV.neutral]) is EV.neutral
        assert fold_aggregate_entailment([EV.neutral, EV.contradict]) is EV.contradict
        # any contradict wins over everything else
        assert (
            fold_aggregate_entailment([EV.support, EV.partial, EV.neutral, EV.contradict])
            is EV.contradict
        )
        # no sources to fold
        assert fold_aggregate_entailment([]) is None

    def test_fold_is_order_independent(self) -> None:
        """Non-negotiable #3: identical multiset → identical verdict regardless of order."""
        verdicts = [EV.support, EV.partial, EV.neutral, EV.support, EV.partial]
        expected = fold_aggregate_entailment(verdicts)
        for _ in range(20):
            shuffled = verdicts[:]
            random.shuffle(shuffled)
            assert fold_aggregate_entailment(shuffled) is expected
        assert expected is EV.neutral
