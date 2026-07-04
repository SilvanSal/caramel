"""Tests for P3-S04 — packet renderer promotion + gap-spec emission.

Covers E-09.1 … E-09.7 from specs/knowledge-core/slices/P3-S04/step-spec.md.
"""
from __future__ import annotations

import json

import pytest
from pydantic import ValidationError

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


# --- review fixes: manifest Level-1 coverage rules ------------------------------


def test_manifest_coverage_requires_bindings():
    with pytest.raises(ValidationError, match="requires a binding adjudication"):
        SliceManifest(slice="t", seeds=["F-right"], coverage=CoverageEnum.incomplete,
                      coverage_note="missing rule")
    with pytest.raises(ValidationError, match="requires a binding adjudication"):
        SliceManifest(slice="t", seeds=["F-right"], coverage=CoverageEnum.complete)


def test_manifest_incomplete_requires_note():
    with pytest.raises(ValidationError, match="requires a coverage_note"):
        SliceManifest(
            slice="t",
            seeds=["F-right"],
            bindings=[SliceBinding(id="F-right", binding=BindingKind.applies, reason="r")],
            coverage=CoverageEnum.incomplete,
        )


# --- review fixes: flagged never dropped, unassessed note ------------------------


def test_flagged_findings_render_withheld_section():
    corpus = _corpus(_evidence("F-right", "p5"), _evidence("F-dirty", "p7", status="draft"))
    flat = SliceManifest(slice="t", seeds=["F-right", "F-dirty"])
    text = render_packet(corpus, flat, _routed(corpus, flat))
    assert "## WITHHELD" in text and "- F-dirty" in text

    bound = SliceManifest(
        slice="t",
        seeds=["F-right", "F-dirty"],
        bindings=[SliceBinding(id="F-right", binding=BindingKind.applies, reason="r")],
    )
    text = render_packet(corpus, bound, _routed(corpus, bound))
    assert "## WITHHELD" in text and "- F-dirty" in text


def test_bound_unassessed_coverage_carries_instruction():
    bound = SliceManifest(
        slice="t",
        seeds=["F-right"],
        bindings=[SliceBinding(id="F-right", binding=BindingKind.applies, reason="r")],
    )
    text = render_packet(CORPUS, bound, _routed(CORPUS, bound))
    assert "## COVERAGE VERDICT: unassessed" in text
    assert "Coverage of this slice was NOT adjudicated" in text


# --- review fixes: locator flattening, cycle safety, unresolved step cites -------


def test_nested_derivation_flattens_locators():
    corpus = _corpus(
        _evidence("F-leaf", "p5"),
        _f("F-mid", kind="synthesis", derived_from=["F-leaf"]),
        _f("F-top", kind="synthesis", derived_from=["F-mid"]),
    )
    manifest = SliceManifest(slice="t", seeds=["F-top"])
    text = render_packet(corpus, manifest, _routed(corpus, manifest), id_style="locator")
    assert "(cite: derived from S-001#p5)" in text
    assert "derived from derived from" not in text


def test_derivation_cycle_does_not_crash():
    corpus = _corpus(
        _f("F-a", kind="synthesis", derived_from=["F-b"]),
        _f("F-b", kind="synthesis", derived_from=["F-a"]),
    )
    manifest = SliceManifest(slice="t", seeds=["F-a"])
    text = render_packet(corpus, manifest, _routed(corpus, manifest), id_style="locator")
    assert "(cite: (no source))" in text


def test_unresolved_step_cite_marked_not_dropped():
    corpus = _corpus(
        _f(
            "F-proc",
            kind="synthesis",
            claim_role="procedure",
            derived_from=["F-gone"],
            steps=[ProcedureStep(order=1, text="use the rule", cites=["F-gone"])],
        ),
    )
    manifest = SliceManifest(slice="t", seeds=["F-proc"])
    result = _routed(corpus, manifest)
    assert "(step cite: (unresolved))" in render_packet(corpus, manifest, result, id_style="locator")
    assert "(step cite: F-gone)" in render_packet(corpus, manifest, result, id_style="finding")


# --- E-09.7: CLI round-trip -------------------------------------------------------


def test_cli_packet_round_trip(tmp_path):
    from typer.testing import CliRunner

    from caramel.cli import app

    findings = tmp_path / "findings"
    findings.mkdir()
    (findings / "F-right.md").write_text(
        "---\nid: F-right\ntype: finding\nkind: convention\nclaim_role: generative\n"
        'claim: "the rule"\nverifiable: true\nstatus: verified\nnamespace: build\n'
        'created_at_graph: "2026-07-04"\n---\n',
        encoding="utf-8",
    )
    slice_md = tmp_path / "slice.md"
    slice_md.write_text("---\nslice: t\nseeds:\n  - F-right\n---\n", encoding="utf-8")
    out, gaps = tmp_path / "packet.md", tmp_path / "gaps.json"

    runner = CliRunner()
    res = runner.invoke(
        app,
        ["packet", "--slice", str(slice_md), "--findings-dir", str(findings),
         "--sources-dir", str(tmp_path / "nosrc"), "--out", str(out), "--gaps-out", str(gaps)],
    )
    assert res.exit_code == 0, res.output
    assert b"\r" not in out.read_bytes()  # LF-pinned across platforms
    assert "the rule" in out.read_text(encoding="utf-8")
    assert json.loads(gaps.read_text(encoding="utf-8"))["gaps"][0]["kind"] == "coverage_unassessed"

    # clean errors, not tracebacks
    assert runner.invoke(app, ["packet", "--slice", str(tmp_path / "nope.md")]).exit_code == 1
    assert (
        runner.invoke(
            app, ["packet", "--slice", str(slice_md), "--findings-dir", str(findings), "--ids", "locators"]
        ).exit_code
        == 1
    )
    assert (
        runner.invoke(
            app, ["packet", "--slice", str(slice_md), "--findings-dir", str(tmp_path / "empty")]
        ).exit_code
        == 1
    )
