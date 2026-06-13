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

from caramel.config import K_HIGH
from caramel.confidence import derive_confidence, fold_aggregate_entailment
from caramel.model import ConfidenceBasis, ConfidenceLevel
from caramel.model import ContradictionScan as CS
from caramel.model import EntailmentVerdict as EV
from caramel.model import KindEnum
from caramel.model import SourceIntegrity as SI


def _basis(
    *,
    aggregate: EV | None = EV.support,
    integrity: SI = SI.green,
    count: int = K_HIGH,
    scan: CS = CS.none_found,
    parent_floor: ConfidenceLevel | None = None,
) -> ConfidenceBasis:
    """Build a ConfidenceBasis whose default values satisfy the full `high` gate."""
    return ConfidenceBasis(
        aggregate_entailment=aggregate,
        source_integrity=integrity,
        evidence_count=count,
        contradiction_scan=scan,
        parent_confidence_floor=parent_floor,
    )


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


# ---------------------------------------------------------------------------
# T3 — derivation rule, K_high gate, abstention (E-04.1, E-04.2, E-04.3)
# ---------------------------------------------------------------------------


class TestConfidenceDerivationRule:
    """E-04.1: confidence is a pure function of confidence_basis per the documented ladder."""

    def test_confidence_derivation_rule(self) -> None:
        # contested dominates — a confirmed contradiction outranks support/green/count
        assert (
            derive_confidence(_basis(scan=CS.confirmed), KindEnum.evidence)
            is ConfidenceLevel.contested
        )
        # low floor — neutral or contradict aggregate, or red integrity
        assert (
            derive_confidence(_basis(aggregate=EV.neutral), KindEnum.evidence)
            is ConfidenceLevel.low
        )
        assert (
            derive_confidence(_basis(aggregate=EV.contradict), KindEnum.evidence)
            is ConfidenceLevel.low
        )
        assert (
            derive_confidence(_basis(integrity=SI.red), KindEnum.evidence)
            is ConfidenceLevel.low
        )
        # high gate fully satisfied
        assert (
            derive_confidence(_basis(), KindEnum.evidence) is ConfidenceLevel.high
        )
        # single-source support -> medium, not high
        assert (
            derive_confidence(_basis(count=1), KindEnum.evidence)
            is ConfidenceLevel.medium
        )
        # partial aggregate -> medium catch-all
        assert (
            derive_confidence(_basis(aggregate=EV.partial), KindEnum.evidence)
            is ConfidenceLevel.medium
        )

    def test_synthesis_requires_high_parent_floor_for_high(self) -> None:
        # synthesis with otherwise-high basis but parent_floor != high -> medium
        assert (
            derive_confidence(_basis(parent_floor=ConfidenceLevel.medium), KindEnum.synthesis)
            is ConfidenceLevel.medium
        )
        assert (
            derive_confidence(_basis(parent_floor=ConfidenceLevel.high), KindEnum.synthesis)
            is ConfidenceLevel.high
        )


class TestHighConfidenceGate:
    """E-04.2: high requires evidence_count >= K_high AND support AND none_found."""

    def test_high_confidence_requires_evidence_count_and_support(self) -> None:
        # one short of K_high -> medium
        assert (
            derive_confidence(_basis(count=K_HIGH - 1), KindEnum.evidence)
            is ConfidenceLevel.medium
        )
        # exactly K_high -> high
        assert derive_confidence(_basis(count=K_HIGH), KindEnum.evidence) is ConfidenceLevel.high
        # support requirement: partial aggregate downgrades to medium
        assert (
            derive_confidence(_basis(aggregate=EV.partial), KindEnum.evidence)
            is ConfidenceLevel.medium
        )
        # none_found requirement: a draft contradiction scan downgrades to medium
        assert (
            derive_confidence(_basis(scan=CS.draft), KindEnum.evidence)
            is ConfidenceLevel.medium
        )


class TestNeutralEntailmentAbstains:
    """E-04.3: neutral aggregate abstains — never fabricates medium/high."""

    def test_neutral_entailment_abstains(self) -> None:
        # neutral with a generous evidence_count must still abstain to the low floor
        derived = derive_confidence(
            _basis(aggregate=EV.neutral, count=K_HIGH + 5), KindEnum.evidence
        )
        assert derived is ConfidenceLevel.low
        assert derived not in (ConfidenceLevel.medium, ConfidenceLevel.high)
