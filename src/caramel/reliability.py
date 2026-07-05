"""Source-reliability confidence cap + weak-source flag (P5-S01).

Extends "derive, never self-report" (`confidence.py`) from entailment to source *quality*: a
finding's stored `confidence` may not exceed the cap of its weakest directly-cited source, and a
finding resting on a single uncorroborated/community source surfaces an advisory
`review_required` warning so weak sourcing stays visible forever (operator design,
`gap-filling.md §Source reliability`).

Reads a source's declared `reliability` block only — it never parses the underlying document and
never touches the network. Local file reads and hashing are the ceiling, same as `excerpt.py`.
"""
from __future__ import annotations

import re
from pathlib import Path

import frontmatter

from caramel.model import ConfidenceLevel, Finding, ReliabilityTier

# Error code emitted when a stored confidence exceeds what its weakest source tier licenses. The
# literal token is a contract (tests assert it); keep it stable.
CONFIDENCE_EXCEEDS_SOURCE_RELIABILITY = "confidence_exceeds_source_reliability"
RELIABILITY_TIER_INVALID = "reliability_tier_invalid"
REVIEW_REQUIRED = "review_required"

# Highest confidence a finding may reach given its weakest load-bearing source. Primary/vendor,
# standards-body, and peer-reviewed sources are authoritative enough to license `high`; every
# weaker tier caps at `medium`, and the two lone-weak tiers (community/uncorroborated) also flag.
# A single unvetted source must never license `high` — that is the laundering the operator
# barred. Tunable here, never a magic literal in the check.
_TIER_CONFIDENCE_CAP: dict[ReliabilityTier, ConfidenceLevel] = {
    ReliabilityTier.primary_vendor: ConfidenceLevel.high,
    ReliabilityTier.standard_body: ConfidenceLevel.high,
    ReliabilityTier.peer_reviewed: ConfidenceLevel.high,
    ReliabilityTier.reputable_secondary: ConfidenceLevel.medium,
    ReliabilityTier.expert_attestation: ConfidenceLevel.medium,
    ReliabilityTier.community: ConfidenceLevel.medium,
    ReliabilityTier.uncorroborated: ConfidenceLevel.medium,
}

# Tiers whose lone, uncorroborated use must surface an honest flag.
_LONE_WEAK_TIERS = frozenset({ReliabilityTier.community, ReliabilityTier.uncorroborated})

# Confidence ordering (shared shape with propagate.py; low is the floor a cap can impose).
_CONFIDENCE_ORDER: dict[ConfidenceLevel, int] = {
    ConfidenceLevel.contested: 0,
    ConfidenceLevel.low: 1,
    ConfidenceLevel.medium: 2,
    ConfidenceLevel.high: 3,
}

# Source id must be a safe filename component before any path is built (path-traversal guard,
# same rule as excerpt.py). Never join a raw id into a path unchecked.
_SAFE_SOURCE_ID = re.compile(r"^S-[A-Za-z0-9._-]+$")
_VALID_TIERS = frozenset(t.value for t in ReliabilityTier)


def tier_confidence_cap(tier: ReliabilityTier) -> ConfidenceLevel:
    """Return the highest confidence a finding may reach when this tier is its weakest source."""
    return _TIER_CONFIDENCE_CAP[tier]


def _load_reliability(sources_dir: Path, source_id: str) -> dict | None:
    """Return the declared `reliability` dict for a source, or ``None`` if absent/unsafe.

    Local read only. A source whose id is unsafe, whose file is missing, or that declares no
    `reliability` block yields ``None`` — such a source contributes no cap (backward compatible).
    """
    if not _SAFE_SOURCE_ID.match(source_id):
        return None
    path = Path(sources_dir) / f"{source_id}.md"
    if not path.is_file():
        return None
    meta = dict(frontmatter.load(str(path)).metadata)
    rel = meta.get("reliability")
    return rel if isinstance(rel, dict) else None


def check_reliability(finding: Finding, sources_dir: Path | str) -> tuple[list[str], list[str]]:
    """Cap a finding's confidence by its weakest cited source and flag lone weak sourcing.

    Returns ``(errors, warnings)``:
      - error `confidence_exceeds_source_reliability` when stored `confidence` exceeds the cap of
        the weakest directly-cited source that declares a `reliability` tier;
      - error `reliability_tier_invalid` when a cited source declares a tier outside the enum;
      - advisory `review_required` when the finding rests on a single `community`/`uncorroborated`
        source with no `corroborated_by`.

    A finding with no cited source declaring reliability produces neither — the pre-v0.3 corpus is
    unaffected. Pure over local files; no network.
    """
    sources_dir = Path(sources_dir)
    errors: list[str] = []
    warnings: list[str] = []

    tiers: list[ReliabilityTier] = []
    lone_weak: list[tuple[str, ReliabilityTier]] = []
    for sb in finding.supported_by:
        rel = _load_reliability(sources_dir, sb.id)
        if rel is None:
            continue
        tier_value = rel.get("tier")
        if tier_value not in _VALID_TIERS:
            errors.append(
                f"{RELIABILITY_TIER_INVALID}: source {sb.id} for {finding.id} declares tier "
                f"'{tier_value}' outside the closed enum"
            )
            continue
        tier = ReliabilityTier(tier_value)
        tiers.append(tier)
        if tier in _LONE_WEAK_TIERS and not rel.get("corroborated_by"):
            lone_weak.append((sb.id, tier))

    if tiers and finding.confidence is not None:
        weakest = min(tiers, key=lambda t: _CONFIDENCE_ORDER[_TIER_CONFIDENCE_CAP[t]])
        cap = _TIER_CONFIDENCE_CAP[weakest]
        if _CONFIDENCE_ORDER[finding.confidence] > _CONFIDENCE_ORDER[cap]:
            errors.append(
                f"{CONFIDENCE_EXCEEDS_SOURCE_RELIABILITY}: {finding.id} stores "
                f"'{finding.confidence.value}' but its weakest source ({weakest.value}) caps "
                f"confidence at '{cap.value}'"
            )

    # A lone weak source is only "single" when it is the finding's sole load-bearing source and
    # nothing corroborates it. Two independent weak sources corroborate each other by existing.
    if len(finding.supported_by) == 1 and lone_weak:
        sid, tier = lone_weak[0]
        warnings.append(
            f"{REVIEW_REQUIRED}: {finding.id} rests on a single {tier.value} source ({sid}) with "
            f"no corroboration — verify before relying on it"
        )
    return errors, warnings
