"""JTMS dirty propagation, cycle detection, and the synthesis confidence floor (P2-S02, US-05).

Deterministic and offline. `dirty` is **computed** from status/integrity/contradiction facts each
run, never written back to a file (non-negotiable #1): a retracted justification (disputed/
superseded finding, red-integrity source, confirmed contradiction) invalidates every transitive
dependent, so no `verified` finding survives a retracted justification.
"""
from __future__ import annotations

from pathlib import Path

import frontmatter
import networkx as nx

from caramel.model import (
    ConfidenceLevel,
    ContradictionStatus,
    Finding,
    KindEnum,
    Source,
    SourceIntegrity,
    StatusEnum,
)

DEPENDENCY_CYCLE = "dependency_cycle"
SYNTHESIS_FLOOR_VIOLATION = "synthesis_confidence_floor_violation"

# Retraction statuses and the confidence ordering for the synthesis floor.
_RETRACTED_STATUS = (StatusEnum.disputed, StatusEnum.superseded)
_CONFIDENCE_ORDER = {
    ConfidenceLevel.contested: 0,
    ConfidenceLevel.low: 1,
    ConfidenceLevel.medium: 2,
    ConfidenceLevel.high: 3,
}


def load_sources(sources_dir: Path | str) -> dict[str, Source]:
    """Load every `S-*.md` source under *sources_dir*, keyed by id. Local read only."""
    sources: dict[str, Source] = {}
    for path in sorted(Path(sources_dir).glob("S-*.md")):
        meta = dict(frontmatter.load(str(path)).metadata)
        if not meta:
            continue
        source = Source(**meta)
        sources[source.id] = source
    return sources


def _directly_retracted(finding: Finding, red_sources: set[str]) -> bool:
    """A finding whose own justification has failed (a retraction root)."""
    if finding.status in _RETRACTED_STATUS:
        return True
    if any(sb.id in red_sources for sb in finding.supported_by):
        return True
    return any(c.status == ContradictionStatus.confirmed for c in finding.contradicts)


def compute_dirty(
    findings: dict[str, Finding],
    sources: dict[str, Source],
    sources_dir: Path | str | None = None,
) -> set[str]:
    """Return the set of dirty finding ids: retraction roots + their transitive dependents.

    Propagation follows `derived_from` (dependant → dependency) to a fixpoint, so a finding is
    dirty whenever any of its `derived_from` parents is dirty. When *sources_dir* is given, a
    finding whose local evidence is broken (a non-empty `check_excerpt_hashes`, e.g. a removed
    passage with a claimed hash) is also a retraction root — so stale evidence is not routable
    (G-13). Offline.
    """
    red_sources = {sid for sid, s in sources.items() if s.integrity == SourceIntegrity.red}
    dirty = {fid for fid, f in findings.items() if _directly_retracted(f, red_sources)}

    if sources_dir is not None:
        from caramel.excerpt import check_excerpt_hashes

        for fid, finding in findings.items():
            if check_excerpt_hashes(finding, sources_dir):
                dirty.add(fid)

    changed = True
    while changed:
        changed = False
        for fid, finding in findings.items():
            if fid in dirty:
                continue
            if any(dep in dirty for dep in finding.derived_from):
                dirty.add(fid)
                changed = True
    return dirty


def detect_cycles(findings: dict[str, Finding]) -> list[str]:
    """Return a `dependency_cycle` error per cycle over `derived_from`/`supersedes` (E-05.5)."""
    g: nx.DiGraph = nx.DiGraph()
    g.add_nodes_from(findings)
    for fid, finding in findings.items():
        for dep in finding.derived_from:
            g.add_edge(fid, dep)
        if finding.supersedes:
            g.add_edge(fid, finding.supersedes)
    errors: list[str] = []
    for cycle in nx.simple_cycles(g):
        errors.append(f"{DEPENDENCY_CYCLE}: {' -> '.join(sorted(cycle))}")
    return sorted(errors)


def check_synthesis_floor(findings: dict[str, Finding]) -> list[str]:
    """E-05.4: confidence(synthesis) <= min(parent confidences)."""
    errors: list[str] = []
    for fid, finding in findings.items():
        if finding.kind != KindEnum.synthesis or finding.confidence is None:
            continue
        parent_levels = [
            findings[p].confidence
            for p in finding.derived_from
            if p in findings and findings[p].confidence is not None
        ]
        if not parent_levels:
            continue
        floor = min(_CONFIDENCE_ORDER[c] for c in parent_levels)
        if _CONFIDENCE_ORDER[finding.confidence] > floor:
            errors.append(
                f"{SYNTHESIS_FLOOR_VIOLATION}: {fid} confidence '{finding.confidence.value}' "
                f"exceeds min(parents)"
            )
    return sorted(errors)
