"""Tests for the SciCode grounding gate (mechanical, no model in the loop)."""
from __future__ import annotations

import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import validate_grounding as vg  # noqa: E402


@dataclass
class FakeBundle:
    task_text: str = "compute f(r) = l(l+1)/r^2 - 2*energy - 2/r"
    spans: dict[str, str] = field(default_factory=lambda: {"S-001#p1": "the factor is 2"})

    @property
    def known_locators(self):
        return set(self.spans)

    def allowed_text(self):
        return self.task_text + "\n" + "\n".join(self.spans.values())


def _step(**kw):
    base = {"order": 1, "text": "", "citations": ["S-001#p1"]}
    base.update(kw)
    return base


def test_grounded_number_from_corpus_passes():
    r = {"steps": [_step(text="multiply by the factor 2")]}
    assert vg.validate_grounding(r, FakeBundle()) == []


def test_ungrounded_number_is_flagged():
    r = {"steps": [_step(text="multiply by the invented factor 7")]}
    errors = vg.validate_grounding(r, FakeBundle())
    assert any(e.startswith(vg.UNGROUNDED_NUMBER) for e in errors)


def test_trivial_zero_and_one_are_exempt():
    r = {"steps": [_step(text="return 0 outside support; normalize to 1")]}
    assert vg.validate_grounding(r, FakeBundle()) == []


def test_unknown_locator_is_flagged():
    r = {"steps": [_step(text="the factor 2", citations=["S-001#p9"])]}
    errors = vg.validate_grounding(r, FakeBundle())
    assert any(e.startswith(vg.UNKNOWN_CITATION) for e in errors)


def test_missing_citation_is_flagged():
    r = {"steps": [_step(text="the factor 2", citations=[])]}
    errors = vg.validate_grounding(r, FakeBundle())
    assert any(e.startswith(vg.MISSING_CITATION) for e in errors)


def test_derivation_grounds_a_computed_number():
    r = {"steps": [_step(text="use 8", derivations=[{"token": "8", "from": ["2"], "note": "2**3"}])]}
    assert vg.validate_grounding(r, FakeBundle()) == []


def test_assumption_grounds_an_unsourced_number():
    r = {"steps": [_step(text="assume medium index 5",
                         assumptions=[{"token": "5", "reason": "not stated in sources"}])]}
    assert vg.validate_grounding(r, FakeBundle()) == []


def test_claim_index_reference_is_structural_not_a_fact():
    # "Claim 7" is a reference to prompt scaffolding, not a domain number.
    r = {"steps": [_step(text="apply the rule from Claim 7 with factor 2")]}
    assert vg.validate_grounding(r, FakeBundle()) == []


def test_scan_rendered_catches_ungrounded_number_in_markdown():
    r = {"steps": [_step(text="the factor 2")]}
    md = "some prose with an invented constant 3.14159 not in corpus"
    errors = vg.scan_rendered(md, FakeBundle(), r)
    assert any(e.startswith(vg.UNGROUNDED_NUMBER) for e in errors)
