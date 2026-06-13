"""Tests for caramel.atomicity — Tier-1 conjunction heuristic (S04).

Covers E-01.5: a bare conjunction / multi-predicate claim is flagged `split-required`.
The heuristic is deliberately conservative — see specs/knowledge-core/slices/04/knowledge.md.

TDD slice S04 — test name matches eval-spec.md verbatim.
"""
from __future__ import annotations

from caramel.atomicity import check_atomicity, is_atomic
from caramel.model import Finding

G03_CLAIM = "the critical temperature is kT_c/J ≈ 2.269 and the magnetization exponent β = 1/8"


def _finding(claim: str) -> Finding:
    return Finding(
        id="F-atom",
        type="finding",
        kind="evidence",
        claim_role="invariant",
        claim=claim,
        verifiable=True,
        status="draft",
        namespace="build",
        created_at_graph="2026-06-13",
        supported_by=[{"id": "S-001", "locator": "§1", "entailment": {"verdict": "support"}}],
    )


class TestAtomicityRejectsConjunctionClaim:
    """E-01.5: bare top-level conjunction of two predicates -> not atomic; qualifiers pass."""

    def test_atomicity_rejects_conjunction_claim(self) -> None:
        # non-atomic: two independent predicates joined by a top-level `and`
        assert is_atomic("x = 1 and y = 2") is False
        assert is_atomic(G03_CLAIM) is False
        # also a semicolon-joined pair of predicates
        assert is_atomic("kT_c/J = 2.269; beta = 1/8") is False

        # atomic: single predicate
        assert is_atomic("The Courant number must be <= 1 for explicit Euler stability.") is True
        # atomic: second quantity is a qualifier, not a top-level conjunction
        assert is_atomic("kT_c/J = 2.269 with β = 1/8 as a consequence") is True
        # atomic: `and` joins a noun list, only one side carries an operator
        assert (
            is_atomic("The Courant number must be <= 1 for explicit Euler and leapfrog schemes.")
            is True
        )
        # atomic: `and` substring inside a word must not trigger a split
        assert is_atomic("The standard deviation is <= 0.5 sigma.") is True

        # check_atomicity surfaces the split-required code on the finding path
        assert any("split-required" in e for e in check_atomicity(_finding(G03_CLAIM)))
        assert (
            check_atomicity(_finding("The Courant number must be <= 1 for stability.")) == []
        )
