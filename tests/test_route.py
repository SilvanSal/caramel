"""Tests for caramel.route — dependency-closure router (P2-S01).

Covers E-03.1 (transitive closure), E-03.2 (exclude non-verified, surface flagged),
E-03.3 (generative vs invariant sets), E-03.4 (deterministic output).
"""
from __future__ import annotations

import random

from pathlib import Path

from caramel.model import Finding, SliceManifest
from caramel.route import (
    RouteResult,
    build_corpus_graph,
    load_corpus,
    load_manifest,
    route,
)

FIXTURES = Path(__file__).parent / "fixtures"


def _f(fid: str, *, status: str, claim_role: str, derived_from: list[str] | None = None) -> Finding:
    kind = "synthesis" if derived_from else "convention"
    return Finding(
        id=fid,
        type="finding",
        kind=kind,
        claim_role=claim_role,
        claim=f"claim for {fid}",
        verifiable=True,
        status=status,
        namespace="build",
        created_at_graph="2026-06-14",
        derived_from=derived_from or [],
    )


def _corpus() -> dict[str, Finding]:
    return {
        f.id: f
        for f in [
            _f("F-gen", status="verified", claim_role="generative"),
            _f("F-inv", status="verified", claim_role="invariant"),
            _f("F-draft", status="draft", claim_role="generative"),
            _f("F-syn", status="verified", claim_role="generative", derived_from=["F-gen", "F-draft"]),
        ]
    }


class TestRoute:
    def test_route_returns_transitive_closure(self) -> None:
        g = build_corpus_graph(_corpus())
        r = route(g, SliceManifest(seeds=["F-syn"]))
        # closure reaches F-gen and F-draft via derived_from
        reached = set(r.generative) | set(r.invariant) | set(r.flagged)
        assert {"F-syn", "F-gen", "F-draft"} <= reached

    def test_route_excludes_unverified_and_dirty_surfaces_flagged(self) -> None:
        g = build_corpus_graph(_corpus())
        r = route(g, SliceManifest(seeds=["F-syn", "F-inv"]))
        assert "F-draft" in r.flagged
        assert "F-draft" not in r.generative and "F-draft" not in r.invariant

    def test_route_separates_generative_and_invariant_sets(self) -> None:
        g = build_corpus_graph(_corpus())
        r = route(g, SliceManifest(seeds=["F-syn", "F-inv"]))
        assert r.generative == ["F-gen", "F-syn"]
        assert r.invariant == ["F-inv"]

    def test_route_output_is_deterministic(self) -> None:
        corpus = _corpus()
        seeds = ["F-syn", "F-inv"]
        baseline = route(build_corpus_graph(corpus), SliceManifest(seeds=seeds))
        for _ in range(10):
            items = list(corpus.items())
            random.shuffle(items)
            shuffled = dict(items)
            r = route(build_corpus_graph(shuffled), SliceManifest(seeds=list(reversed(seeds))))
            assert isinstance(r, RouteResult)
            assert r.generative == baseline.generative
            assert r.invariant == baseline.invariant
            assert r.flagged == baseline.flagged


class TestRouteFromDisk:
    def test_load_corpus_and_manifest_and_route(self) -> None:
        corpus = load_corpus(FIXTURES / "corpus")
        assert {"F-gen", "F-draft", "F-syn"} <= set(corpus)
        manifest = load_manifest(FIXTURES / "manifests" / "slice-a.md")
        assert manifest.seeds == ["F-syn"]
        assert manifest.bindings == []
        r = route(build_corpus_graph(corpus), manifest)
        assert r.generative == ["F-gen"]
        assert r.invariant == ["F-syn"]
        assert r.flagged == ["F-draft"]


class TestRouteCLI:
    def test_route_command(self) -> None:
        from typer.testing import CliRunner

        from caramel.cli import app

        result = CliRunner().invoke(
            app,
            [
                "route",
                "--slice",
                str(FIXTURES / "manifests" / "slice-a.md"),
                "--findings-dir",
                str(FIXTURES / "corpus"),
            ],
        )
        assert result.exit_code == 0
        assert "F-gen" in result.output and "F-syn" in result.output
        assert "F-draft" in result.output  # surfaced as flagged
