"""Deterministic T8 evidence bundle for the CARAMEL-v6 apply pass (D6, V6-RUNBOOK).

Builds — with NO network and NO LLM — the exact material the v6 "apply pass" is allowed to see:
the task text, the bound claims EXACTLY as CARAMEL-v4 binds them (same manifest, same findings),
and, for each bound claim, the VERBATIM source excerpt at its cited locator.

Equal-source discipline (V6-RUNBOOK §fairness): every evidence span is the hash-pinned passage
block already committed under ``knowledge/sources/S-*.md`` — each block is a verbatim contiguous
span copied from ``demo/mcu_errata/extracted/*.txt`` (B-src), and this module RE-VERIFIES each span
against the citing finding's ``excerpt_sha256`` (``caramel.excerpt.compute_excerpt_hash``). A span
whose hash does not match the finding aborts the build. So the spans the model sees are provably a
subset of the equal-source extracted documents PageIndex also saw — no new content enters.

This module is the single source of truth for both ``render_recipe.py`` (builds the apply-pass
prompt) and ``validate_recipe.py`` (mechanical grounding gate), so the grounding sets the validator
enforces are byte-identical to the material the model was given.
"""
from __future__ import annotations

import importlib.util
from dataclasses import dataclass, field
from pathlib import Path

import frontmatter

from caramel.excerpt import compute_excerpt_hash, extract_passage

HERE = Path(__file__).resolve().parent
MCU = HERE.parent
MANIFESTS = MCU / "knowledge" / "manifests"
FINDINGS = MCU / "knowledge" / "findings"
SOURCES = MCU / "knowledge" / "sources"
TASKS = MCU / "tasks"

# render_packet is the frozen v4 renderer; reuse its manifest/finding parsing so v6 binds the
# SAME claims v4 does (content constant, delivery varies — the whole point of the experiment).
_spec = importlib.util.spec_from_file_location("_render_packet_for_evidence", HERE / "render_packet.py")
assert _spec and _spec.loader
_rp = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_rp)


class EvidenceIntegrityError(RuntimeError):
    """A cited evidence span is missing locally or its hash does not match the citing finding."""


@dataclass(frozen=True)
class BoundClaim:
    """One bound (applies) claim: its id-stripped text plus its cited, hash-verified evidence."""

    finding_id: str
    claim: str
    source_id: str
    locator: str
    excerpt_sha256: str
    evidence_span: str


@dataclass(frozen=True)
class EvidenceBundle:
    task_id: str
    task_text: str
    claims: list[BoundClaim]
    coverage: str
    coverage_note: str
    # locator -> evidence span text (verbatim). One locator per bound claim in this corpus.
    spans_by_locator: dict[str, str] = field(default_factory=dict)
    # locator -> id-stripped claim text of the finding that cites it.
    claim_by_locator: dict[str, str] = field(default_factory=dict)

    @property
    def known_locators(self) -> set[str]:
        return set(self.spans_by_locator)

    def cited_text(self, locator: str) -> str:
        """Claim text + verbatim evidence span for one locator (the grounding for a citation)."""
        return f"{self.claim_by_locator.get(locator, '')}\n{self.spans_by_locator.get(locator, '')}"

    def allowed_text(self) -> str:
        """All bound-claim text + all evidence spans + the task text — the global grounding corpus."""
        parts = [self.task_text]
        for c in self.claims:
            parts.append(c.claim)
            parts.append(c.evidence_span)
        return "\n".join(parts)


def _load_source_body(source_id: str) -> str:
    path = SOURCES / f"{source_id}.md"
    if not path.is_file():
        raise EvidenceIntegrityError(f"source file missing: {path}")
    return frontmatter.load(str(path)).content


def build_bundle(task_id: str = "T8") -> EvidenceBundle:
    """Assemble the hash-verified evidence bundle for *task_id* from the frozen manifest+findings."""
    manifest = _rp.parse_manifest((MANIFESTS / f"{task_id}.md").read_text(encoding="utf-8"))
    findings = _rp.load_findings(FINDINGS)
    task_text = (TASKS / f"{task_id}.md").read_text(encoding="utf-8").strip()

    claims: list[BoundClaim] = []
    spans_by_locator: dict[str, str] = {}
    claim_by_locator: dict[str, str] = {}

    for binding in (b for b in manifest["bindings"] if b["kind"] == "applies"):
        finding = findings.get(binding["id"])
        if finding is None:
            raise EvidenceIntegrityError(f"bound finding {binding['id']} not found for {task_id}")
        claim_text = _rp.strip_ids(str(finding["claim"]).strip())
        supported_by = finding.get("supported_by", [])
        if not supported_by:
            raise EvidenceIntegrityError(f"{binding['id']} has no supported_by evidence")
        for sb in supported_by:
            source_id = str(sb["id"])
            locator = str(sb["locator"])
            claimed_hash = str(sb.get("excerpt_sha256", "")).strip().lower()
            span = extract_passage(_load_source_body(source_id), locator)
            if span is None:
                raise EvidenceIntegrityError(
                    f"passage '{locator}' absent from source {source_id} (cited by {binding['id']})"
                )
            recomputed = compute_excerpt_hash(span)
            if claimed_hash and claimed_hash != recomputed:
                raise EvidenceIntegrityError(
                    f"excerpt_sha256 mismatch for {binding['id']} via {source_id}/{locator}: "
                    f"finding {claimed_hash} != local {recomputed}"
                )
            span_text = span.strip()
            claims.append(
                BoundClaim(
                    finding_id=binding["id"],
                    claim=claim_text,
                    source_id=source_id,
                    locator=locator,
                    excerpt_sha256=recomputed,
                    evidence_span=span_text,
                )
            )
            spans_by_locator[locator] = span_text
            claim_by_locator[locator] = claim_text

    return EvidenceBundle(
        task_id=task_id,
        task_text=task_text,
        claims=claims,
        coverage=manifest["coverage"],
        coverage_note=_rp.strip_ids(manifest["coverage_note"]),
        spans_by_locator=spans_by_locator,
        claim_by_locator=claim_by_locator,
    )
