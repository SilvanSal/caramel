"""excerpt_sha256 local-recompute floor (S05).

Recomputes a cited source's `excerpt_sha256` from the locally stored passage block in
`knowledge/sources/S-<id>.md`, fully offline and byte-reproducible. This is the tamper/existence
proof that cited evidence is real and local (RF-016, Kage stale-evidence lesson).

This module performs only local file reads and hashing — **no network, ever** — and never joins
an untrusted locator into a filesystem path. Authoritative convention: current-decisions §9.
"""
from __future__ import annotations

import hashlib
import re

# Passage delimiters: <!-- passage: <id> --> ... <!-- /passage -->
_PASSAGE_OPEN = r"<!--\s*passage:\s*{id}\s*-->"
_PASSAGE_CLOSE = r"<!--\s*/passage\s*-->"


def normalize_passage(text: str) -> str:
    """Normalize a passage to its canonical hash preimage.

    Line endings → LF, then strip outer whitespace. Internal whitespace is preserved so that
    tampering inside the passage cannot be masked by normalization.
    """
    return text.replace("\r\n", "\n").replace("\r", "\n").strip()


def extract_passage(source_body: str, passage_id: str) -> str | None:
    """Return the raw text of the `<!-- passage: id -->` block in *source_body*, or ``None``."""
    pattern = re.compile(
        _PASSAGE_OPEN.format(id=re.escape(passage_id)) + r"(.*?)" + _PASSAGE_CLOSE,
        re.DOTALL,
    )
    match = pattern.search(source_body)
    return match.group(1) if match else None


def compute_excerpt_hash(text: str) -> str:
    """Return the hex sha256 of the normalized passage *text*."""
    return hashlib.sha256(normalize_passage(text).encode("utf-8")).hexdigest()
