"""Tests for caramel.gate — the verified-eligibility checklist gate (S06).

Covers E-02.1 (the 7-item checklist) and E-02.3 (failing items computed, not prompted).
The gate composes the existing deterministic Tier-1 checks; no LLM, no network.
"""
from __future__ import annotations

from pathlib import Path

from caramel.gate import GateResult, verify_eligibility
from caramel.model import Finding

SOURCES = Path(__file__).parent / "fixtures" / "sources"
ONSAGER_HASH = "33af1b61681fee99bf282d11b0c5feec3a43d17568b1f18f06df3f98893eab61"


def _clean_evidence(**overrides: object) -> Finding:
    """A finding that satisfies every checklist item (verified-eligible)."""
    base: dict = {
        "id": "F-clean",
        "type": "finding",
        "kind": "evidence",
        "claim_role": "invariant",
        "claim": "Ising critical temperature kT_c/J = 2/ln(1+sqrt(2)).",
        "verifiable": True,
        "status": "draft",
        "namespace": "build",
        "created_at_graph": "2026-06-13",
        "supported_by": [
            {
                "id": "S-onsager",
                "locator": "p1",
                "excerpt_sha256": ONSAGER_HASH,
                "entailment": {"verdict": "support"},
            }
        ],
        "confidence": "medium",
        "confidence_basis": {
            "aggregate_entailment": "support",
            "source_integrity": "green",
            "evidence_count": 1,
            "contradiction_scan": "none_found",
        },
        "non_vacuity_check": {"result": "bound fails on a V2=149 L mutant"},
    }
    base.update(overrides)
    return Finding(**base)


class TestVerifiedEligibilityFullChecklist:
    """E-02.1: eligible iff atomic ∧ verifiable ∧ all-support ∧ basis ∧ no-contradiction ∧
    (synthesis⇒derivation) ∧ confidence-matches-derived."""

    def test_verified_eligibility_full_checklist(self) -> None:
        result = verify_eligibility(_clean_evidence(), SOURCES)
        assert isinstance(result, GateResult)
        assert result.eligible is True
        assert result.failing_items == []

    def test_each_flipped_input_surfaces_its_item(self) -> None:
        # not verifiable (use a non-evidence kind so the schema allows verifiable: false)
        not_verifiable = _clean_evidence(
            kind="convention", verifiable=False, supported_by=[], claim_role="generative"
        )
        assert "not_verifiable" in verify_eligibility(not_verifiable, SOURCES).failing_items

        # entailment not all support (neutral verdict)
        neutral = _clean_evidence(
            supported_by=[
                {
                    "id": "S-onsager",
                    "locator": "p1",
                    "excerpt_sha256": ONSAGER_HASH,
                    "entailment": {"verdict": "neutral"},
                }
            ]
        )
        assert "entailment_not_all_support" in verify_eligibility(neutral, SOURCES).failing_items

        # confidence basis missing
        no_basis = _clean_evidence(confidence_basis=None, confidence=None)
        assert "confidence_basis_missing" in verify_eligibility(no_basis, SOURCES).failing_items

        # confirmed contradiction via contradicts edge
        contradicted = _clean_evidence(
            contradicts=[{"id": "F-other", "status": "confirmed"}]
        )
        assert "confirmed_contradiction" in verify_eligibility(contradicted, SOURCES).failing_items

        # synthesis without derivation support
        synthesis = _clean_evidence(
            kind="synthesis",
            derived_from=["F-a", "F-b"],
            supported_by=[],
            confidence_basis={
                "aggregate_entailment": "support",
                "source_integrity": "green",
                "evidence_count": 2,
                "contradiction_scan": "none_found",
                "parent_confidence_floor": "high",
            },
            confidence="medium",
        )
        assert (
            "synthesis_derivation_unsupported"
            in verify_eligibility(synthesis, SOURCES).failing_items
        )


class TestGateVerifyReturnsFailingItems:
    """E-02.3: the gate returns a machine-readable list of failing items, computed not prompted."""

    def test_gate_verify_returns_failing_items(self) -> None:
        # a finding failing several items at once
        bad = _clean_evidence(
            verifiable=True,
            confidence_basis=None,
            confidence=None,
            contradicts=[{"id": "F-x", "status": "confirmed"}],
        )
        result = verify_eligibility(bad, SOURCES)
        assert result.eligible is False
        assert "confidence_basis_missing" in result.failing_items
        assert "confirmed_contradiction" in result.failing_items
        # deterministic: identical input -> identical ordered output
        assert verify_eligibility(bad, SOURCES).failing_items == result.failing_items

    def test_non_atomic_finding_is_ineligible_and_structurally_invalid(self) -> None:
        non_atomic = _clean_evidence(
            claim="kT_c/J = 2.269 and the exponent beta = 1/8.",
        )
        result = verify_eligibility(non_atomic, SOURCES)
        assert result.eligible is False
        assert "not_atomic" in result.failing_items
        assert "structurally_invalid" in result.failing_items
