"""Graph builder — skeleton only.

Builds a 1-node NetworkX MultiDiGraph from a Finding.  The full typed-edge
construction (supported_by / derived_from / etc.) belongs to P1 vertical slices.
"""
from __future__ import annotations

import networkx as nx

from caramel.model import Finding


def build_graph(finding: Finding) -> nx.MultiDiGraph:
    """Return a single-node MultiDiGraph containing *finding*.

    In production this will parse a full corpus and add typed edges; here it
    simply proves NetworkX is importable and composes with the pydantic model.
    """
    g: nx.MultiDiGraph = nx.MultiDiGraph()
    # Attach the typed Finding alongside the flattened dump: validators need the model (with its
    # nested typed sub-objects), while `model_dump()` keeps the node's scalar attributes
    # available to graph-data consumers.
    g.add_node(finding.id, finding=finding, **finding.model_dump())
    return g
