"""P5-S04 — ask_expert capture path.

Eval E-P5-04.1 .. .6. An answered gap becomes durable, routable knowledge whose provenance is the
expert's recorded words (an attestation Source), never bare model text; the gate — not the capture
command — decides whether it is verified.
"""
from __future__ import annotations

import socket
from pathlib import Path

import frontmatter

from caramel.askexpert import capture_answer
from caramel.excerpt import compute_excerpt_hash, extract_passage, normalize_passage
from caramel.gaploop import TERMINATION_FIXPOINT, run_gap_loop
from caramel.gate import verify_eligibility
from caramel.graph import build_graph
from caramel.model import ClaimRole, Finding, Source
from caramel.validate import validate

ANSWER = "The rev-A MCAN_FBTP register places DTSEG1 at bits 12 through 8."


def _dirs(tmp_path: Path) -> tuple[Path, Path]:
    return tmp_path / "findings", tmp_path / "sources"


def _load_finding(path: Path) -> Finding:
    return Finding(**dict(frontmatter.load(str(path)).metadata))


def _load_source(path: Path) -> Source:
    return Source(**dict(frontmatter.load(str(path)).metadata))


# --- E-P5-04.1 files written --------------------------------------------------


def test_capture_writes_attestation_source_and_claim(tmp_path: Path) -> None:
    findings, sources = _dirs(tmp_path)
    result = capture_answer(
        "fbtp-layout", ANSWER, by="J. Domain-Expert", at="2026-07-05",
        findings_dir=findings, sources_dir=sources,
    )
    assert result.source_path.exists() and result.claim_path.exists()
    source = _load_source(result.source_path)
    assert source.reliability is not None
    assert source.reliability.tier.value == "expert_attestation"
    assert source.human_checked is True

    finding = _load_finding(result.claim_path)
    assert finding.supported_by[0].id == result.source_id
    assert finding.supported_by[0].excerpt_sha256 == compute_excerpt_hash(ANSWER)


# --- E-P5-04.2 gate-eligible + validates --------------------------------------


def test_captured_claim_is_gate_eligible_and_validates(tmp_path: Path) -> None:
    findings, sources = _dirs(tmp_path)
    result = capture_answer(
        "fact-x", ANSWER, by="Expert", at="2026-07-05",
        findings_dir=findings, sources_dir=sources,
    )
    assert result.status == "verified"
    finding = _load_finding(result.claim_path)
    assert verify_eligibility(finding, sources).eligible is True
    assert validate(build_graph(finding), sources).ok is True
    # expert_attestation caps confidence at medium (S01) — not laundered to high.
    assert finding.confidence.value == "medium"


# --- E-P5-04.3 provenance is attestation, not model text ----------------------


def test_captured_claim_provenance_is_attestation_not_model_text(tmp_path: Path) -> None:
    findings, sources = _dirs(tmp_path)
    result = capture_answer(
        "prov", ANSWER, by="Expert", at="2026-07-05",
        findings_dir=findings, sources_dir=sources,
    )
    # The claim's evidence resolves to the expert source's recorded passage whose hash matches the
    # answer — i.e. the durable record is the attested words, not free-floating model output.
    body = frontmatter.load(str(result.source_path)).content
    passage = extract_passage(body, "p1")
    assert passage is not None
    assert normalize_passage(passage) == ANSWER
    finding = _load_finding(result.claim_path)
    assert compute_excerpt_hash(passage) == finding.supported_by[0].excerpt_sha256


# --- E-P5-04.4 golden: answered gap routes on re-run --------------------------


def _write_manifest(path: Path, *, seeds, bindings, coverage, note) -> None:
    lines = ["---", "slice: t-ask", "seeds:"]
    lines += [f"  - {s}" for s in seeds]
    lines.append("bindings:")
    for b in bindings:
        lines += [f"  - id: {b}", "    binding: applies", "    reason: in scope"]
    lines.append(f"coverage: {coverage}")
    if note is not None:
        lines.append(f'coverage_note: "{note}"')
    lines.append("---")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def test_answered_gap_routes_on_rerun(tmp_path: Path) -> None:
    findings, sources = _dirs(tmp_path)
    findings.mkdir()
    (findings / "F-seed.md").write_text(
        "---\nid: F-seed\ntype: finding\nkind: convention\nclaim_role: generative\n"
        'claim: "seed claim"\nverifiable: true\nstatus: verified\nnamespace: build\n'
        'created_at_graph: "2026-07-05"\n---\n',
        encoding="utf-8",
    )
    manifest = tmp_path / "slice.md"
    _write_manifest(manifest, seeds=["F-seed"], bindings=["F-seed"], coverage="incomplete",
                    note="what is the rev-A FBTP field layout?")

    # unresolved before the answer
    before = run_gap_loop(findings, sources, manifest, budget=1)
    assert before.termination_reason != TERMINATION_FIXPOINT

    def resolver(_i: int) -> None:
        cap = capture_answer(
            "fbtp", ANSWER, by="Expert", at="2026-07-05",
            findings_dir=findings, sources_dir=sources, question="what is the rev-A FBTP field layout?",
        )
        assert cap.status == "verified"
        _write_manifest(manifest, seeds=["F-seed", cap.finding_id],
                        bindings=["F-seed", cap.finding_id], coverage="complete", note=None)

    after = run_gap_loop(findings, sources, manifest, budget=3, resolver=resolver)
    assert after.termination_reason == TERMINATION_FIXPOINT
    assert "F-fbtp" in after.history[-1]["routable"]


# --- E-P5-04.5 gate rejects → stays draft -------------------------------------


def test_non_atomic_answer_stays_draft(tmp_path: Path) -> None:
    findings, sources = _dirs(tmp_path)
    # An invariant with no non-vacuity rationale fails the gate → must not be laundered to verified.
    result = capture_answer(
        "bad", "register FOO resets to zero", by="Expert", at="2026-07-05",
        findings_dir=findings, sources_dir=sources, role=ClaimRole.invariant,
    )
    assert result.status == "draft"
    assert result.failing_items  # gate reported why
    assert _load_finding(result.claim_path).status.value == "draft"


# --- E-P5-04.6 deterministic + offline ----------------------------------------


def test_capture_deterministic_and_offline(tmp_path: Path, monkeypatch) -> None:
    def _no_socket(*a, **k):  # noqa: ANN002, ANN003
        raise AssertionError("network access attempted during ask_expert capture")

    monkeypatch.setattr(socket, "socket", _no_socket)
    d1 = capture_answer("det", ANSWER, by="Expert", at="2026-07-05",
                        findings_dir=tmp_path / "f1", sources_dir=tmp_path / "s1")
    d2 = capture_answer("det", ANSWER, by="Expert", at="2026-07-05",
                        findings_dir=tmp_path / "f2", sources_dir=tmp_path / "s2")
    assert d1.claim_path.read_bytes() == d2.claim_path.read_bytes()
    assert d1.source_path.read_bytes() == d2.source_path.read_bytes()
    assert b"\r" not in d1.claim_path.read_bytes()  # LF-pinned
