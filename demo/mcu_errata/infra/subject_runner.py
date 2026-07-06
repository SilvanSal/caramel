"""Single-shot DeepSeek subject runner for the SAME70 errata qualification screen.

This runner is deliberately narrower than ``demo/_protocol/subject_api_runner.py``. The MCU
benchmark has no same-source full-text section; every subject bundle is:

    SUBJECT-PROMPT.md + tasks/Tn.md + optional arm-contexts/Tn/{RAG,GRAG}.md

The attestation shape mirrors the shared protocol runner so counted runs can be audited with the
same fields: bundle hash, per-file hashes, model, fresh session, tools off, request hash, and the
subject-visible file list.
"""
from __future__ import annotations

import argparse
import importlib.util
import json
import re
import sys
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
MCU = HERE.parent
DEMO = MCU.parent
ROOT = DEMO.parent
PROTOCOL_RUNNER = DEMO / "_protocol" / "subject_api_runner.py"

SUBJECT_PROMPT = MCU / "SUBJECT-PROMPT.md"
TASKS_DIR = MCU / "tasks"
CONTEXTS_DIR = MCU / "arm-contexts"
RUNS_DIR = MCU / "subject-api-runs"
DEEPSEEK_CHAT_URL = "https://api.deepseek.com/chat/completions"
FROZEN_SUBJECT_MODEL = "deepseek-v4-pro"
ALLOWED_ARMS = {"A", "RAG", "GRAG", "CARAMEL", "CARAMEL-v2", "CARAMEL-v3", "GRAG2",
                "CARAMEL-v4", "CARAMEL-v4chk", "CARAMEL-v5", "PAGEINDEX", "CARAMEL-v6",
                "CARAMEL-v7"}
ALLOWED_TASKS = {f"T{i}" for i in range(1, 9)}


def _load_protocol_runner():
    spec = importlib.util.spec_from_file_location("_caramel_subject_api_runner", PROTOCOL_RUNNER)
    if spec is None or spec.loader is None:
        raise RuntimeError(f"cannot load protocol runner: {PROTOCOL_RUNNER}")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


PROTOCOL = _load_protocol_runner()


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8").strip()


def strip_markdown_fence(text: str) -> str:
    stripped = text.strip()
    match = re.fullmatch(r"```(?:c|C)?\s*(.*?)\s*```", stripped, flags=re.DOTALL)
    return match.group(1).strip() if match else stripped


def part_info(name: str, text: str) -> dict[str, Any]:
    return {
        "name": name,
        "sha256": PROTOCOL.sha256_text(text),
        "bytes": len(text.encode("utf-8")),
    }


def context_for(task_id: str, arm: str, contexts_dir: Path) -> tuple[str | None, str | None]:
    if arm == "A":
        return None, None
    path = contexts_dir / task_id / f"{arm}.md"
    if not path.is_file():
        raise FileNotFoundError(f"missing frozen context for {task_id} {arm}: {path}")
    return f"arm-contexts/{task_id}/{arm}.md", read_text(path)


def build_bundle(task_id: str, arm: str, tasks_dir: Path, contexts_dir: Path) -> dict[str, Any]:
    if task_id not in ALLOWED_TASKS:
        raise ValueError(f"task_id must be one of {sorted(ALLOWED_TASKS)}")
    if arm not in ALLOWED_ARMS:
        raise ValueError(f"arm must be one of {sorted(ALLOWED_ARMS)}")

    task_path = tasks_dir / f"{task_id}.md"
    if not task_path.is_file():
        raise FileNotFoundError(f"missing task text: {task_path}")

    parts: list[tuple[str, str]] = [
        ("SUBJECT-PROMPT.md", read_text(SUBJECT_PROMPT)),
        (f"tasks/{task_id}.md", read_text(task_path)),
    ]
    context_name, context_text = context_for(task_id, arm, contexts_dir)
    if context_name and context_text is not None:
        parts.append((context_name, context_text))

    bundle_text = "\n\n".join(
        f"----- BEGIN {name} -----\n{text}\n----- END {name} -----" for name, text in parts
    )
    return {
        "candidate": "mcu_errata",
        "task_id": task_id,
        "arm": arm,
        "bundle": bundle_text,
        "bundle_mode": "mcu-context-only",
        "bundle_sha256": PROTOCOL.sha256_text(bundle_text),
        "files": [part_info(name, text) for name, text in parts],
        "context_file": context_name,
    }


