"""Performance + no-network budget for the Tier-1 deterministic path (S07).

Non-functional eval rows: `validate` over 1000 findings < 2 s, and **zero** network/LLM calls in
the deterministic path (assert no socket).
"""
from __future__ import annotations

import socket
import time
from pathlib import Path

import frontmatter

from caramel.graph import build_graph
from caramel.model import Finding, SliceManifest
from caramel.validate import validate

FIXTURES = Path(__file__).parent / "fixtures"
SOURCES = FIXTURES / "sources"


def _synthetic_finding(i: int) -> Finding:
    """A minimal valid generative finding (no supported_by -> no source I/O)."""
    return Finding(
        id=f"F-perf-{i:05d}",
        type="finding",
        kind="convention",
        claim_role="generative",
        claim=f"Module names use snake_case; rule instance {i}.",
        verifiable=False,
        status="draft",
        namespace="build",
        created_at_graph="2026-06-14",
    )


def test_validate_corpus_under_budget() -> None:
    corpus = [_synthetic_finding(i) for i in range(1000)]
    start = time.perf_counter()
    for finding in corpus:
        validate(build_graph(finding), SOURCES)
    elapsed = time.perf_counter() - start
    assert elapsed < 2.0, f"validate over 1000 findings took {elapsed:.3f}s (budget 2.0s)"


def test_route_and_propagate_under_budget() -> None:
    # P2 budget: route + propagate over 1000 findings each < 1 s, offline.
    from caramel.propagate import compute_dirty
    from caramel.route import build_corpus_graph, route

    corpus = {f.id: f for f in (_synthetic_finding(i) for i in range(1000))}
    graph = build_corpus_graph(corpus)
    seeds = [f"F-perf-{i:05d}" for i in range(0, 1000, 100)]

    start = time.perf_counter()
    route(graph, SliceManifest(seeds=seeds))
    route_elapsed = time.perf_counter() - start
    assert route_elapsed < 1.0, f"route took {route_elapsed:.3f}s (budget 1.0s)"

    start = time.perf_counter()
    compute_dirty(corpus, {})
    prop_elapsed = time.perf_counter() - start
    assert prop_elapsed < 1.0, f"propagate took {prop_elapsed:.3f}s (budget 1.0s)"


def test_no_network_in_deterministic_path(monkeypatch) -> None:
    def _no_socket(*a, **k):  # noqa: ANN002, ANN003
        raise AssertionError("network access attempted in the Tier-1 deterministic path")

    monkeypatch.setattr(socket, "socket", _no_socket)
    # a sourceless corpus slice
    for i in range(50):
        validate(build_graph(_synthetic_finding(i)), SOURCES)
    # and a hash-bearing finding that actually reads a local source file (no network)
    g01 = Finding(**dict(frontmatter.load(str(FIXTURES / "F-ising-tc.md")).metadata))
    result = validate(build_graph(g01), SOURCES)
    assert result.ok is True
