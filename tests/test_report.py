"""P5-S08 — knowledge report (`caramel report`).

Eval E-P5-08.1 .. .7. The report is the audit-trail pillar as a deliverable: a deterministic,
user-readable per-slice transcription of which claim, evidence, source, reliability tier, scope,
override, and outstanding warning the slice's code rests on — no LLM, no synthesis.
"""
from __future__ import annotations

from pathlib import Path

from caramel.model import Finding, SliceManifest, Source
from caramel.propagate import load_sources
from caramel.report import render_report
from caramel.route import build_corpus_graph, route
from caramel.scope import TaskScope

FIXTURES = Path(__file__).parent / "fixtures"
RSOURCES = FIXTURES / "report_corpus" / "sources"

_VENDOR_HASH = "602dcf30a473e3c428b34cb8eb08792f84cff5e2e9d1902b54eaab1d2e8b8c96"
_FORUM_HASH = "cef4188734896970b61218bc5391964f96c93eede627e4fda1cdd07de4409d1a"


def _evidence(fid, source_id, locator, ghash, claim, **kw) -> Finding:
    return Finding(
        id=fid, type="finding", kind="evidence", claim_role=kw.pop("claim_role", "generative"),
        claim=claim, verifiable=True, status="verified", namespace="build",
        created_at_graph="2026-07-05", confidence="medium",
        supported_by=[{"id": source_id, "locator": locator, "excerpt_sha256": ghash,
                       "entailment": {"verdict": "support"}}],
        confidence_basis={"aggregate_entailment": "support", "source_integrity": "green",
                          "evidence_count": 1, "contradiction_scan": "none_found"},
        **kw,
    )


def _convention(fid, claim, **kw) -> Finding:
    return Finding(
        id=fid, type="finding", kind="convention", claim_role="generative", claim=claim,
        verifiable=True, status="verified", namespace="build", created_at_graph="2026-07-05", **kw,
    )


def _corpus() -> dict[str, Finding]:
    findings = [
        _evidence("F-strong", "S-rvendor", "p1", _VENDOR_HASH,
                  "Register FOO is at offset 0x0C.",
                  scope={"device_family": "SAM E70", "silicon_revisions": ["B"]}),
        _evidence("F-weak", "S-rforum", "p1", _FORUM_HASH,
                  "Register FOO must be written before enabling the peripheral."),
        _convention("F-selfcheck", "Names use snake_case.",
                    verification={"checked_by": "author", "independent": False}),
        _convention("F-old", "The legacy rule."),
        _convention("F-override", "The current rule.", supersedes="F-old"),
        _convention(
            "F-source-override",
            "The errata-defined register layout overrides the datasheet layout.",
            supersedes_source=[
                {
                    "id": "S-rvendor",
                    "locator": "p1462",
                    "note": "Errata supersedes the datasheet CAN bit-timing passage.",
                }
            ],
        ),
        _evidence("F-revA", "S-rvendor", "p1", _VENDOR_HASH,
                  "Register FOO is at offset 0x0C.",
                  scope={"device_family": "SAM E70", "silicon_revisions": ["A"]}),
    ]
    return {f.id: f for f in findings}


def _render(task_scope=None, gap_state=None, manifest=None) -> str:
    corpus = _corpus()
    sources = load_sources(RSOURCES)
    if manifest is None:
        manifest = SliceManifest(slice="t-report", seeds=list(corpus))
    result = route(build_corpus_graph(corpus), manifest, task_scope=task_scope)
    return render_report(corpus, sources, manifest, result, RSOURCES,
                         gap_state=gap_state, title="t-report")


# --- E-P5-08.1 claims with cites, scope, tier ---------------------------------


def test_report_lists_claims_with_cites_scope_and_tier() -> None:
    text = _render()
    assert "### F-strong — [generative] Register FOO is at offset 0x0C." in text
    assert "evidence: S-rvendor @ p1 — tier primary_vendor — hash present" in text
    assert "scope: device_family=SAM E70; silicon_revisions=['B']" in text


# --- E-P5-08.2 weak-source flag -----------------------------------------------


def test_report_surfaces_weak_source_flag() -> None:
    text = _render()
    weak_block = text.split("### F-weak")[1].split("###")[0]
    assert "tier community" in weak_block
    assert "review_required" in weak_block  # single uncorroborated source, plain-language warning


# --- E-P5-08.3 self-checked verification --------------------------------------


