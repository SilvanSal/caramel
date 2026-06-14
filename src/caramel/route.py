"""Dependency-closure router (P2-S01, US-03).

`route` returns the transitive closure of the findings a slice depends on — split into generative
and invariant/constraint sets, with non-routable findings surfaced in `flagged` (never dropped).
Deterministic and offline: identical inputs yield byte-identical, sorted output.

Transitive `dirty` propagation (retraction) is layered on in P2-S02; here a finding is excluded
from the routed sets when its `status` is not `verified`.
"""
from __future__ import annotations

from dataclasses import dataclass, field
from pathlib import Path

import frontmatter
import networkx as nx

from caramel.model import ClaimRole, Finding, StatusEnum


@dataclass
class RouteResult:
    generative: list[str] = field(default_factory=list)
    invariant: list[str] = field(default_factory=list)
    flagged: list[str] = field(default_factory=list)


def load_corpus(findings_dir: Path | str) -> dict[str, Finding]:
    """Load every `*.md` finding file under *findings_dir*, keyed by id. Local read only."""
    findings: dict[str, Finding] = {}
    for path in sorted(Path(findings_dir).glob("*.md")):
        meta = dict(frontmatter.load(str(path)).metadata)
        if not meta:
            continue
        finding = Finding(**meta)
        findings[finding.id] = finding
    return findings


def load_manifest(path: Path | str) -> list[str]:
    """Return the seed finding ids declared in a slice manifest (frontmatter `seeds: [...]`)."""
    meta = dict(frontmatter.load(str(path)).metadata)
    return list(meta.get("seeds", []))


def build_corpus_graph(findings: dict[str, Finding]) -> nx.MultiDiGraph:
    """Build the typed justification graph over a finding corpus.

    Node per finding (`type="finding"`, `finding=obj`); placeholder nodes (`type="missing"`) for
    referenced ids absent from the corpus. Edges (dependant → dependency) keyed by `kind`:
    `derived_from`, `supported_by`, `constrains`, `contradicts`, `supersedes`, `implements`.
    """
    g: nx.MultiDiGraph = nx.MultiDiGraph()
    for fid, finding in findings.items():
        g.add_node(fid, type="finding", finding=finding)

    def _link(src: str, dst: str, kind: str, node_type: str) -> None:
        if dst not in g:
            g.add_node(dst, type=node_type)
        g.add_edge(src, dst, kind=kind)

    for fid, finding in findings.items():
        for dep in finding.derived_from:
            _link(fid, dep, "derived_from", "missing")
        for sb in finding.supported_by:
            _link(fid, sb.id, "supported_by", "source")
        for ref in finding.constrains:
            _link(fid, ref, "constrains", "ref")
        for edge in finding.contradicts:
            _link(fid, edge.id, "contradicts", "missing")
        if finding.supersedes:
            _link(fid, finding.supersedes, "supersedes", "missing")
    return g


def _closure_findings(graph: nx.MultiDiGraph, seeds: list[str]) -> set[str]:
    """Finding nodes reachable from *seeds* over out-edges (seeds included)."""
    reachable: set[str] = set()
    stack = [s for s in seeds if s in graph]
    while stack:
        node = stack.pop()
        if node in reachable:
            continue
        reachable.add(node)
        stack.extend(dst for _src, dst in graph.out_edges(node))
    return {n for n in reachable if graph.nodes[n].get("type") == "finding"}


def is_routable(finding: Finding) -> bool:
    """A finding is routable when its status is `verified` (transitive dirty handled in P2-S02)."""
    return finding.status == StatusEnum.verified


def route(
    graph: nx.MultiDiGraph,
    seeds: list[str],
    dirty: set[str] | None = None,
) -> RouteResult:
    """Return the routed packet for *seeds*: generative / invariant sets + flagged (all sorted).

    A finding in *dirty* (the JTMS dirty set from `propagate.compute_dirty`) is excluded from the
    routed sets and surfaced in `flagged`, so no `verified` finding survives a retracted
    justification (E-05.6).
    """
    dirty = dirty or set()
    result = RouteResult()
    for fid in _closure_findings(graph, seeds):
        finding: Finding = graph.nodes[fid]["finding"]
        if fid in dirty or not is_routable(finding):
            result.flagged.append(fid)
        elif finding.claim_role == ClaimRole.generative:
            result.generative.append(fid)
        else:  # invariant or constraint
            result.invariant.append(fid)
    result.generative.sort()
    result.invariant.sort()
    result.flagged.sort()
    return result
