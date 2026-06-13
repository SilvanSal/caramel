"""Minimal pydantic Finding — skeleton only.

Only id/claim/status/type/kind are modelled here to prove pydantic parses
frontmatter.  The full FINDINGS-SPEC v0.2 schema is NOT implemented; that
belongs to the P1 vertical slices.
"""
from __future__ import annotations

from pydantic import BaseModel, Field


class Finding(BaseModel):
    """Minimal finding node — skeleton tracer only."""

    id: str = Field(..., description="Primary key, e.g. F-001")
    type: str = Field(..., description="Node type: 'finding' | 'assumption'")
    kind: str = Field(
        ...,
        description="Provenance kind: evidence|synthesis|decision|assumption|convention",
    )
    claim: str = Field(..., description="The domain claim (one predicate)")
    status: str = Field(..., description="draft|verified|disputed|superseded|retired")
