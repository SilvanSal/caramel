"""Build-side artifact generation for the v4 Prose Showdown pilot.

Generates the frozen arm artifacts with the SAME build model (amendment #1):
  b2       task.md + sources -> arm-B2-context.md   (B2-PROMPT.md, model's own notes)
  e1       task.md + sources -> arm-E1-context.md   (E1-PROMPT.md, uncapped expert briefing)
  extract  sources ONLY      -> extraction-raw.yaml (EXTRACT-PROMPT.md, task-blind)

Every call is single-shot, tool-less, fresh-context. The verbatim response is saved with a
sha256 + meta record. Outputs are frozen after generation - never edited.

Usage: python demo/prose_showdown_pilot/build_side.py <candidate> b2|e1|extract
"""
from __future__ import annotations

import hashlib
import json
import sys
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEMO = HERE.parent
sys.path.insert(0, str(DEMO / "_protocol"))
from subject_api_runner import load_dotenv, post_json, read_text, sha256_text  # noqa: E402

DEEPSEEK_CHAT_URL = "https://api.deepseek.com/chat/completions"
BUILD_MODEL = "deepseek-v4-pro"  # same model for B2, E1, extraction (amendment #1)


def prompt_body(path: Path) -> str:
    text = read_text(path)
    start = text.index("----- PROMPT -----") + len("----- PROMPT -----")
    end = text.index("----- END PROMPT -----")
    return text[start:end].strip()


def sources_bundle(candidate_dir: Path) -> str:
    parts = []
    for p in sorted((candidate_dir / "sources").glob("*.md")):
        parts.append(f"----- BEGIN sources/{p.name} -----\n{read_text(p)}\n----- END sources/{p.name} -----")
    return "\n\n".join(parts)


def main() -> int:
    import os

    load_dotenv(DEMO.parent / ".env")
    candidate, kind = sys.argv[1], sys.argv[2]
    candidate_dir = HERE / candidate
    exp_dir = candidate_dir / "experiment"
    api_key = os.environ["DEEPSEEK_API_KEY"]

    if kind == "b2":
        meta_prompt = prompt_body(DEMO / "_protocol" / "B2-PROMPT.md")
        payload_input = f"{meta_prompt}\n\n----- BEGIN task.md -----\n{read_text(exp_dir / 'task.md')}\n----- END task.md -----\n\n{sources_bundle(candidate_dir)}"
        out_name = "arm-B2-context.md"
        header = "# Arm B2 context (model-authored notes, same-source; generated, frozen)\n"
        max_tokens = 4000
    elif kind == "e1":
        meta_prompt = prompt_body(DEMO / "_protocol" / "E1-PROMPT.md")
        payload_input = f"{meta_prompt}\n\n----- BEGIN task.md -----\n{read_text(exp_dir / 'task.md')}\n----- END task.md -----\n\n{sources_bundle(candidate_dir)}"
        out_name = "arm-E1-context.md"
        header = "# Arm E1 context (uncapped expert-prose briefing, same build model; generated, frozen)\n"
        max_tokens = 6000
    elif kind == "extract":
        meta_prompt = prompt_body(DEMO / "_protocol" / "EXTRACT-PROMPT.md")
        payload_input = f"{meta_prompt}\n\n{sources_bundle(candidate_dir)}"  # TASK-BLIND: no task.md
        out_name = "extraction-raw.yaml"
        header = ""
        max_tokens = 8000
    elif kind == "select":
        # R2 applicability adjudication: task (BARE) + routed claim list ONLY — no sources,
        # no gold, no scorer. Claim list = the frozen flat packet (exactly what route emitted).
        meta_prompt = prompt_body(DEMO / "_protocol" / "SELECT-PROMPT.md")
        claims = read_text(exp_dir / "arm-C-context.md")
        payload_input = (
            f"{meta_prompt}\n\n----- BEGIN task.md -----\n{read_text(exp_dir / 'task.md')}\n"
            f"----- END task.md -----\n\n----- BEGIN routed claims -----\n{claims}\n----- END routed claims -----"
        )
        out_name = "selection-raw.yaml"
        header = ""
        max_tokens = 2000
    elif kind == "gapfill":
        # Gap-filling rung 1 (targeted re-read, specs/knowledge-core/gap-filling.md): the gap
        # question + raw sources ONLY — no task, no gold, no scorer. Reads the first gap from
        # experiment/gapfill/gaps.json (written by `caramel packet --gaps-out`).
        meta_prompt = prompt_body(DEMO / "_protocol" / "GAPFILL-PROMPT.md")
        gaps = json.loads(read_text(exp_dir / "gapfill" / "gaps.json"))
        question = gaps["gaps"][0]["question"]
        payload_input = (
            f"{meta_prompt}\n\n----- BEGIN gap question -----\n{question}\n"
            f"----- END gap question -----\n\n{sources_bundle(candidate_dir)}"
        )
        out_name = "gapfill-raw.yaml"
        header = ""
        max_tokens = 2000
    else:
        raise SystemExit(f"unknown kind: {kind}")

    payload = {
        "model": BUILD_MODEL,
        "messages": [{"role": "user", "content": payload_input}],
        "stream": False,
        "max_tokens": max_tokens,
        "thinking": {"type": "disabled"},
    }
    response = post_json(DEEPSEEK_CHAT_URL, payload, api_key, timeout=600)
    text = response["choices"][0]["message"]["content"]

    if kind in ("b2", "e1"):
        body = (
            f"{header}\n"
            f"Generated: {datetime.now(timezone.utc).isoformat()}  model: {BUILD_MODEL}\n"
            f"Meta-prompt: _protocol/{'B2' if kind == 'b2' else 'E1'}-PROMPT.md (verbatim)\n"
            f"Input: task.md + frozen sources/*.md. Never edited after generation.\n\n"
            f"----- BEGIN MODEL OUTPUT -----\n{text.strip()}\n----- END MODEL OUTPUT -----\n"
        )
    else:
        body = text.strip() + "\n"

    if kind == "extract":
        out = candidate_dir / "findings" / out_name
    elif kind == "select":
        out = candidate_dir / "manifests" / out_name
    else:
        out = exp_dir / out_name
    out.write_text(body, encoding="utf-8")

    meta = {
        "kind": kind,
        "model": BUILD_MODEL,
        "created_at": datetime.now(timezone.utc).isoformat(),
        "input_sha256": sha256_text(payload_input),
        "output_sha256": sha256_text(body),
        "output_file": str(out.relative_to(DEMO.parent)),
        "task_blind": kind == "extract",
        "tools": "off",
        "session": "fresh",
    }
    meta_path = out.with_suffix(out.suffix + ".meta.json")
    meta_path.write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(meta, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
