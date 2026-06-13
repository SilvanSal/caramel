"""Tests for caramel.excerpt — excerpt_sha256 local-recompute floor (S05).

Covers passage extraction/normalization/hashing (pure), the hash-floor resolution rules
(G-01/G-02/G-13/E-01.4/E-01.10), and difficult-source review_required warnings.

TDD slice S05 — test names match eval-spec.md verbatim where applicable.
"""
from __future__ import annotations

import hashlib
import socket
from pathlib import Path

import pytest

from caramel.excerpt import (
    check_excerpt_hashes,
    check_source_extraction,
    compute_excerpt_hash,
    extract_passage,
    normalize_passage,
)
from caramel.model import Finding

SOURCES = Path(__file__).parent / "fixtures" / "sources"
ONSAGER_HASH = "33af1b61681fee99bf282d11b0c5feec3a43d17568b1f18f06df3f98893eab61"


def _evidence(*, source_id: str, locator: str, excerpt_sha256: str | None) -> Finding:
    sb: dict = {"id": source_id, "locator": locator, "entailment": {"verdict": "support"}}
    if excerpt_sha256 is not None:
        sb["excerpt_sha256"] = excerpt_sha256
    return Finding(
        id="F-ising-tc",
        type="finding",
        kind="evidence",
        claim_role="invariant",
        claim="2D square-lattice Ising critical temperature kT_c/J = 2/ln(1+sqrt(2)).",
        verifiable=True,
        status="draft",
        namespace="build",
        created_at_graph="2026-06-13",
        supported_by=[sb],
    )

SOURCE_BODY = """
Intro prose that is not part of any passage.

<!-- passage: p1 -->
The critical temperature of the 2D square-lattice Ising model is kT_c/J = 2/ln(1+sqrt(2)).
<!-- /passage -->

<!-- passage: p2 -->
   leading and trailing space around this line
<!-- /passage -->
"""


class TestPassageExtractionAndHashing:
    def test_extract_passage_returns_block_or_none(self) -> None:
        p1 = extract_passage(SOURCE_BODY, "p1")
        assert p1 is not None
        assert "kT_c/J = 2/ln(1+sqrt(2))" in p1
        # a missing passage id yields None
        assert extract_passage(SOURCE_BODY, "nope") is None

    def test_normalize_passage_strips_outer_preserves_inner(self) -> None:
        # outer whitespace stripped; CRLF -> LF; internal spacing preserved
        raw = "  \r\n  alpha   beta\r\n  gamma  \r\n  "
        norm = normalize_passage(raw)
        assert norm == "alpha   beta\n  gamma"
        assert "\r" not in norm

    def test_compute_excerpt_hash_matches_known_sha256(self) -> None:
        text = extract_passage(SOURCE_BODY, "p1")
        assert text is not None
        normalized = normalize_passage(text)
        expected = hashlib.sha256(normalized.encode("utf-8")).hexdigest()
        assert compute_excerpt_hash(text) == expected
        # hashing is over the normalized form, so raw padding does not change the digest
        assert compute_excerpt_hash("  " + text + "  \r\n") == expected


