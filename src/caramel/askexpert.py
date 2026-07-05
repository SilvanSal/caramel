"""ask_expert capture path (P5-S04).

Turns one answer to an ask_expert gap question into durable, routable knowledge — never bare
model text. `capture_answer` writes a git-versioned attestation Source (`reliability.tier:
expert_attestation`) whose recorded passage is the expert's own words, plus a claim citing it with
a real excerpt hash. The gate verifies: the claim is written `status: verified` only when
`verify_eligibility` passes, else `draft` with the failing items reported — capture proposes, the
gate never bends.

Pure builders (`build_attestation_source`, `build_answer_claim`) + a thin edge writer. Offline and
deterministic: hashing an answer and writing files is not an LLM call.
"""
from __future__ import annotations

import re
from dataclasses import dataclass, field
from pathlib import Path

import yaml

from caramel.excerpt import compute_excerpt_hash
from caramel.gate import verify_eligibility
from caramel.model import (
    ClaimRole,
    ConfidenceBasis,
    Entailment,
    Finding,
    SupportedBy,
)

# Slug must be a safe filename component — it becomes part of `S-…`/`F-…` file names (path guard).
_SAFE_SLUG = re.compile(r"^[A-Za-z0-9][A-Za-z0-9._-]*$")

# Claim roles the one-shot capture can author. Procedure capture (ordered steps) is a documented
# manual protocol step (F-ga21-047 template), not built here (YAGNI).
_CAPTURE_ROLES = frozenset(
    {ClaimRole.generative, ClaimRole.invariant, ClaimRole.constraint}
)


@dataclass
class CaptureResult:
    source_id: str
    finding_id: str
    source_path: Path
    claim_path: Path
    status: str
    failing_items: list[str] = field(default_factory=list)


def _dump(meta: dict, body: str) -> str:
    """Deterministic frontmatter markdown (insertion-ordered YAML, LF, trailing newline)."""
    fm = yaml.safe_dump(meta, sort_keys=False, allow_unicode=True, default_flow_style=False)
    return f"---\n{fm}---\n\n{body}\n"


def build_attestation_source(slug: str, answer: str, by: str, at: str) -> tuple[str, str]:
    """Return ``(source_id, markdown)`` for the expert-attestation Source recording *answer*."""
    source_id = f"S-expert-{slug}"
    meta = {
        "id": source_id,
        "citation": f"Expert attestation by {by}, {at}",
        "retrieved_at": at,
        "integrity": "green",
        "source_format": "other",
        "full_text_ingested": True,
        "human_checked": True,
        "human_check_reason": "Direct expert attestation captured via ask_expert.",
        "reliability": {
            "tier": "expert_attestation",
            "corroborated_by": [],
            "rationale": f"Answer attested by {by} on {at}.",
        },
    }
    body = f"Expert attestation recorded via ask_expert.\n\n<!-- passage: p1 -->\n{answer}\n<!-- /passage -->"
    return source_id, _dump(meta, body)


def build_answer_claim(
    slug: str,
    claim_text: str,
    source_id: str,
    excerpt_hash: str,
    *,
    role: ClaimRole,
    status: str,
    created_at: str,
    question: str | None,
    by: str,
    at: str,
    rationale: str | None,
) -> tuple[str, str]:
    """Return ``(finding_id, markdown)`` for the draft/verified claim citing the attestation."""
    finding_id = f"F-{slug}"
    meta: dict = {
        "id": finding_id,
        "type": "finding",
        "kind": "evidence",
        "claim_role": role.value,
        "claim": claim_text,
        "verifiable": True,
        "status": status,
        "namespace": "build",
        "created_at_graph": created_at,
        "confidence": "medium",
        "supported_by": [
            {
                "id": source_id,
                "locator": "p1",
                "excerpt_sha256": excerpt_hash,
                "entailment": {"verdict": "support"},
            }
        ],
        "confidence_basis": {
            "aggregate_entailment": "support",
            "source_integrity": "green",
            "evidence_count": 1,
            "contradiction_scan": "none_found",
        },
    }
    if rationale and role in (ClaimRole.invariant, ClaimRole.constraint):
        meta["non_vacuity_rationale"] = rationale
    provenance = f"Attested by {by} on {at}."
    body = (
        f"Captured via ask_expert in answer to: {question}\n{provenance}"
        if question
        else f"Captured via ask_expert.\n{provenance}"
    )
    return finding_id, _dump(meta, body)


def _candidate_finding(
    finding_id: str,
    claim_text: str,
    source_id: str,
    excerpt_hash: str,
    role: ClaimRole,
    created_at: str,
    rationale: str | None,
) -> Finding:
    """Build the in-memory claim as a `verified` candidate for the eligibility gate."""
    return Finding(
        id=finding_id,
        type="finding",
        kind="evidence",
        claim_role=role,
        claim=claim_text,
        verifiable=True,
        status="verified",
        namespace="build",
        created_at_graph=created_at,
        confidence="medium",
        supported_by=[
            SupportedBy(
                id=source_id,
                locator="p1",
                excerpt_sha256=excerpt_hash,
                entailment=Entailment(verdict="support"),
            )
        ],
        confidence_basis=ConfidenceBasis(
            aggregate_entailment="support",
            source_integrity="green",
            evidence_count=1,
            contradiction_scan="none_found",
        ),
        non_vacuity_rationale=rationale if role in (ClaimRole.invariant, ClaimRole.constraint) else None,
    )


def capture_answer(
    slug: str,
    answer: str,
    *,
    by: str,
    at: str,
    findings_dir: Path | str,
    sources_dir: Path | str,
    claim_text: str | None = None,
    question: str | None = None,
    role: ClaimRole = ClaimRole.generative,
    rationale: str | None = None,
) -> CaptureResult:
    """Capture an expert answer as an attestation Source + a gated claim; write both files.

    The claim is written `status: verified` iff it passes `verify_eligibility` against the just-
    written Source, else `status: draft` with the failing items recorded. Deterministic and
    offline. Raises ``ValueError`` for an unsafe slug or an unsupported role.
    """
    if not _SAFE_SLUG.match(slug):
        raise ValueError(f"unsafe slug (must be a filename-safe id component): {slug!r}")
    if role not in _CAPTURE_ROLES:
        raise ValueError(f"capture supports {sorted(r.value for r in _CAPTURE_ROLES)}, not {role.value}")
    findings_dir = Path(findings_dir)
    sources_dir = Path(sources_dir)
    findings_dir.mkdir(parents=True, exist_ok=True)
    sources_dir.mkdir(parents=True, exist_ok=True)

    claim_text = claim_text if claim_text is not None else answer
    excerpt_hash = compute_excerpt_hash(answer)

    source_id, source_md = build_attestation_source(slug, answer, by, at)
    source_path = sources_dir / f"{source_id}.md"
    source_path.write_text(source_md, encoding="utf-8", newline="\n")

    candidate = _candidate_finding(
        f"F-{slug}", claim_text, source_id, excerpt_hash, role, at, rationale
    )
    gate = verify_eligibility(candidate, sources_dir)
    status = "verified" if gate.eligible else "draft"

    finding_id, claim_md = build_answer_claim(
        slug, claim_text, source_id, excerpt_hash,
        role=role, status=status, created_at=at, question=question, by=by, at=at, rationale=rationale,
    )
    claim_path = findings_dir / f"{finding_id}.md"
    claim_path.write_text(claim_md, encoding="utf-8", newline="\n")

    return CaptureResult(
        source_id=source_id,
        finding_id=finding_id,
        source_path=source_path,
        claim_path=claim_path,
        status=status,
        failing_items=gate.failing_items,
    )
