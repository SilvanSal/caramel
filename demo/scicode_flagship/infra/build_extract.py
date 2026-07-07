"""Task-blind extraction pass for a flagship problem (reuses the frozen EXTRACT-PROMPT).

The extractor sees ONLY the frozen `_protocol/EXTRACT-PROMPT.md` plus the problem's `sources/*.md`
corpus — never the task, the gold, the tests, or any SciCode background (task-blind, sacred).
The verbatim model output is saved to `<problem>/findings/extraction-raw.yaml` with a sha256 meta
record; it is frozen after generation and converted deterministically downstream.

    python demo/scicode_flagship/infra/build_extract.py dbr_39
"""
from __future__ import annotations

import json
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
BUILD_MODEL = "deepseek-v4-pro"  # same model class as the subject; extraction is task-blind


def prompt_body(path: Path) -> str:
    text = read_text(path)
    start = text.index("----- PROMPT -----") + len("----- PROMPT -----")
    end = text.index("----- END PROMPT -----")
    return text[start:end].strip()


def sources_bundle(problem_dir: Path) -> str:
    parts = []
    for p in sorted((problem_dir / "sources").glob("*.md")):
        parts.append(f"----- BEGIN sources/{p.name} -----\n{read_text(p)}\n----- END sources/{p.name} -----")
    return "\n\n".join(parts)


def main() -> int:
    import os

    load_dotenv(ROOT / ".env")
    problem = sys.argv[1]
    problem_dir = FLAGSHIP / problem
    key = os.environ["DEEPSEEK_API_KEY"]

    meta_prompt = prompt_body(DEMO / "_protocol" / "EXTRACT-PROMPT.md")
    payload_input = f"{meta_prompt}\n\n{sources_bundle(problem_dir)}"  # TASK-BLIND: sources only

    payload = {
        "model": BUILD_MODEL,
        "messages": [{"role": "user", "content": payload_input}],
        "stream": False,
        "max_tokens": 8000,
        "thinking": {"type": "disabled"},
    }
    response = post_json(DEEPSEEK_URL, payload, key, timeout=600)
    text = response["choices"][0]["message"]["content"].strip() + "\n"

    out = problem_dir / "findings" / "extraction-raw.yaml"
    out.write_text(text, encoding="utf-8")
    meta = {
        "problem": problem,
        "model": BUILD_MODEL,
        "created_at": datetime.now(timezone.utc).isoformat(),
        "input_sha256": sha256_text(payload_input),
        "output_sha256": sha256_text(text),
        "task_blind": True,
        "tools": "off",
        "session": "fresh",
        "response_id": response.get("id"),
        "usage": response.get("usage"),
    }
    out.with_suffix(".yaml.meta.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(meta, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
