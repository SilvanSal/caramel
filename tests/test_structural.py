"""Tests for caramel.structural — Tier-1 entailment/status structural validators (S03).

Covers:
  - E-01.3: supported_by[] entry missing entailment.verdict blocks `verified` eligibility
  - E-02.2: entailment verdict drives status (partial/neutral -> draft, contradict -> disputed)
  - E-01.2 / E-01.6 / E-01.9: canonical-named confirmations of S01-enforced Level-1 schema rules

TDD slice S03 — test names match eval-spec.md verbatim.
"""
from __future__ import annotations

import pytest
from pydantic import ValidationError

from caramel.model import Finding, StatusEnum
from caramel.structural import (
    check_non_vacuity,
    check_structural,
    infer_status,
    non_vacuity_review,
)


def _evidence(**overrides: object) -> Finding:
    """A minimal evidence finding; supported_by entry carries no entailment by default."""
    base: dict = {
        "id": "F-struct",
        "type": "finding",
        "kind": "evidence",
        "claim_role": "generative",
        "claim": "The Courant number must be <= 1 for explicit Euler stability.",
        "verifiable": True,
        "status": "draft",
        "namespace": "build",
        "created_at_graph": "2026-06-13",
        "supported_by": [{"id": "S-001", "locator": "§3.2"}],
    }
    base.update(overrides)
    return Finding(**base)


def _sb(verdict: str | None) -> dict:
    """A supported_by entry, optionally carrying an entailment verdict."""
    entry: dict = {"id": "S-001", "locator": "§3.2"}
    if verdict is not None:
        entry["entailment"] = {"verdict": verdict}
    return entry


# ---------------------------------------------------------------------------
# T1 — entailment-verdict presence blocks verified eligibility (E-01.3)
# ---------------------------------------------------------------------------


class TestEvidenceRequiresEntailmentVerdictForVerified:
    """E-01.3: a verified evidence finding needs entailment.verdict on every supported_by."""

    def test_evidence_requires_entailment_verdict_for_verified(self) -> None:
        # verified evidence, a supported_by entry has no entailment -> blocked
        verified_missing = _evidence(status="verified", supported_by=[_sb(None)])
        errs = check_structural(verified_missing)
        assert any("missing_entailment_verdict" in e for e in errs)

        # same finding as draft -> not an error (draft may lack verdicts, just not eligible)
        draft_missing = _evidence(status="draft", supported_by=[_sb(None)])
        assert not any(
            "missing_entailment_verdict" in e for e in check_structural(draft_missing)
        )

        # verified evidence with verdicts on every entry -> no missing_entailment_verdict
        verified_ok = _evidence(status="verified", supported_by=[_sb("support")])
        assert not any(
            "missing_entailment_verdict" in e for e in check_structural(verified_ok)
        )


# ---------------------------------------------------------------------------
# T3 — entailment verdict drives status (E-02.2)
# ---------------------------------------------------------------------------


class TestEntailmentVerdictDrivesStatus:
    """E-02.2: partial/neutral -> draft; contradict -> disputed; all-support -> unchanged."""

    def test_entailment_verdict_drives_status(self) -> None:
        # contradict (any) -> disputed
        assert (
            infer_status(_evidence(status="verified", supported_by=[_sb("contradict")]))
            is StatusEnum.disputed
        )
        # partial -> draft
        assert (
            infer_status(_evidence(status="verified", supported_by=[_sb("partial")]))
            is StatusEnum.draft
        )
        # neutral -> draft
        assert (
            infer_status(_evidence(status="verified", supported_by=[_sb("neutral")]))
            is StatusEnum.draft
        )
        # contradict dominates a mixed set
        mixed = _evidence(
            status="verified", supported_by=[_sb("support"), _sb("neutral"), _sb("contradict")]
        )
        assert infer_status(mixed) is StatusEnum.disputed
        # all support -> status unchanged
        all_support = _evidence(
            status="verified", supported_by=[_sb("support"), _sb("support")]
        )
        assert infer_status(all_support) is StatusEnum.verified

        # declaring `verified` against a non-support entailment -> status_not_justified
        errs = check_structural(
            _evidence(status="verified", supported_by=[_sb("support"), _sb("neutral")])
        )
        assert any("status_not_justified" in e for e in errs)
        # a contradict verdict also blocks a `verified` claim
        errs_c = check_structural(_evidence(status="verified", supported_by=[_sb("contradict")]))
        assert any("status_not_justified" in e for e in errs_c)
        # a draft finding is never flagged for status over-claim
        assert not any(
            "status_not_justified" in e
            for e in check_structural(_evidence(status="draft", supported_by=[_sb("neutral")]))
        )


