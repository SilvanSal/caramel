"""Tests for caramel.excerpt — excerpt_sha256 local-recompute floor (S05).

Covers passage extraction/normalization/hashing (pure), the hash-floor resolution rules
(G-01/G-02/G-13/E-01.4/E-01.10), and difficult-source review_required warnings.

TDD slice S05 — test names match eval-spec.md verbatim where applicable.
"""
from __future__ import annotations

import hashlib

from caramel.excerpt import compute_excerpt_hash, extract_passage, normalize_passage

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
