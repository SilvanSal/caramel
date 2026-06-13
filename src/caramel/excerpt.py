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
from pathlib import Path

import frontmatter

from caramel.model import Finding

# Passage delimiters: <!-- passage: <id> --> ... <!-- /passage -->
_PASSAGE_OPEN = r"<!--\s*passage:\s*{id}\s*-->"
_PASSAGE_CLOSE = r"<!--\s*/passage\s*-->"

# Error codes (contract — asserted by golden tests).
MISSING_LOCAL_EVIDENCE = "missing_local_evidence"
EXCERPT_HASH_MISMATCH = "excerpt_hash_mismatch"
EXCERPT_HASH_REQUIRED = "excerpt_hash_required"
REVIEW_REQUIRED = "review_required"

# Source formats whose extraction is inherently hard to trust without a human check.
_DIFFICULT_FORMATS = {"excel", "ocr", "diagram"}
_LOW_EXTRACTION = {"low", "unknown"}

# Source id must be a safe filename component — guards against path traversal before any path
# is built. Never join a raw locator into a path.
_SAFE_SOURCE_ID = re.compile(r"^S-[A-Za-z0-9._-]+$")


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


def _load_source(sources_dir: Path, source_id: str) -> tuple[dict, str] | None:
    """Return ``(frontmatter_dict, body)`` for a source, or ``None`` if its file is absent or the
    id is unsafe. Local read only — no network."""
    if not _SAFE_SOURCE_ID.match(source_id):
        return None
    path = Path(sources_dir) / f"{source_id}.md"
    if not path.is_file():
        return None
    post = frontmatter.load(str(path))
    return dict(post.metadata), post.content


def check_excerpt_hashes(finding: Finding, sources_dir: Path | str) -> list[str]:
    """Recompute each cited source's `excerpt_sha256` from local material (S05).

    Returns error codes per the resolution rules in current-decisions §9 / the S05 step-spec.
    Performs only local file reads and hashing — no network. A cited source with no local
    `S-*.md` file *and* no claimed hash is skipped (deferred), keeping pre-S05 findings valid.
    """
    sources_dir = Path(sources_dir)
    errors: list[str] = []
    for sb in finding.supported_by:
        loaded = _load_source(sources_dir, sb.id)
        if loaded is None:
            if sb.excerpt_sha256 is not None:
                errors.append(
                    f"{MISSING_LOCAL_EVIDENCE}: source {sb.id} for {finding.id} is not present "
                    f"locally but excerpt_sha256 is claimed"
                )
            continue  # no source record and no claimed hash -> defer

        meta, body = loaded
        is_pdf = meta.get("source_format") == "pdf"
        passage = extract_passage(body, sb.locator)

        if passage is None:
            if sb.excerpt_sha256 is not None:
                errors.append(
                    f"{MISSING_LOCAL_EVIDENCE}: passage '{sb.locator}' for {finding.id} is absent "
                    f"from source {sb.id} but excerpt_sha256 is claimed"
                )
            elif not is_pdf:
                errors.append(
                    f"{MISSING_LOCAL_EVIDENCE}: passage '{sb.locator}' for {finding.id} is absent "
                    f"from source {sb.id}"
                )
            # pdf + no hash + no local passage -> paywalled optional, ok
            continue

        recomputed = compute_excerpt_hash(passage)
        if sb.excerpt_sha256 is not None:
            # hexdigest() is lowercase; compare case-insensitively so an upper-case stored digest
            # is not a false tamper signal.
            if sb.excerpt_sha256.strip().lower() != recomputed:
                errors.append(
                    f"{EXCERPT_HASH_MISMATCH}: excerpt_sha256 for {finding.id} via "
                    f"{sb.id}/{sb.locator} does not match the local passage"
                )
        elif not is_pdf:
            errors.append(
                f"{EXCERPT_HASH_REQUIRED}: source {sb.id} requires excerpt_sha256 for {finding.id}"
            )
    return errors


def check_source_extraction(finding: Finding, sources_dir: Path | str) -> list[str]:
    """Return `review_required` **warnings** for cited sources that declare unreliable extraction.

    A warning is raised when a present source is **not** `human_checked` and declares any of: a
    difficult `source_format` (excel/ocr/diagram), `extraction_confidence` low/unknown, or
    `locator_ambiguity` ambiguous. caramel reads these declared flags only — it never parses the
    underlying document (current-decisions §9). These are advisory, not validation errors.
    """
    sources_dir = Path(sources_dir)
    warnings: list[str] = []
    for sb in finding.supported_by:
        loaded = _load_source(sources_dir, sb.id)
        if loaded is None:
            continue
        meta, _ = loaded
        if meta.get("human_checked"):
            continue
        reasons: list[str] = []
        if meta.get("source_format") in _DIFFICULT_FORMATS:
            reasons.append(f"difficult format '{meta.get('source_format')}'")
        if meta.get("extraction_confidence") in _LOW_EXTRACTION:
            reasons.append(f"extraction_confidence '{meta.get('extraction_confidence')}'")
        if meta.get("locator_ambiguity") == "ambiguous":
            reasons.append("locator ambiguous")
        if reasons:
            warnings.append(
                f"{REVIEW_REQUIRED}: source {sb.id} for {finding.id} needs human check "
                f"({'; '.join(reasons)})"
            )
    return warnings
