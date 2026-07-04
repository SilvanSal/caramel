"""Tests for P3-S03 — slice bindings (scope quarantine), coverage honesty, procedure claims.

Covers E-08.1 … E-08.7 from specs/knowledge-core/slices/P3-S03/step-spec.md.
"""
from __future__ import annotations

import pytest
from pydantic import ValidationError

from caramel.citegate import check_cite_or_flag
from caramel.model import (
    BindingKind,
    CoverageEnum,
    Finding,
    ProcedureStep,
    SliceBinding,
    SliceManifest,
)
from caramel.route import RouteResult, build_corpus_graph, route


def _f(fid: str, *, status: str = "verified", claim_role: str = "invariant", **kw) -> Finding:
    return Finding(
        id=fid,
        type="finding",
        kind=kw.pop("kind", "convention"),
        claim_role=claim_role,
        claim=f"claim for {fid}",
        verifiable=True,
        status=status,
        namespace="build",
        created_at_graph="2026-07-04",
        **kw,
    )


def _manifest(seeds, bindings=(), coverage=CoverageEnum.unassessed):
    return SliceManifest(slice="t", seeds=list(seeds), bindings=list(bindings), coverage=coverage)


def _corpus(*findings: Finding) -> dict[str, Finding]:
    return {f.id: f for f in findings}


# --- E-08.1 / E-08.2: routing quarantine ------------------------------------


def test_route_quarantines_adjacent_binding():
    corpus = _corpus(
        _f("F-right", claim_role="generative"),
        _f("F-nearmiss", claim_role="generative"),
    )
    manifest = _manifest(
        ["F-right", "F-nearmiss"],
        bindings=[
            SliceBinding(id="F-right", binding=BindingKind.applies, reason="scope matches task"),
            SliceBinding(id="F-nearmiss", binding=BindingKind.adjacent, reason="true in own scope, wrong for slice"),
        ],
    )
    result = route(build_corpus_graph(corpus), manifest)
    assert result.adjacent == ["F-nearmiss"]
    assert result.generative == ["F-right"]
    assert "F-nearmiss" not in result.generative + result.invariant
    assert result.binding_status == "bound"


def test_route_without_bindings_unchanged():
    corpus = _corpus(
        _f("F-gen", claim_role="generative"),
        _f("F-inv", claim_role="invariant"),
        _f("F-draft", status="draft", claim_role="generative"),
    )
    result = route(build_corpus_graph(corpus), _manifest(["F-gen", "F-inv", "F-draft"]))
    assert result == RouteResult(
        generative=["F-gen"],
        invariant=["F-inv"],
        flagged=["F-draft"],
        adjacent=[],
        binding_status="unadjudicated",
        coverage="unassessed",
        coverage_note=None,
    )


def test_dirty_wins_over_adjacent_for_reporting():
    corpus = _corpus(_f("F-x", claim_role="generative"))
    manifest = _manifest(
        ["F-x"],
        bindings=[SliceBinding(id="F-x", binding=BindingKind.adjacent, reason="r")],
    )
    result = route(build_corpus_graph(corpus), manifest, dirty={"F-x"})
    assert result.flagged == ["F-x"]
    assert result.adjacent == []


# --- E-08.3 / E-08.4: citegate ------------------------------------------------


def _implemented(fid: str, relation: str = "implements", **kw) -> Finding:
    return _f(
        fid,
        implemented_by=[{"path": "src/x.py", "symbol": "compute", "relation": relation}],
        **kw,
    )


SYM = [("src/x.py", "compute")]


def test_citegate_blocks_out_of_scope_citation():
    findings = _corpus(_implemented("F-nearmiss"))
    result = check_cite_or_flag(SYM, findings, dirty=set(), adjacent={"F-nearmiss"})
    assert not result.passed
    assert result.out_of_scope == ["src/x.py::compute"]
    assert result.symbols[0]["status"] == "out_of_scope"


def test_citegate_out_of_scope_blocks_even_with_other_valid_citation():
    findings = _corpus(_implemented("F-good"), _implemented("F-nearmiss"))
    result = check_cite_or_flag(SYM, findings, dirty=set(), adjacent={"F-nearmiss"})
    assert not result.passed
    assert result.out_of_scope == ["src/x.py::compute"]


def test_citegate_coverage_incomplete_requires_assumption():
    findings = _corpus(_implemented("F-good"))
    result = check_cite_or_flag(SYM, findings, dirty=set(), coverage="incomplete")
    assert not result.passed
    assert result.coverage_assumption_missing == ["src/x.py::compute"]

    # cited + assumption flag -> passes (visible assumption satisfies coverage honesty)
    findings2 = _corpus(
        _implemented("F-good"),
        _implemented("F-assume", relation="assumes"),
    )
    result2 = check_cite_or_flag(SYM, findings2, dirty=set(), coverage="incomplete")
    assert result2.passed
    assert result2.symbols[0]["status"] == "cited"


def test_citegate_unassessed_coverage_unchanged():
    findings = _corpus(_implemented("F-good"))
    result = check_cite_or_flag(SYM, findings, dirty=set())
    assert result.passed
    assert result.cited == ["src/x.py::compute"]


# --- E-08.5 / E-08.6: procedure claims ----------------------------------------


def test_procedure_claim_requires_steps():
    with pytest.raises(ValidationError, match="non-empty steps"):
        _f("F-proc", claim_role="procedure")
    with pytest.raises(ValidationError, match="ascending"):
        _f(
            "F-proc",
            claim_role="procedure",
            steps=[
                ProcedureStep(order=2, text="b"),
                ProcedureStep(order=1, text="a"),
            ],
        )
    with pytest.raises(ValidationError, match="only legal on claim_role 'procedure'"):
        _f("F-inv", claim_role="invariant", steps=[ProcedureStep(order=1, text="a")])


def test_procedure_steps_join_closure():
    proc = _f(
        "F-proc",
        claim_role="procedure",
        steps=[
            ProcedureStep(order=1, text="reduce per band", cites=["F-reduced"]),
            ProcedureStep(order=2, text="sum 3/2 powers", cites=["F-combine"]),
        ],
    )
    corpus = _corpus(proc, _f("F-reduced"), _f("F-combine"))
    result = route(build_corpus_graph(corpus), _manifest(["F-proc"]))
    assert result.generative == ["F-proc"]  # procedures route generative
    assert result.invariant == ["F-combine", "F-reduced"]  # pulled in via step_cites


# --- E-08.7: determinism --------------------------------------------------------


def test_new_outputs_sorted_and_deterministic():
    corpus = _corpus(
        _f("F-b", claim_role="generative"),
        _f("F-a", claim_role="generative"),
        _f("F-d", claim_role="generative"),
        _f("F-c", claim_role="generative"),
    )
    manifest = _manifest(
        ["F-d", "F-b", "F-c", "F-a"],
        bindings=[
            SliceBinding(id="F-d", binding=BindingKind.adjacent, reason="r"),
            SliceBinding(id="F-b", binding=BindingKind.adjacent, reason="r"),
        ],
    )
    r1 = route(build_corpus_graph(corpus), manifest)
    r2 = route(build_corpus_graph(corpus), manifest)
    assert r1 == r2
    assert r1.adjacent == ["F-b", "F-d"]
    assert r1.generative == ["F-a", "F-c"]
