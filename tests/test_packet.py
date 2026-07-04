"""Tests for P3-S04 — packet renderer promotion + gap-spec emission.

Covers E-09.1 … E-09.7 from specs/knowledge-core/slices/P3-S04/step-spec.md.
"""
from __future__ import annotations

import json

import pytest

from caramel.model import (
    BindingKind,
    CoverageEnum,
    Finding,
    ProcedureStep,
    SliceBinding,
    SliceManifest,
)
from caramel.packet import (
    FLAT_PREAMBLE,
    INCOMPLETE_OBLIGATION,
    gap_spec,
    render_gap_spec,
    render_packet,
)
from caramel.route import build_corpus_graph, route


def _f(fid: str, *, claim_role: str = "generative", **kw) -> Finding:
    return Finding(
        id=fid,
        type="finding",
        kind=kw.pop("kind", "convention"),
        claim_role=claim_role,
        claim=f"claim for {fid}",
        verifiable=True,
        status=kw.pop("status", "verified"),
        namespace="build",
        created_at_graph="2026-07-04",
        **kw,
    )


def _evidence(fid: str, locator: str, **kw) -> Finding:
    return _f(
        fid,
        kind="evidence",
        supported_by=[{"id": "S-001", "locator": locator, "entailment": {"verdict": "support"}}],
        **kw,
    )


def _corpus(*findings: Finding) -> dict[str, Finding]:
    return {f.id: f for f in findings}


def _routed(corpus, manifest):
    return route(build_corpus_graph(corpus), manifest)


ADJUDICATED = SliceManifest(
    slice="t-slice",
    seeds=["F-right", "F-nearmiss"],
    bindings=[
        SliceBinding(id="F-right", binding=BindingKind.applies, reason="scope matches"),
        SliceBinding(id="F-nearmiss", binding=BindingKind.adjacent, reason="wrong quantity"),
    ],
    coverage=CoverageEnum.incomplete,
    coverage_note="no claim states the combination rule",
)

CORPUS = _corpus(_evidence("F-right", "p5"), _evidence("F-nearmiss", "p6"))


# --- E-09.1 / E-09.2: format follows binding_status ---------------------------


def test_adjudicated_packet_sections_match_route():
    result = _routed(CORPUS, ADJUDICATED)
    text = render_packet(CORPUS, ADJUDICATED, result)
    assert "## CLAIMS THAT BIND TO THIS TASK" in text
    assert "## ADJACENT - verified but adjudicated OUT OF SCOPE" in text
    assert "## COVERAGE VERDICT: incomplete" in text
    assert "binding reason: scope matches" in text
    assert "quarantine reason: wrong quantity" in text
    bind_section = text.split("## ADJACENT")[0]
    assert "F-right" in bind_section and "F-nearmiss" not in bind_section


def test_flat_packet_without_bindings():
    manifest = SliceManifest(slice="t-slice", seeds=["F-right", "F-nearmiss"])
    result = _routed(CORPUS, manifest)
    text = render_packet(CORPUS, manifest, result)
    assert text.startswith("# t-slice - routed atomic findings (cite-or-flag packet)")
    assert FLAT_PREAMBLE in text
    assert "## Verified domain claims for this slice" in text
    assert "ADJACENT" not in text and "COVERAGE" not in text


# --- E-09.3: the validated obligation wording ---------------------------------


def test_obligation_present_iff_incomplete():
    result = _routed(CORPUS, ADJUDICATED)
    assert INCOMPLETE_OBLIGATION in render_packet(CORPUS, ADJUDICATED, result)

    complete = ADJUDICATED.model_copy(
        update={"coverage": CoverageEnum.complete, "coverage_note": "recipe pins it"}
    )
    text = render_packet(CORPUS, complete, _routed(CORPUS, complete))
    assert INCOMPLETE_OBLIGATION not in text
    assert "## COVERAGE VERDICT: complete" in text
    assert "recipe pins it" in text


# --- E-09.4: procedure steps + id styles ---------------------------------------


PROC_CORPUS = _corpus(
    _evidence("F-reduced", "p5"),
    _evidence("F-combine", "p3"),
    _f(
        "F-proc",
        kind="synthesis",
        claim_role="procedure",
        derived_from=["F-reduced", "F-combine"],
        steps=[
            ProcedureStep(order=1, text="reduce per band", cites=["F-reduced"]),
            ProcedureStep(order=2, text="sum 3/2 powers", cites=["F-combine"]),
        ],
    ),
)
PROC_MANIFEST = SliceManifest(slice="t-proc", seeds=["F-proc"])


def test_procedure_steps_rendered_in_order():
    text = render_packet(PROC_CORPUS, PROC_MANIFEST, _routed(PROC_CORPUS, PROC_MANIFEST))
    s1, s2 = text.index("step 1: reduce per band"), text.index("step 2: sum 3/2 powers")
    assert s1 < s2


def test_id_styles():
    result = _routed(PROC_CORPUS, PROC_MANIFEST)
    with_ids = render_packet(PROC_CORPUS, PROC_MANIFEST, result, id_style="finding")
    assert "(cite: F-proc; source: derived from S-001#p5, S-001#p3)" in with_ids
    assert "(step cite: F-reduced)" in with_ids

    locator_only = render_packet(PROC_CORPUS, PROC_MANIFEST, result, id_style="locator")
    # no citation marker carries a finding id (claim text itself is the author's concern)
    assert "(cite: F-" not in locator_only and "(step cite: F-" not in locator_only
    assert "(cite: derived from S-001#p5, S-001#p3)" in locator_only
    assert "(step cite: S-001#p5)" in locator_only

    with pytest.raises(ValueError, match="id_style"):
        render_packet(PROC_CORPUS, PROC_MANIFEST, result, id_style="bogus")


# --- E-09.5: gap spec ------------------------------------------------------------


def test_gap_spec_incomplete_carries_question():
    spec = gap_spec(ADJUDICATED, _routed(CORPUS, ADJUDICATED))
    assert spec["coverage"] == "incomplete"
    assert spec["bound"] == ["F-right"]
    assert spec["adjacent"] == [{"id": "F-nearmiss", "reason": "wrong quantity"}]
    (gap,) = spec["gaps"]
    assert gap["kind"] == "missing_knowledge"
    assert gap["question"] == "no claim states the combination rule"
    assert gap["resolution_options"] == ["targeted_reread", "ask_expert", "external_research"]


def test_gap_spec_complete_and_unassessed():
    complete = ADJUDICATED.model_copy(update={"coverage": CoverageEnum.complete})
    assert gap_spec(complete, _routed(CORPUS, complete))["gaps"] == []

    flat = SliceManifest(slice="t", seeds=["F-right"])
    (gap,) = gap_spec(flat, _routed(CORPUS, flat))["gaps"]
    assert gap["kind"] == "coverage_unassessed"
    assert gap["resolution_options"] == ["adjudicate_bindings"]


# --- E-09.6: determinism ----------------------------------------------------------


def test_packet_and_gap_spec_deterministic():
    result = _routed(CORPUS, ADJUDICATED)
    assert render_packet(CORPUS, ADJUDICATED, result) == render_packet(CORPUS, ADJUDICATED, result)
    j1, j2 = render_gap_spec(ADJUDICATED, result), render_gap_spec(ADJUDICATED, result)
    assert j1 == j2
    assert j1.endswith("\n")
    json.loads(j1)  # valid JSON