def main(argv: list[str]) -> int:
    PROTOCOL.load_dotenv(ROOT / ".env")

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("task_id", choices=sorted(ALLOWED_TASKS))
    parser.add_argument("arm", choices=sorted(ALLOWED_ARMS))
    parser.add_argument("run_id")
    parser.add_argument("--model", default=FROZEN_SUBJECT_MODEL)
    parser.add_argument("--out-dir", type=Path)
    parser.add_argument("--tasks-dir", type=Path, default=TASKS_DIR)
    parser.add_argument("--contexts-dir", type=Path, default=CONTEXTS_DIR)
    parser.add_argument("--timeout", type=int, default=180)
    parser.add_argument("--max-output-tokens", type=int, default=4096)
    parser.add_argument("--dry-run", action="store_true", help="write bundle/request/attestation without calling API")
    args = parser.parse_args(argv[1:])

    if args.model != FROZEN_SUBJECT_MODEL:
        print(
            f"refusing counted subject model {args.model!r}; frozen model is {FROZEN_SUBJECT_MODEL!r}",
            file=sys.stderr,
        )
        return 2

    api_key = PROTOCOL.os.environ.get("DEEPSEEK_API_KEY")
    if not api_key and not args.dry_run:
        print("DEEPSEEK_API_KEY is required unless --dry-run is set", file=sys.stderr)
        return 2

    bundle = build_bundle(args.task_id, args.arm, args.tasks_dir, args.contexts_dir)
    out_dir = args.out_dir or (RUNS_DIR / args.task_id / args.arm / str(args.run_id))
    out_dir.mkdir(parents=True, exist_ok=True)

    payload: dict[str, Any] = {
        "model": args.model,
        "messages": [{"role": "user", "content": bundle["bundle"]}],
        "stream": False,
        "max_tokens": args.max_output_tokens,
        "thinking": {"type": "disabled"},
    }
    payload_kind = "openai_compatible.chat_completions.single_shot"

    attestation: dict[str, Any] = {
        "candidate": bundle["candidate"],
        "task_id": args.task_id,
        "arm": args.arm,
        "run_id": args.run_id,
        "provider": "deepseek",
        "model": args.model,
        "created_at": datetime.now(timezone.utc).isoformat(),
        "runner": payload_kind,
        "bundle_mode": bundle["bundle_mode"],
        "api_url": DEEPSEEK_CHAT_URL,
        "bundle_sha256": bundle["bundle_sha256"],
        "files": bundle["files"],
        "context_file": bundle["context_file"],
        "tools": "off",
        "network": "off",
        "session": "fresh",
        "store": None,
        "subject_visible_files": [file_info["name"] for file_info in bundle["files"]],
        "request_json_sha256": PROTOCOL.sha256_text(json.dumps(payload, sort_keys=True, separators=(",", ":"))),
        "dry_run": args.dry_run,
    }

    (out_dir / "bundle.txt").write_text(bundle["bundle"], encoding="utf-8", newline="\n")
    (out_dir / "request.json").write_text(json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    (out_dir / "attestation.json").write_text(
        json.dumps(attestation, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
        newline="\n",
    )

    if args.dry_run:
        print(f"dry-run wrote {out_dir}")
        print(f"bundle_sha256={bundle['bundle_sha256']}")
        return 0

    response = PROTOCOL.post_json(DEEPSEEK_CHAT_URL, payload, api_key or "", args.timeout)
    response_text = PROTOCOL.extract_output_text(response)
    output_code = strip_markdown_fence(response_text)

    (out_dir / "response.json").write_text(json.dumps(response, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    (out_dir / "response.txt").write_text(response_text, encoding="utf-8", newline="\n")
    (out_dir / "output.c").write_text(output_code + "\n", encoding="utf-8", newline="\n")

    attestation["response_id"] = response.get("id")
    attestation["output_sha256"] = PROTOCOL.sha256_text(output_code + "\n")
    (out_dir / "attestation.json").write_text(
        json.dumps(attestation, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
        newline="\n",
    )

    print(out_dir)
    print(f"bundle_sha256={bundle['bundle_sha256']}")
    print(f"output.c={out_dir / 'output.c'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