class TestExcerptHashFloor:
    """E-01.4, E-01.10, G-01, G-02, G-13 — the hash-floor resolution rules."""

    def test_g01_matching_excerpt_hash_passes(self) -> None:
        f = _evidence(source_id="S-onsager", locator="p1", excerpt_sha256=ONSAGER_HASH)
        assert check_excerpt_hashes(f, SOURCES) == []

    def test_g02_altered_excerpt_hash_mismatch(self) -> None:
        bad = "0" * 64
        f = _evidence(source_id="S-onsager", locator="p1", excerpt_sha256=bad)
        errs = check_excerpt_hashes(f, SOURCES)
        assert any(e.startswith("excerpt_hash_mismatch") for e in errs)

    def test_uppercase_stored_hash_is_not_a_false_mismatch(self) -> None:
        f = _evidence(source_id="S-onsager", locator="p1", excerpt_sha256=ONSAGER_HASH.upper())
        assert check_excerpt_hashes(f, SOURCES) == []

    def test_g13_removed_evidence_is_missing_local_evidence(self) -> None:
        # passage gone but a hash is still claimed -> stale/missing, no network
        f = _evidence(source_id="S-onsager", locator="p_gone", excerpt_sha256=ONSAGER_HASH)
        assert any(e.startswith("missing_local_evidence") for e in check_excerpt_hashes(f, SOURCES))
        # whole source file gone but a hash is claimed -> missing_local_evidence
        f2 = _evidence(source_id="S-nonexistent", locator="p1", excerpt_sha256=ONSAGER_HASH)
        assert any(e.startswith("missing_local_evidence") for e in check_excerpt_hashes(f2, SOURCES))

    def test_excerpt_hash_required_for_html_optional_for_pdf(self) -> None:
        # HTML source, no hash provided -> required
        html_no_hash = _evidence(source_id="S-onsager", locator="p1", excerpt_sha256=None)
        assert any(
            e.startswith("excerpt_hash_required") for e in check_excerpt_hashes(html_no_hash, SOURCES)
        )
        # paywalled PDF source, no hash, no local passage -> optional, passes
        pdf_no_hash = _evidence(source_id="S-paywalled", locator="p1", excerpt_sha256=None)
        assert check_excerpt_hashes(pdf_no_hash, SOURCES) == []

    def test_absent_source_without_hash_is_skipped(self) -> None:
        # backward-compat: a cited source with no S-*.md and no claimed hash is deferred, not failed
        f = _evidence(source_id="S-001", locator="p1", excerpt_sha256=None)
        assert check_excerpt_hashes(f, SOURCES) == []

    def test_bad_source_id_does_not_escape_sources_dir(self) -> None:
        # path-traversal id is rejected; with a claimed hash it reads as missing_local_evidence
        f = _evidence(source_id="S-../../etc/passwd", locator="p1", excerpt_sha256=ONSAGER_HASH)
        errs = check_excerpt_hashes(f, SOURCES)
        assert any(e.startswith("missing_local_evidence") for e in errs)

    def test_excerpt_hash_requires_local_evidence_material(self, monkeypatch) -> None:
        # E-01.10: deterministic recompute with NO network — socket access raises if attempted
        def _no_socket(*a, **k):  # noqa: ANN002, ANN003
            raise AssertionError("network access attempted during excerpt validation")

        monkeypatch.setattr(socket, "socket", _no_socket)
        match = _evidence(source_id="S-onsager", locator="p1", excerpt_sha256=ONSAGER_HASH)
        assert check_excerpt_hashes(match, SOURCES) == []
        # and a removed passage is still detected locally, offline
        gone = _evidence(source_id="S-onsager", locator="p_gone", excerpt_sha256=ONSAGER_HASH)
        assert any(e.startswith("missing_local_evidence") for e in check_excerpt_hashes(gone, SOURCES))


class TestDifficultSourceReviewRequired:
    """Operator decision §9: declared difficult/ambiguous/low-confidence + not human-checked
    surfaces a review_required warning (declarative; no document parsing)."""

    def test_difficult_source_surfaces_review_required(self) -> None:
        # S-spreadsheet: excel + extraction_confidence low + locator_ambiguity ambiguous, not checked
        difficult = _evidence(source_id="S-spreadsheet", locator="cellblock", excerpt_sha256=None)
        warnings = check_source_extraction(difficult, SOURCES)
        assert any(w.startswith("review_required") for w in warnings)

        # S-onsager is html, high-confidence, human_checked -> no review_required
        clean = _evidence(source_id="S-onsager", locator="p1", excerpt_sha256=ONSAGER_HASH)
        assert check_source_extraction(clean, SOURCES) == []
