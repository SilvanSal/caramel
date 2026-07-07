"""In-corpus recall backstop for a flagship coverage residual (SciCode-general).

Analogue of demo/mcu_errata/infra/recall_backstop.py with the guarantee preserved and the
PageIndex-tree navigation dropped: these corpora are a handful of small markdown source files, so
the residual + the ingested clean `sources/*.md` are fed directly (gap-filling rung 1, targeted
reread; SELECT/GAPFILL discipline). The model sees ONLY the residual + the sources — never the
task, gold, tests, or background. A FOUND result requires a verbatim contiguous quote from a
source; otherwise NOT_FOUND_IN_CORPUS. It is a PROPOSAL: it writes no findings, packets, or
manifests. Run on every coverage residual before declaring it missing.

    python demo/scicode_flagship/infra/recall_backstop.py dbr_39 "i (imaginary unit)"
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
FLAGSHIP = HERE.parent
DEMO = FLAGSHIP.parent
ROOT = DEMO.parent
sys.path.insert(0, str(DEMO / "_protocol"))
from subject_api_runner import load_dotenv, post_json, read_text, sha256_text  # noqa: E402

DEEPSEEK_URL = "https://api.deepseek.com/chat/completions"
MODEL = "deepseek-v4-pro"

PROMPT = """You are the in-corpus recall backstop for a verified knowledge base.

Use ONLY the source documents below. Do not use outside knowledge, task descriptions, or any
benchmark background. A FOUND answer is allowed ONLY when the sources contain a verbatim contiguous
quote that directly states the residual fact. Otherwise return NOT_FOUND_IN_CORPUS.

Residual (the fact a downstream packet flagged as possibly missing):
{residual}

Source documents:
{sources}

Return ONLY JSON in one of these forms:
{{"outcome": "FOUND", "candidate_fact": "<one sentence>", "quote": "<verbatim contiguous source quote>", "source_id": "<e.g. S-001>", "notes": "<caveat if any>"}}
or
{{"outcome": "NOT_FOUND_IN_CORPUS", "notes": "<why the sources do not state the residual>"}}
"""


def _sources_bundle(problem_dir: Path) -> tuple[str, dict[str, str]]:
    parts, bodies = [], {}
    for p in sorted((problem_dir / "sources").glob("*.md")):
        text = read_text(p)
        parts.append(f"----- BEGIN {p.name} -----\n{text}\n----- END {p.name} -----")
        bodies[p.name] = text
    return "\n\n".join(parts), bodies


def _verbatim(quote: str, bundle_text: str) -> bool:
    return bool(quote.strip()) and " ".join(quote.split()) in " ".join(bundle_text.split())


def run(problem: str, residual: str, out: Path | None = None) -> dict:
    import os

    load_dotenv(ROOT / ".env")
    key = os.environ["DEEPSEEK_API_KEY"]
    problem_dir = FLAGSHIP / problem
    sources_text, _bodies = _sources_bundle(problem_dir)
    prompt = PROMPT.format(residual=residual, sources=sources_text)
    payload = {"model": MODEL, "messages": [{"role": "user", "content": prompt}],
               "stream": False, "max_tokens": 1200, "thinking": {"type": "disabled"}}
    response = post_json(DEEPSEEK_URL, payload, key, timeout=300)
    raw = response["choices"][0]["message"]["content"].strip()
    s = re.sub(r"^```(?:json)?\s*|\s*```$", "", raw, flags=re.DOTALL)
    m = re.search(r"\{.*\}", s, flags=re.DOTALL)
    parsed = json.loads(m.group(0)) if m else {"outcome": "NOT_FOUND_IN_CORPUS", "notes": "unparseable"}
    outcome = str(parsed.get("outcome", "NOT_FOUND_IN_CORPUS"))
    if outcome == "FOUND" and not _verbatim(str(parsed.get("quote", "")), sources_text):
        outcome = "NOT_FOUND_IN_CORPUS"
        parsed["rejected_reason"] = "quote not verbatim in sources"
    result = {
        "schema": "caramel.scicode_flagship.recall_backstop.v1",
        "created_at": datetime.now(timezone.utc).isoformat(),
        "problem": problem, "residual": residual, "residual_sha256": sha256_text(residual),
        "outcome": outcome,
        "candidate": ({"candidate_fact": parsed.get("candidate_fact"), "quote": parsed.get("quote"),
                       "source_id": parsed.get("source_id"), "provenance": "in_corpus_backstop",
                       "status": "candidate_unverified"} if outcome == "FOUND" else None),
        "provenance": {"source": "in_corpus_backstop", "proposal_only": True,
                       "verification_required": True, "model": MODEL,
                       "corpus_boundary": f"exactly {problem}/sources/*.md"},
        "raw_model_output": raw, "usage": response.get("usage"),
    }
    out = out or (problem_dir / "experiment" / f"backstop-{sha256_text(residual)[:10]}.json")
    out.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(json.dumps({"outcome": outcome, "out": str(out.relative_to(ROOT))}, indent=2))
    return result


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("problem")
    ap.add_argument("residual")
    ap.add_argument("--out", type=Path)
    args = ap.parse_args(argv)
    run(args.problem, args.residual, args.out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
