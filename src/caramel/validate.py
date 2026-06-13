"""Tier-1 validator — STUB.

The real validator will enforce FINDINGS-SPEC v0.2 schema, atomicity,
excerpt_sha256 floor, non-vacuity obligations, and confidence derivation.
For the walking skeleton it returns a hard-coded pass so the CLI pipe can
be exercised end-to-end without any real logic.
"""
from __future__ import annotations

from dataclasses import dataclass, field


@dataclass
class ValidationResult:
    ok: bool
    errors: list[str] = field(default_factory=list)


def validate(graph: object) -> ValidationResult:  # noqa: ARG001
    """STUB — always returns ok=True for the walking skeleton."""
    return ValidationResult(ok=True, errors=[])
