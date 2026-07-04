"""P2 golden cases — routing + JTMS (P2-S03).

G-04 (invariant routed to invariant set), G-06 (retraction dirties synthesis),
G-07 (mutual confirmed contradiction → both flagged), G-09 (dual-set partition),
G-12 (dirty excluded but flagged), G-13 (broken evidence not routable).
"""
from __future__ import annotations

from pathlib import Path

from caramel.model import Finding, SliceManifest
from caramel.propagate import compute_dirty
from caramel.route import build_corpus_graph, route

FIXTURES = Path(__file__).parent / "fixtures"
SOURCES = FIXTURES / "sources"


def _f(fid, *, status="verified", kind="convention", claim_role="generative",
       derived_from=None, contradicts=None, non_vacuity_check=None, supported_by=None):
    return Finding(
        id=fid, type="finding", kind=kind, claim_role=claim_role, claim=f"c {fid}",
        verifiable=True, status=status, namespace="build", created_at_graph="2026-06-14",
        derived_from=derived_from or [], contradicts=contradicts or [],
        non_vacuity_check=non_vacuity_check, supported_by=supported_by or [],
    )


def test_g04_invariant_routes_to_invariant_set() -> None:
    corpus = {"F-inv": _f("F-inv", claim_role="invariant",
                          non_vacuity_check={"result": "fails on mutant"})}
    r = route(build_corpus_graph(corpus), SliceManifest(seeds=["F-inv"]))
    assert r.invariant == ["F-inv"] and r.generative == []


def test_g06_retraction_dirties_synthesis() -> None:
    corpus = {
        "F-a": _f("F-a", status="disputed"),
        "F-syn": _f("F-syn", kind="synthesis", derived_from=["F-a"]),
    }
    dirty = compute_dirty(corpus, {})
    r = route(build_corpus_graph(corpus), SliceManifest(seeds=["F-syn"]), dirty=dirty)
    assert "F-syn" in r.flagged and "F-syn" not in r.generative


def test_g07_confirmed_contradiction_both_flagged() -> None:
    corpus = {
        "F-x": _f("F-x", contradicts=[{"id": "F-y", "status": "confirmed"}]),
        "F-y": _f("F-y", contradicts=[{"id": "F-x", "status": "confirmed"}]),
    }
    dirty = compute_dirty(corpus, {})
    r = route(build_corpus_graph(corpus), SliceManifest(seeds=["F-x", "F-y"]), dirty=dirty)
    assert set(r.flagged) == {"F-x", "F-y"}


def test_g09_dual_set_partition() -> None:
    corpus = {
        "F-method": _f("F-method", claim_role="generative"),
        "F-tc": _f("F-tc", claim_role="invariant", non_vacuity_check={"result": "x"}),
    }
    r = route(build_corpus_graph(corpus), SliceManifest(seeds=["F-method", "F-tc"]))
    assert r.generative == ["F-method"]
    assert r.invariant == ["F-tc"]
    assert r.flagged == []


def test_g12_dirty_excluded_but_flagged() -> None:
    corpus = {
        "F-ok": _f("F-ok"),
        "F-bad": _f("F-bad", status="draft"),
        "F-syn": _f("F-syn", kind="synthesis", derived_from=["F-ok", "F-bad"]),
    }
    r = route(build_corpus_graph(corpus), SliceManifest(seeds=["F-syn"]))
    assert "F-bad" in r.flagged
    assert "F-bad" not in r.generative and "F-bad" not in r.invariant


def test_g13_broken_evidence_not_routable() -> None:
    # claims a hash but the named passage is gone from the source -> missing_local_evidence -> dirty
    corpus = {
        "F-stale": _f(
            "F-stale", kind="evidence",
            supported_by=[{"id": "S-onsager", "locator": "p_removed",
                           "excerpt_sha256": "0" * 64, "entailment": {"verdict": "support"}}],
        )
    }
    dirty = compute_dirty(corpus, {}, SOURCES)
    assert "F-stale" in dirty
    r = route(build_corpus_graph(corpus), SliceManifest(seeds=["F-stale"]), dirty=dirty)
    assert "F-stale" in r.flagged
