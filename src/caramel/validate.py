"""Tier-1 validator.

Enforces the deterministic, offline Tier-1 checks over a finding graph. As of S02 the
confidence-derivation check is real (a stored `confidence` must be licensed by its
`confidence_basis`); atomicity (S04), the excerpt_sha256 floor (S05), and the full
non-vacuity / verified-eligibility gate (S06) remain to be deepened in their slices.
"""
from __future__ import annotations

from dataclasses import dataclass, field

import networkx as nx

from caramel.atomicity import check_atomicity
from caramel.confidence import check_confidence
from caramel.structural import check_structural


@dataclass
class ValidationResult:
    ok: bool
    errors: list[str] = field(default_factory=list)


def validate(graph: nx.MultiDiGraph) -> ValidationResult:
    """Run Tier-1 validators over every finding node in *graph*.

    Aggregates the confidence-derivation check (S02), the entailment/status structural checks
    (S03), and the atomicity check (S04). Returns ``ok=True`` only when no node produced an error.
    """
    errors: list[str] = []
    for _node_id, data in graph.nodes(data=True):
        finding = data.get("finding")
        if finding is None:
            continue
        errors.extend(check_confidence(finding))
        errors.extend(check_structural(finding))
        errors.extend(check_atomicity(finding))
    return ValidationResult(ok=not errors, errors=errors)
