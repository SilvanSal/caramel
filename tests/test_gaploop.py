"""P5-S03 — gap loop driver (fixpoint, budget-capped).

Eval E-P5-03.1 .. .7. The loop must close a resolvable gap to a fixpoint, bound an unresolvable one
by the budget and queue its verbatim question, and never let a gate-failing draft count as progress.
"""
from __future__ import annotations

import json
import socket
from pathlib import Path

from caramel.gaploop import (
    TERMINATION_BUDGET_EXHAUSTED,
    TERMINATION_FIXPOINT,
    TERMINATION_STALLED,
    run_gap_loop,
    write_ask_expert_queue,
    write_loop_state,
)

# --- corpus / manifest builders on disk ---------------------------------------

_QUESTION = "no claim states how bit timing composes for this task"


def _write_finding(
    findings: Path, fid: str, *, status: str = "verified", claim_role: str = "generative", extra: str = ""
) -> None:
    (findings / f"{fid}.md").write_text(
        f"---\nid: {fid}\ntype: finding\nkind: convention\nclaim_role: {claim_role}\n"
        f'claim: "clean atomic claim for {fid}"\nverifiable: true\nstatus: {status}\n'
        f'namespace: build\ncreated_at_graph: "2026-07-05"\n{extra}---\n',
        encoding="utf-8",
    )


def _write_manifest(path: Path, *, seeds: list[str], bindings: list[str], coverage: str, note: str | None) -> None:
    lines = ["---", "slice: t-gap", "seeds:"]
    lines += [f"  - {s}" for s in seeds]
    if bindings:
        lines.append("bindings:")
        for b in bindings:
            lines += [f"  - id: {b}", "    binding: applies", "    reason: in scope"]
    lines.append(f"coverage: {coverage}")
    if note is not None:
        lines.append(f'coverage_note: "{note}"')
    lines.append("---")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def _incomplete_slice(tmp_path: Path) -> tuple[Path, Path, Path]:
    findings = tmp_path / "findings"
    findings.mkdir()
    _write_finding(findings, "F-seed")
    manifest = tmp_path / "slice.md"
    _write_manifest(
        manifest, seeds=["F-seed"], bindings=["F-seed"], coverage="incomplete", note=_QUESTION
    )
    return findings, tmp_path / "nosrc", manifest


# --- E-P5-03.1 resolvable gap → fixpoint --------------------------------------


def test_resolvable_gap_reaches_fixpoint(tmp_path: Path) -> None:
    findings, sources, manifest = _incomplete_slice(tmp_path)

    def resolver(_iteration: int) -> None:
        # external rung drops a gate-passing claim AND re-adjudicates the manifest to complete
        _write_finding(findings, "F-fix")
        _write_manifest(
            manifest, seeds=["F-seed", "F-fix"], bindings=["F-seed", "F-fix"],
            coverage="complete", note=None,
        )

    result = run_gap_loop(findings, sources, manifest, budget=5, resolver=resolver)
    assert result.termination_reason == TERMINATION_FIXPOINT
    assert result.reached_fixpoint is True
    assert result.unresolved_gaps == []
    assert result.iterations_run == 2
    assert "F-fix" in result.history[-1]["routable"]


# --- E-P5-03.2 unresolvable gap → stalled + queue -----------------------------


def test_unresolvable_gap_stalls_and_queues(tmp_path: Path) -> None:
    findings, sources, manifest = _incomplete_slice(tmp_path)
    result = run_gap_loop(findings, sources, manifest, budget=3)  # no resolver
    # No resolver ⇒ corpus never changes ⇒ no in-process progress possible: `stalled`, not
    # `budget_exhausted` (the loop stops on the stalemate at iteration 2, with budget to spare).
    assert result.termination_reason == TERMINATION_STALLED
    assert result.iterations_run == 2
    assert len(result.unresolved_gaps) == 1
    gap = result.unresolved_gaps[0]
    assert gap["kind"] == "missing_knowledge"
    assert gap["question"] == _QUESTION  # verbatim

    queue_path = tmp_path / "queue.json"
    write_ask_expert_queue(result, queue_path)
    queue = json.loads(queue_path.read_text(encoding="utf-8"))["queue"]
    assert queue == [
        {
            "kind": "missing_knowledge",
            "question": _QUESTION,
            "resolution_options": ["targeted_reread", "ask_expert", "external_research"],
        }
    ]


# --- E-P5-03.3 gate-failing draft is not progress -----------------------------


def test_gate_failing_draft_is_not_progress(tmp_path: Path) -> None:
    findings, sources, manifest = _incomplete_slice(tmp_path)

    def resolver(_iteration: int) -> None:
        # A verified-STATUS invariant with no non-vacuity fails Tier-1 validation → not routable.
        _write_finding(findings, "F-bad", claim_role="invariant")
        _write_manifest(
            manifest, seeds=["F-seed", "F-bad"], bindings=["F-seed", "F-bad"],
            coverage="complete", note=None,
        )

    result = run_gap_loop(findings, sources, manifest, budget=4, resolver=resolver)
    # The manifest flipped to complete, so gaps close — but the point is the BAD claim never routed.
    for record in result.history:
        assert "F-bad" not in record["routable"]


