"""Tier-1 validator.

Enforces the deterministic, offline Tier-1 checks over a finding graph: confidence derivation
(S02), entailment/status structural rules (S03), atomicity (S04), and the excerpt_sha256 local-
recompute floor (S05). The full non-vacuity / verified-eligibility gate (S06) is still to come.
All checks are offline — no network in the deterministic path.
"""
from __future__ import annotations

from dataclasses import dataclass, field
from pathlib import Path

import networkx as nx

from caramel.atomicity import check_atomicity
from caramel.confidence import check_confidence
from caramel.excerpt import check_excerpt_hashes, check_source_extraction
from caramel.reliability import check_reliability
from caramel.structural import check_non_vacuity, check_structural, non_vacuity_review

# Default location of git-versioned source files (current-decisions §9).
DEFAULT_SOURCES_DIR = Path("knowledge/sources")


@dataclass
class ValidationResult:
    ok: bool
    errors: list[str] = field(default_factory=list)
    warnings: list[str] = field(default_factory=list)


def validate(
    graph: nx.MultiDiGraph,
    sources_dir: Path | str = DEFAULT_SOURCES_DIR,
) -> ValidationResult:
    """Run Tier-1 validators over every finding node in *graph*.

    Aggregates the confidence (S02), structural (S03), atomicity (S04), and excerpt-hash (S05)
    checks into ``errors``; difficult-source ``review_required`` advisories into ``warnings``.
    Returns ``ok=True`` only when no node produced an error (warnings do not set ``ok=False``).
    """
    errors: list[str] = []
    warnings: list[str] = []
    for _node_id, data in graph.nodes(data=True):
        finding = data.get("finding")
        if finding is None:
            continue
        errors.extend(check_confidence(finding))
        errors.extend(check_structural(finding))
        errors.extend(check_non_vacuity(finding))
        errors.extend(check_atomicity(finding))
        errors.extend(check_excerpt_hashes(finding, sources_dir))
        rel_errors, rel_warnings = check_reliability(finding, sources_dir)
        errors.extend(rel_errors)
        warnings.extend(check_source_extraction(finding, sources_dir))
        warnings.extend(rel_warnings)
        warnings.extend(non_vacuity_review(finding))
    return ValidationResult(ok=not errors, errors=errors, warnings=warnings)
