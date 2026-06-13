"""Frontmatter → Finding parse integration tests.

Covers:
  - E-01.8: unknown enum values in YAML frontmatter raise ValidationError
  - Schema round-trip: a fully valid v0.2 YAML block parses to a Finding with correct id

Slice S01, T7/T8 pairs.
"""
from __future__ import annotations

import pathlib

import frontmatter
import pytest
from pydantic import ValidationError

from caramel.model import Finding


FIXTURES_DIR = pathlib.Path(__file__).parent / "fixtures"


def _load_finding_from_yaml(yaml_text: str) -> Finding:
    """Parse frontmatter from a YAML string and return a Finding."""
    post = frontmatter.loads(yaml_text)
    metadata: dict = dict(post.metadata)
    return Finding(**metadata)


class TestFrontmatterToFindingParsesValidYaml:
    """Valid v0.2 YAML frontmatter parses to Finding without error."""

    def test_frontmatter_to_finding_parses_valid_yaml(self) -> None:
        """Minimal valid v0.2 YAML parses to Finding; id == 'F-test-001'."""
        fixture_path = FIXTURES_DIR / "F-valid-v02.md"
        post = frontmatter.load(str(fixture_path))
        metadata: dict = dict(post.metadata)
        finding = Finding(**metadata)
        assert finding.id == "F-test-001"

    def test_frontmatter_unknown_enum_raises(self) -> None:
        """YAML with kind=unknown_kind raises ValidationError with 'kind' in loc."""
        yaml_text = """\
---
id: F-test-002
type: finding
kind: unknown_kind
claim_role: generative
claim: "A test claim."
verifiable: true
status: draft
namespace: build
created_at_graph: "2026-06-13"
supported_by:
  - id: S-001
    locator: "§3.2"
---
Body text.
"""
        with pytest.raises(ValidationError) as exc_info:
            _load_finding_from_yaml(yaml_text)
        errors = exc_info.value.errors()
        assert any(e["loc"] == ("kind",) for e in errors), (
            f"Expected error on 'kind' field, got: {errors}"
        )

    def test_frontmatter_missing_required_field_raises(self) -> None:
        """YAML missing claim_role raises ValidationError with 'claim_role' in loc."""
        yaml_text = """\
---
id: F-test-003
type: finding
kind: evidence
claim: "A test claim."
verifiable: true
status: draft
namespace: build
created_at_graph: "2026-06-13"
supported_by:
  - id: S-001
    locator: "§3.2"
---
Body text.
"""
        with pytest.raises(ValidationError) as exc_info:
            _load_finding_from_yaml(yaml_text)
        errors = exc_info.value.errors()
        locs = [e["loc"] for e in errors]
        assert any("claim_role" in loc for loc in locs), (
            f"Expected 'claim_role' in a loc tuple, got locs: {locs}"
        )
