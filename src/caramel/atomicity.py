"""Tier-1 atomicity validator (S04).

A `claim` should state one independently-checkable predicate (plus qualifiers). This module
flags a claim that bundles **two independent predicates** with a **bare top-level coordinating
conjunction** (` and `, or `;`) — error code `split-required` (RF-017).

The heuristic is deliberately conservative: a wrong flag only forces a needless split, but
flagging a legitimate single predicate is the worse failure. So a conjunction is only treated as
a predicate boundary when *both* sides independently carry a relational/equality operator.
Detecting multiple top-level predicates that are *not* joined by a coordinating conjunction is
left to the Tier-3 atomicity judge (P4). Pure regex over the claim string — no I/O.

Source: `specs/knowledge-core/design.md` §"Tier 1" (atomicity heuristic) and the `claim` row.
"""
from __future__ import annotations

import re

from caramel.model import Finding

SPLIT_REQUIRED = "split-required"

# Bare top-level coordinating conjunction: ` and ` (spaces guard against substrings like
# "standard"/"android") or a semicolon.
_CONJUNCTION = re.compile(r"\s+and\s+|\s*;\s*", re.IGNORECASE)

# A segment is an independent predicate if it carries its own relational/equality operator.
# Multi-character operators are listed first so presence detection is unambiguous.
_REL_OP = re.compile(r"<=|>=|≤|≥|≈|=|<|>")


def is_atomic(claim: str) -> bool:
    """Return ``False`` iff *claim* joins two operator-bearing predicates with a bare ` and `/`;`."""
    segments = _CONJUNCTION.split(claim)
    if len(segments) < 2:
        return True
    predicate_segments = [s for s in segments if _REL_OP.search(s)]
    return len(predicate_segments) < 2


def check_atomicity(finding: Finding) -> list[str]:
    """Return ``[split-required ...]`` if the finding's claim is non-atomic, else ``[]``."""
    if not is_atomic(finding.claim):
        return [
            f"{SPLIT_REQUIRED}: claim of {finding.id} bundles two independent predicates with a "
            f"bare conjunction; split into atomic findings"
        ]
    return []
