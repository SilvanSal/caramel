"""Verified-eligibility gate — STUB.

The real gate will run the full `verified`-checklist (atomic + verifiable +
entailment support + confidence basis + no confirmed contradiction + synthesis
derivation support).  For the walking skeleton it returns a hard-coded
eligible=True so the CLI pipe can be exercised end-to-end.
"""
from __future__ import annotations

from dataclasses import dataclass


@dataclass
class GateResult:
    eligible: bool
    failing_items: list[str]


def gate(graph: object, finding_id: str) -> GateResult:  # noqa: ARG001
    """STUB — always returns eligible=True for the walking skeleton."""
    return GateResult(eligible=True, failing_items=[])