def test_report_shows_self_checked_verification_warning() -> None:
    text = _render()
    sc_block = text.split("### F-selfcheck")[1].split("###")[0]
    assert "Verification: checked_by=author; independent=false" in sc_block
    assert "verification_self_checked_only" in sc_block


def test_report_renders_source_overrides_in_claim_block() -> None:
    text = _render()
    block = text.split("### F-source-override")[1].split("###")[0]
    assert "Overrides source:" in block
    assert "S-rvendor @ p1462" in block
    assert "Errata supersedes the datasheet CAN bit-timing passage." in block


def test_report_renders_manifest_coverage_note() -> None:
    corpus = _corpus()
    manifest = SliceManifest(
        slice="t-report",
        seeds=list(corpus),
        bindings=[{"id": "F-source-override", "binding": "applies", "reason": "fixture"}],
        coverage="incomplete",
        coverage_note="rev-A MCAN_FBTP internal bit-field positions remain unknown",
    )

    text = _render(manifest=manifest)

    assert "## Manifest coverage" in text
    assert "Coverage: **incomplete**" in text
    assert "rev-A MCAN_FBTP internal bit-field positions remain unknown" in text


# --- E-P5-08.4 overrides + scope-excluded -------------------------------------


def test_report_shows_overrides_and_scope_excluded() -> None:
    text = _render(task_scope=TaskScope(device_family="SAM E70", silicon_revision="B"))
    assert "## Overrides applied" in text
    assert "F-override supersedes F-old" in text
    assert "## Excluded by the task scope" in text
    excl = text.split("## Excluded by the task scope")[1]
    assert "F-revA" in excl and "silicon_revisions ['A']" in excl


# --- E-P5-08.5 gap resolution from loop state ---------------------------------


def test_report_shows_gap_resolution_from_loop_state() -> None:
    gap_state = {
        "termination": {"reason": "budget_exhausted", "iterations_run": 2},
        "unresolved_gaps": [
            {"kind": "missing_knowledge", "question": "what is the rev-A FBTP layout?"}
        ],
    }
    text = _render(gap_state=gap_state)
    assert "budget_exhausted" in text
    assert "what is the rev-A FBTP layout?" in text


def test_report_no_gap_state_notes_absence() -> None:
    assert "no gap-loop state supplied" in _render()


# --- E-P5-08.6 determinism ----------------------------------------------------


def test_report_deterministic() -> None:
    ts = TaskScope(device_family="SAM E70", silicon_revision="B")
    gs = {"termination": {"reason": "fixpoint", "iterations_run": 2}, "unresolved_gaps": []}
    assert _render(task_scope=ts, gap_state=gs) == _render(task_scope=ts, gap_state=gs)


def test_report_deterministic_after_s10_fields() -> None:
    corpus = _corpus()
    manifest = SliceManifest(
        slice="t-report",
        seeds=list(corpus),
        bindings=[{"id": "F-source-override", "binding": "applies", "reason": "fixture"}],
        coverage="incomplete",
        coverage_note="rev-A MCAN_FBTP internal bit-field positions remain unknown",
    )
    assert _render(manifest=manifest) == _render(manifest=manifest)


# --- E-P5-08.7 CLI round-trip -------------------------------------------------


def test_cli_report_round_trip(tmp_path: Path) -> None:
    from typer.testing import CliRunner

    from caramel.cli import app

    findings = tmp_path / "findings"
    findings.mkdir()
    for fid, f in _corpus().items():
        import frontmatter

        post = frontmatter.Post("report fixture", **f.model_dump(exclude_none=True, mode="json"))
        (findings / f"{fid}.md").write_text(frontmatter.dumps(post), encoding="utf-8")
    slice_md = tmp_path / "slice.md"
    slice_md.write_text(
        "---\nslice: t-report\nseeds:\n" + "".join(f"  - {fid}\n" for fid in _corpus()) + "---\n",
        encoding="utf-8",
    )
    out = tmp_path / "report.md"
    res = CliRunner().invoke(
        app,
        ["report", "--slice", str(slice_md), "--findings-dir", str(findings),
         "--sources-dir", str(RSOURCES), "--out", str(out)],
    )
    assert res.exit_code == 0, res.output
    assert b"\r" not in out.read_bytes()  # LF-pinned
    assert "# Knowledge report — t-report" in out.read_text(encoding="utf-8")
