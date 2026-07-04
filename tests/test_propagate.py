"""Tests for caramel.propagate — JTMS dirty propagation (P2-S02).

E-05.1 (transitive retraction), E-05.2 (red integrity), E-05.3 (confirmed contradiction),
E-05.4 (synthesis floor), E-05.5 (cycle), E-05.6 (no verified survives retraction).
"""
from __future__ import annotations

from caramel.model import Finding, Source, SliceManifest
from caramel.propagate import (
    check_synthesis_floor,
    compute_dirty,
    detect_cycles,
)
from caramel.route import build_corpus_graph, route


def _f(fid, *, status="verified", kind="convention", claim_role="generative",
       derived_from=None, supported_by=None, contradicts=None, confidence=None, supersedes=None):
    return Finding(
        id=fid, type="finding", kind=kind, claim_role=claim_role, claim=f"c {fid}",
        verifiable=True, status=status, namespace="build", created_at_graph="2026-06-14",
        derived_from=derived_from or [], supported_by=supported_by or [],
        contradicts=contradicts or [], confidence=confidence, supersedes=supersedes,
    )


def _src(sid, integrity="green"):
    return Source(id=sid, citation="c", integrity=integrity)


class TestComputeDirty:
    def test_retraction_dirties_transitive_dependents(self) -> None:
        # E-05.1 / E-05.6: F-a disputed; F-b derived_from F-a; F-c derived_from F-b -> all dirty
        findings = {
            "F-a": _f("F-a", status="disputed"),
            "F-b": _f("F-b", kind="synthesis", derived_from=["F-a"]),
            "F-c": _f("F-c", kind="synthesis", derived_from=["F-b"]),
            "F-z": _f("F-z"),  # independent, stays clean
        }
        dirty = compute_dirty(findings, {})
        assert {"F-a", "F-b", "F-c"} <= dirty
        assert "F-z" not in dirty

    def test_red_integrity_dirties_supported_findings(self) -> None:
        findings = {
            "F-ev": _f("F-ev", kind="evidence",
                       supported_by=[{"id": "S-bad", "locator": "p1"}]),
        }
        dirty = compute_dirty(findings, {"S-bad": _src("S-bad", "red")})
        assert "F-ev" in dirty

    def test_confirmed_contradiction_blocks_gate(self) -> None:
        findings = {
            "F-x": _f("F-x", contradicts=[{"id": "F-y", "status": "confirmed"}]),
            "F-ok": _f("F-ok", contradicts=[{"id": "F-y", "status": "draft"}]),
        }
        dirty = compute_dirty(findings, {})
        assert "F-x" in dirty
        assert "F-ok" not in dirty


class TestCyclesAndFloor:
    def test_dependency_cycle_rejected(self) -> None:
        findings = {
            "F-a": _f("F-a", kind="synthesis", derived_from=["F-b"]),
            "F-b": _f("F-b", kind="synthesis", derived_from=["F-a"]),
        }
        errs = detect_cycles(findings)
        assert any("dependency_cycle" in e for e in errs)
        # acyclic corpus -> no error
        assert detect_cycles({"F-a": _f("F-a")}) == []

    def test_synthesis_confidence_floor(self) -> None:
        # synthesis claims high but a parent is only medium -> violation
        findings = {
            "F-p1": _f("F-p1", confidence="medium"),
            "F-p2": _f("F-p2", confidence="high"),
            "F-syn": _f("F-syn", kind="synthesis", derived_from=["F-p1", "F-p2"], confidence="high"),
        }
        errs = check_synthesis_floor(findings)
        assert any("synthesis_confidence_floor" in e for e in errs)
        # synthesis at or below min(parents) -> ok
        findings["F-syn"] = _f("F-syn", kind="synthesis", derived_from=["F-p1", "F-p2"],
                               confidence="medium")
        assert check_synthesis_floor(findings) == []


class TestNoVerifiedSurvivesRetraction:
    def test_no_verified_survives_retracted_justification(self) -> None:
        # E-05.6: F-syn is verified but derives from F-a which becomes disputed.
        findings = {
            "F-a": _f("F-a", status="disputed"),
            "F-syn": _f("F-syn", status="verified", kind="synthesis", derived_from=["F-a"]),
        }
        dirty = compute_dirty(findings, {})
        r = route(build_corpus_graph(findings), SliceManifest(seeds=["F-syn"]), dirty=dirty)
        # the verified synthesis is dirtied and must NOT appear in a routed set
        assert "F-syn" not in r.generative and "F-syn" not in r.invariant
        assert "F-syn" in r.flagged
