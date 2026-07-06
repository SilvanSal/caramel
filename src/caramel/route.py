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

from caramel.model import (
    BindingStatus,
    ClaimRole,
    CoverageEnum,
    Finding,
    SliceManifest,
    StatusEnum,
)
from caramel.scope import TaskScope, scope_exclusion_reason


@dataclass
class RouteResult:
    generative: list[str] = field(default_factory=list)
    invariant: list[str] = field(default_factory=list)
    flagged: list[str] = field(default_factory=list)
    # P3-S03: verified findings adjudicated NOT applicable to this slice — quarantined,
    # never routed. Citing one is gate-blocking (citegate `out_of_scope`).
    adjacent: list[str] = field(default_factory=list)
    # P5-S02: verified findings whose scope/validity excludes the task scope — quarantined with a
    # rendered reason. Empty (and task_scope None) when no task scope is supplied ⇒ pre-S02 shape.
    scope_excluded: list[str] = field(default_factory=list)
    scope_reasons: dict[str, str] = field(default_factory=dict)
    task_scope: TaskScope | None = None
    binding_status: str = BindingStatus.unadjudicated.value  # BindingStatus values
    coverage: str = CoverageEnum.unassessed.value
    coverage_note: str | None = None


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


def load_manifest(path: Path | str) -> SliceManifest:
    """Load a slice manifest (seeds + optional bindings/coverage, P3-S03) from frontmatter."""
    meta = dict(frontmatter.load(str(path)).metadata)
    return SliceManifest(
        slice=str(meta.get("slice", "")),
        seeds=list(meta.get("seeds", [])),
        bindings=meta.get("bindings", []),
        coverage=meta.get("coverage", CoverageEnum.unassessed),
        coverage_note=meta.get("coverage_note"),
    )


def build_corpus_graph(findings: dict[str, Finding]) -> nx.MultiDiGraph:
    """Build the typed justification graph over a finding corpus.

    Node per finding (`type="finding"`, `finding=obj`); placeholder nodes (`type="missing"`) for
    referenced ids absent from the corpus. Edges (dependant → dependency) keyed by `kind`:
    `derived_from`, `supported_by`, `supersedes_source`, `constrains`, `contradicts`,
    `supersedes`, `implements`.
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
        for edge in finding.supersedes_source:
            _link(fid, edge.id, "supersedes_source", "source")
        for ref in finding.constrains:
            _link(fid, ref, "constrains", "ref")
        for edge in finding.contradicts:
            _link(fid, edge.id, "contradicts", "missing")
        if finding.supersedes:
            _link(fid, finding.supersedes, "supersedes", "missing")
        for step in finding.steps:
            for cited in step.cites:
                _link(fid, cited, "step_cites", "missing")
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
    manifest: SliceManifest,
    dirty: set[str] | None = None,
    task_scope: TaskScope | None = None,
) -> RouteResult:
    """Return the routed packet for the manifest: generative / invariant + flagged + adjacent.

    A finding in *dirty* (the JTMS dirty set from `propagate.compute_dirty`) is excluded from the
    routed sets and surfaced in `flagged`, so no `verified` finding survives a retracted
    justification (E-05.6). A finding the manifest binds `adjacent` (P3-S03) is quarantined in
    `adjacent` — verified but adjudicated not applicable to this slice; dirty/unverified wins over
    adjacent for reporting.

    When *task_scope* is supplied (P5-S02), a verified, non-adjacent finding whose declared
    `scope`/validity excludes the task is quarantined in `scope_excluded` with a rendered reason
    instead of being routed. Dirty/unverified and manifest-`adjacent` both win over scope for
    reporting. A `None` or empty task scope excludes nothing, so the result is byte-identical to
    the pre-S02 shape.
    """
    dirty = dirty or set()
    quarantined = manifest.adjacent_ids()
    scoped = task_scope is not None and not task_scope.is_empty()
    result = RouteResult(
        task_scope=task_scope if scoped else None,
        binding_status=(
            BindingStatus.bound if manifest.bindings else BindingStatus.unadjudicated
        ).value,
        coverage=manifest.coverage.value,
        coverage_note=manifest.coverage_note,
    )
    for fid in _closure_findings(graph, manifest.seeds):
        finding: Finding = graph.nodes[fid]["finding"]
        if fid in dirty or not is_routable(finding):
            result.flagged.append(fid)
        elif fid in quarantined:
            result.adjacent.append(fid)
        elif scoped and (reason := scope_exclusion_reason(finding, task_scope)) is not None:
            result.scope_excluded.append(fid)
            result.scope_reasons[fid] = reason
        elif finding.claim_role in (ClaimRole.generative, ClaimRole.procedure):
            result.generative.append(fid)
        else:  # invariant or constraint
            result.invariant.append(fid)
    result.generative.sort()
    result.invariant.sort()
    result.flagged.sort()
    result.adjacent.sort()
    result.scope_excluded.sort()
    return result
