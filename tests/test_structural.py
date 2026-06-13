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
from caramel.structural import check_structural, infer_status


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
