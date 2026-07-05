"""External research rung (gap-filling loop rung 3) — protocol layer, opt-in, BYOK (P5-S05).

Given one gap question, a bounded single-shot research pass proposes a Source (with a
`reliability:` block AND a rejected-source log) + a DRAFT claim citing it with a verbatim quote —
or an honest NOT_FOUND that escalates to ask_expert. This lives in the protocol/demo layer, NOT in
`src/caramel/`: it is the LLM-touching rung, off by default, and requires a user-supplied key.

Containment (the whole point — the gate is unchanged and is the only path to routable):
  - The materialized claim is written `status: draft` with **no** `entailment` verdict, so it is a
    valid Tier-1 finding but NOT verified-eligible. It cannot route until an *independent*
    entailment verification (Tier-3 judge / S07 / human) confirms the quote entails the claim. The
    research rung never self-certifies.
  - A fabricated source is caught by the excerpt floor: the hash is recomputed from the LOCAL
    passage, so a claim citing an absent source/passage is rejected — no source file ⇒ no claim.

`materialize_found` / `escalate_not_found` are pure and offline; the API caller is BYOK and only
runs on explicit opt-in (a key, or `--dry-run` which performs no network).
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
import urllib.request
from dataclasses import dataclass, field
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

import frontmatter
import yaml

from caramel.excerpt import compute_excerpt_hash
from caramel.gate import verify_eligibility
from caramel.graph import build_graph
from caramel.model import Finding
from caramel.validate import validate

_SAFE_SLUG = re.compile(r"^[A-Za-z0-9][A-Za-z0-9._-]*$")
_TIERS = {
    "primary_vendor",
    "standard_body",
    "peer_reviewed",
    "reputable_secondary",
    "community",
    "uncorroborated",
}
DEFAULT_MODELS = {"openai": "gpt-5.5", "deepseek": "deepseek-v4-pro"}
OPENAI_RESPONSES_URL = "https://api.openai.com/v1/responses"
DEEPSEEK_CHAT_URL = "https://api.deepseek.com/chat/completions"
RESEARCH_PROMPT = Path(__file__).with_name("RESEARCH-PROMPT.md")


@dataclass
class MaterializeResult:
    source_id: str
    finding_id: str
    source_path: Path
    claim_path: Path
    validate_ok: bool
    gate_eligible: bool
    gate_items: list[str] = field(default_factory=list)


def _dump(meta: dict, body: str) -> str:
    fm = yaml.safe_dump(meta, sort_keys=False, allow_unicode=True, default_flow_style=False)
    return f"---\n{fm}---\n\n{body}\n"


def _rejected_block(rejected: list[dict]) -> str:
    if not rejected:
        return "## Rejected sources\n\n(none recorded)"
    lines = ["## Rejected sources", ""]
    for entry in rejected:
        lines.append(f"- {entry.get('citation', '(unknown)')}: {entry.get('reason', '(no reason)')}")
    return "\n".join(lines)


def build_research_source(slug: str, source: dict, rejected: list[dict], at: str) -> tuple[str, str]:
    """Return ``(source_id, markdown)`` for the researched Source, with the rejected-source log."""
    tier = source["tier"]
    if tier not in _TIERS:
        raise ValueError(f"tier must be one of {sorted(_TIERS)}: {tier}")
    source_id = f"S-research-{slug}"
    meta = {
        "id": source_id,
        "citation": source["citation"],
        "retrieved_at": at,
        "integrity": "green",
        "source_format": source.get("source_format", "html"),
        "full_text_ingested": False,
        "reliability": {
            "tier": tier,
            "corroborated_by": [],
            "rationale": f"Located by the external research rung on {at}; tier per the source ladder.",
        },
    }
    quote = source["quote"]
    locator = source.get("locator", "p1")
    body = (
        f"Located by the external research rung (opt-in, BYOK) on {at}.\n\n"
        f"{_rejected_block(rejected)}\n\n"
        f"<!-- passage: {locator} -->\n{quote}\n<!-- /passage -->"
    )
    return source_id, _dump(meta, body)


def build_research_claim(
    slug: str, claim_text: str, source_id: str, excerpt_hash: str, locator: str, question: str | None
) -> tuple[str, str]:
    """Return ``(finding_id, markdown)`` for the DRAFT claim — no entailment verdict (unverified)."""
    finding_id = f"F-{slug}"
    meta = {
        "id": finding_id,
        "type": "finding",
        "kind": "evidence",
        "claim_role": "generative",
        "claim": claim_text,
        "verifiable": True,
        "status": "draft",  # research proposes; entailment verification promotes
        "namespace": "build",
        "created_at_graph": datetime.now(timezone.utc).date().isoformat(),
        "supported_by": [
            {"id": source_id, "locator": locator, "excerpt_sha256": excerpt_hash}
        ],
    }
    body = (
        f"Proposed by the external research rung in answer to: {question}\n"
        "DRAFT — pending independent entailment verification before it may be routed."
        if question
        else "Proposed by the external research rung. DRAFT — pending entailment verification."
    )
    return finding_id, _dump(meta, body)


def materialize_found(
    slug: str,
    result: dict,
    *,
    findings_dir: Path | str,
    sources_dir: Path | str,
    at: str,
) -> MaterializeResult:
    """Write the researched Source + draft claim from a `found` result, then run the gate.

    Deterministic and offline. The claim is a valid Tier-1 draft but is reported as
    gate-ineligible (no entailment) — it cannot route until entailment is independently verified.
    Raises ``ValueError`` for an unsafe slug or an out-of-enum tier.
    """
    if not _SAFE_SLUG.match(slug):
        raise ValueError(f"unsafe slug: {slug!r}")
    source = result["source"]
    rejected = result.get("rejected", [])
    findings_dir, sources_dir = Path(findings_dir), Path(sources_dir)
    findings_dir.mkdir(parents=True, exist_ok=True)
    sources_dir.mkdir(parents=True, exist_ok=True)

    source_id, source_md = build_research_source(slug, source, rejected, at)
    source_path = sources_dir / f"{source_id}.md"
    source_path.write_text(source_md, encoding="utf-8", newline="\n")

    locator = source.get("locator", "p1")
    excerpt_hash = compute_excerpt_hash(source["quote"])
    finding_id, claim_md = build_research_claim(
        slug, source["proposed_claim"], source_id, excerpt_hash, locator, result.get("question")
    )
    claim_path = findings_dir / f"{finding_id}.md"
    claim_path.write_text(claim_md, encoding="utf-8", newline="\n")

    finding = Finding(**dict(frontmatter.load(str(claim_path)).metadata))
    v = validate(build_graph(finding), sources_dir)
    gate = verify_eligibility(finding, sources_dir)
    return MaterializeResult(
        source_id=source_id,
        finding_id=finding_id,
        source_path=source_path,
        claim_path=claim_path,
        validate_ok=v.ok,
        gate_eligible=gate.eligible,
        gate_items=gate.failing_items,
    )


def escalate_not_found(result: dict, slug: str, out_dir: Path | str) -> Path:
    """Write an ask_expert escalation for a NOT_FOUND result (no claim is written). Returns path."""
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    question = result.get("escalate_question") or result.get("question") or ""
    entry = {
        "kind": "missing_knowledge",
        "question": question,
        "resolution_options": ["ask_expert"],
        "escalated_from": "external_research",
    }
    path = out_dir / f"escalation-{slug}.json"
    path.write_text(json.dumps(entry, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    return path


# --------------------------------------------------------------------------- #
# BYOK single-shot API caller (opt-in only; --dry-run performs no network).    #
# --------------------------------------------------------------------------- #


def _load_dotenv(path: Path) -> None:
    if not path.is_file():
        return
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        key, value = line.split("=", 1)
        key, value = key.strip(), value.strip().strip('"').strip("'")
        if key and key not in os.environ:
            os.environ[key] = value


def build_bundle(question: str) -> str:
    prompt = RESEARCH_PROMPT.read_text(encoding="utf-8").strip()
    return f"{prompt}\n\n----- GAP QUESTION -----\n{question}\n----- END GAP QUESTION -----"


def main(argv: list[str]) -> int:
    root = Path(__file__).resolve().parents[2]
    _load_dotenv(root / ".env")
    parser = argparse.ArgumentParser(description="External research rung (opt-in, BYOK).")
    parser.add_argument("question", help="The gap question to research.")
    parser.add_argument("slug", help="Filename-safe id component for the emitted artifacts.")
    parser.add_argument("--provider", choices=sorted(DEFAULT_MODELS), default="openai")
    parser.add_argument("--model")
    parser.add_argument("--out-dir", type=Path, default=Path("research-out"))
    parser.add_argument("--timeout", type=int, default=180)
    parser.add_argument("--dry-run", action="store_true", help="write the bundle without an API call")
    args = parser.parse_args(argv[1:])

    bundle = build_bundle(args.question)
    args.out_dir.mkdir(parents=True, exist_ok=True)
    (args.out_dir / "bundle.txt").write_text(bundle, encoding="utf-8", newline="\n")
    if args.dry_run:
        print(f"dry-run wrote {args.out_dir / 'bundle.txt'} (no network)")
        return 0

    model = args.model or DEFAULT_MODELS[args.provider]
    key_env = "OPENAI_API_KEY" if args.provider == "openai" else "DEEPSEEK_API_KEY"
    api_key = os.environ.get(key_env)
    if not api_key:
        print(f"{key_env} required (research rung is opt-in, BYOK). Use --dry-run to inspect the bundle.",
              file=sys.stderr)
        return 2
    if args.provider == "openai":
        url = OPENAI_RESPONSES_URL
        payload: dict[str, Any] = {"model": model, "input": bundle, "tools": [], "store": False}
    else:
        url = DEEPSEEK_CHAT_URL
        payload = {"model": model, "messages": [{"role": "user", "content": bundle}], "stream": False}
    request = urllib.request.Request(
        url,
        data=json.dumps(payload).encode("utf-8"),
        headers={"Authorization": f"Bearer {api_key}", "Content-Type": "application/json"},
        method="POST",
    )
    with urllib.request.urlopen(request, timeout=args.timeout) as response:
        raw = json.loads(response.read().decode("utf-8"))
    (args.out_dir / "response.json").write_text(json.dumps(raw, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(f"wrote {args.out_dir / 'response.json'} — parse the YAML, then materialize via caramel.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