def test_gate_failing_draft_without_readjudication_stays_unresolved(tmp_path: Path) -> None:
    findings, sources, manifest = _incomplete_slice(tmp_path)

    def resolver(_iteration: int) -> None:
        _write_finding(findings, "F-bad", claim_role="invariant")  # bad draft, manifest untouched

    result = run_gap_loop(findings, sources, manifest, budget=4, resolver=resolver)
    # The bad draft changes the corpus once, then re-dropping it is a no-op ⇒ stalemate ⇒ `stalled`
    # (budget=4 never reached).
    assert result.termination_reason == TERMINATION_STALLED
    assert len(result.unresolved_gaps) == 1
    for record in result.history:
        assert "F-bad" not in record["routable"]


# --- E-P5-03.4 hard budget cap ------------------------------------------------


def test_budget_cap_is_hard(tmp_path: Path) -> None:
    findings, sources, manifest = _incomplete_slice(tmp_path)
    dropped = {"n": 0}

    def resolver(_iteration: int) -> None:
        # Drop a fresh useless (but valid) claim every iteration so the corpus always changes and
        # the stalemate short-circuit never fires — the loop must stop at the budget.
        dropped["n"] += 1
        _write_finding(findings, f"F-noise-{dropped['n']}")

    result = run_gap_loop(findings, sources, manifest, budget=3, resolver=resolver)
    assert result.termination_reason == TERMINATION_BUDGET_EXHAUSTED
    assert result.iterations_run == 3


# --- E-P5-03.8 stalled is distinct from budget_exhausted ----------------------


def test_stalled_is_distinct_from_budget_exhausted(tmp_path: Path) -> None:
    # A large budget with no possible progress must report `stalled` early (budget left over),
    # never `budget_exhausted` — the latter is reserved for actually hitting the hard cap.
    findings, sources, manifest = _incomplete_slice(tmp_path)
    result = run_gap_loop(findings, sources, manifest, budget=50)  # no resolver
    assert result.termination_reason == TERMINATION_STALLED
    assert result.reached_fixpoint is False
    assert result.iterations_run == 2  # stopped on the stalemate, 48 iterations of budget unspent


# --- E-P5-03.5 immediate fixpoint ---------------------------------------------


def test_no_gaps_is_immediate_fixpoint(tmp_path: Path) -> None:
    findings = tmp_path / "findings"
    findings.mkdir()
    _write_finding(findings, "F-seed")
    manifest = tmp_path / "slice.md"
    _write_manifest(manifest, seeds=["F-seed"], bindings=["F-seed"], coverage="complete", note=None)
    result = run_gap_loop(findings, tmp_path / "nosrc", manifest, budget=5)
    assert result.termination_reason == TERMINATION_FIXPOINT
    assert result.iterations_run == 1


# --- E-P5-03.6 determinism + offline ------------------------------------------


def test_loop_state_deterministic_and_offline(tmp_path: Path, monkeypatch) -> None:
    findings, sources, manifest = _incomplete_slice(tmp_path)

    def _no_socket(*a, **k):  # noqa: ANN002, ANN003
        raise AssertionError("network access attempted in the gap loop")

    monkeypatch.setattr(socket, "socket", _no_socket)
    r1 = run_gap_loop(findings, sources, manifest, budget=3)
    r2 = run_gap_loop(findings, sources, manifest, budget=3)
    p1, p2 = tmp_path / "s1.json", tmp_path / "s2.json"
    write_loop_state(r1, p1)
    write_loop_state(r2, p2)
    assert p1.read_bytes() == p2.read_bytes()
    assert p1.read_text(encoding="utf-8").endswith("\n")
    assert b"\r" not in p1.read_bytes()  # LF-pinned


# --- E-P5-03.7 CLI round-trip -------------------------------------------------


def test_cli_gaps_run_round_trip(tmp_path: Path) -> None:
    from typer.testing import CliRunner

    from caramel.cli import app

    findings, _sources, manifest = _incomplete_slice(tmp_path)
    out = tmp_path / "out"
    runner = CliRunner()
    res = runner.invoke(
        app,
        ["gaps", "run", "--slice", str(manifest), "--findings-dir", str(findings),
         "--sources-dir", str(tmp_path / "nosrc"), "--out", str(out), "--budget", "2"],
    )
    assert res.exit_code == 1, res.output  # unresolved gap ⇒ non-zero
    state = json.loads((out / "gap-loop-state.json").read_text(encoding="utf-8"))
    assert state["termination"]["reason"] == TERMINATION_BUDGET_EXHAUSTED
    queue = json.loads((out / "ask-expert-queue.json").read_text(encoding="utf-8"))["queue"]
    assert queue[0]["question"] == _QUESTION

    # complete slice ⇒ exit 0
    _write_manifest(manifest, seeds=["F-seed"], bindings=["F-seed"], coverage="complete", note=None)
    res2 = runner.invoke(
        app,
        ["gaps", "run", "--slice", str(manifest), "--findings-dir", str(findings),
         "--sources-dir", str(tmp_path / "nosrc"), "--out", str(out)],
    )
    assert res2.exit_code == 0, res2.output