# ---------------------------------------------------------------------------
# T5 — canonical-named confirmations of S01-enforced Level-1 schema rules
#      (E-01.2, E-01.6, E-01.9). Behavior ships in model.py::_check_level1_rules;
#      these assert it under the eval-spec's official test names.
# ---------------------------------------------------------------------------


class TestEvidenceRequiresSupportedBy:
    """E-01.2: kind 'evidence' with empty supported_by[] fails (schema construction)."""

    def test_evidence_requires_supported_by(self) -> None:
        with pytest.raises(ValidationError):
            _evidence(kind="evidence", supported_by=[])


class TestUnverifiableCannotBeEvidence:
    """E-01.6: verifiable:false + kind:evidence fails; legal targets surfaced."""

    def test_unverifiable_cannot_be_evidence(self) -> None:
        with pytest.raises(ValidationError) as exc:
            _evidence(verifiable=False)
        msg = " ".join(e.get("msg", "") for e in exc.value.errors())
        assert any(t in msg for t in ("decision", "convention", "assumption"))


class TestAssumptionRequiresRiskAndNoEvidence:
    """E-01.9: type 'assumption' requires assumption_risk and empty supported_by[]."""

    def test_assumption_requires_risk_and_no_evidence(self) -> None:
        # missing assumption_risk -> fail
        with pytest.raises(ValidationError):
            Finding(
                id="F-asm",
                type="assumption",
                kind="assumption",
                claim_role="generative",
                claim="We assume the upstream feed is monotonic.",
                verifiable=False,
                status="draft",
                namespace="build",
                created_at_graph="2026-06-13",
            )
        # assumption with non-empty supported_by -> fail
        with pytest.raises(ValidationError):
            Finding(
                id="F-asm",
                type="assumption",
                kind="assumption",
                claim_role="generative",
                claim="We assume the upstream feed is monotonic.",
                verifiable=False,
                status="draft",
                namespace="build",
                created_at_graph="2026-06-13",
                assumption_risk="feed could be reordered",
                supported_by=[{"id": "S-001", "locator": "§3.2"}],
            )


# ---------------------------------------------------------------------------
# T1 (S06) — non-vacuity for invariant/constraint claims (E-01.7, E-01.11)
# ---------------------------------------------------------------------------


def _invariant(**overrides: object) -> Finding:
    base: dict = {
        "id": "F-inv",
        "type": "finding",
        "kind": "evidence",
        "claim_role": "invariant",
        "claim": "V2 plausibility bound: V2 < 50 L (adult).",
        "verifiable": True,
        "status": "draft",
        "namespace": "build",
        "created_at_graph": "2026-06-13",
        "supported_by": [{"id": "S-001", "locator": "p1", "entailment": {"verdict": "support"}}],
    }
    base.update(overrides)
    return Finding(**base)


class TestInvariantRequiresNonVacuityOrRationale:
    """E-01.7: invariant/constraint without non_vacuity_check or rationale is not eligible."""

    def test_invariant_requires_non_vacuity_or_rationale(self) -> None:
        # neither present -> error
        errs = check_non_vacuity(_invariant())
        assert any("invariant_non_vacuity_missing" in e for e in errs)
        # a non_vacuity_check with a result -> satisfied
        ok = _invariant(non_vacuity_check={"result": "fails on V2=149 L mutant"})
        assert check_non_vacuity(ok) == []
        # a generative claim is exempt
        gen = _invariant(claim_role="generative")
        assert check_non_vacuity(gen) == []
        # a constraint claim is also covered
        constraint = _invariant(claim_role="constraint")
        assert any("invariant_non_vacuity_missing" in e for e in check_non_vacuity(constraint))


class TestRationaleOnlyNonVacuityIsReviewRequired:
    """E-01.11: rationale-only invariant passes validation but is review_required."""

    def test_rationale_only_non_vacuity_is_review_required(self) -> None:
        rationale_only = _invariant(non_vacuity_rationale="No mutant runner for this PK model yet.")
        # not a hard error
        assert check_non_vacuity(rationale_only) == []
        # but surfaced as review_required (not counted as mechanical non-vacuity)
        warns = non_vacuity_review(rationale_only)
        assert any("review_required" in w for w in warns)
        # a mechanically-checked invariant produces no review_required
        checked = _invariant(non_vacuity_check={"result": "fails on mutant"})
        assert non_vacuity_review(checked) == []
        # blank/whitespace rationale does not count as a rationale (still an error, no review note)
        blank = _invariant(non_vacuity_rationale="   ")
        assert any("invariant_non_vacuity_missing" in e for e in check_non_vacuity(blank))
        assert non_vacuity_review(blank) == []
