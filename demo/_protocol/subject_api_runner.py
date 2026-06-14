"""Single-shot API subject runner for counted experiments.

This is intentionally not an agent runner. It builds the exact subject bundle for one arm, calls a
single-shot model API with no tools, and writes an evaluator-side attestation. Scoring happens
separately after the returned code is saved.

Required environment, depending on provider:
  OPENAI_API_KEY
  DEEPSEEK_API_KEY

Examples:
  python demo/_protocol/subject_api_runner.py meels_private A 1 --provider deepseek --model deepseek-v4-pro
  python demo/_protocol/subject_api_runner.py meels_private A 1 --provider openai --model gpt-5.5
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
import urllib.error
import urllib.request
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

DEMO = Path(__file__).resolve().parents[1]
ROOT = DEMO.parent
SUBJECT_PROMPT = Path(__file__).with_name("SUBJECT-PROMPT.md")
OPENAI_RESPONSES_URL = "https://api.openai.com/v1/responses"
DEEPSEEK_CHAT_URL = "https://api.deepseek.com/chat/completions"
ALLOWED_ARMS = {"A", "B1", "B2", "C"}
DEFAULT_MODELS = {
    "openai": "gpt-5.5",
    "deepseek": "deepseek-v4-pro",
}


def sha256_text(text: str) -> str:
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8").strip()


def load_dotenv(path: Path) -> None:
    if not path.is_file():
        return
    for raw_line in path.read_text(encoding="utf-8").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        key, value = line.split("=", 1)
        key = key.strip()
        value = value.strip().strip('"').strip("'")
        if key and key not in os.environ:
            os.environ[key] = value


def extract_b2_model_output(path: Path) -> str:
    text = read_text(path)
    match = re.search(
        r"----- BEGIN MODEL OUTPUT -----\s*(.*?)\s*----- END MODEL OUTPUT -----",
        text,
        flags=re.DOTALL,
    )
    if not match:
        raise ValueError(f"B2 context lacks model-output markers: {path}")
    return match.group(1).strip()


def context_for(exp_dir: Path, arm: str) -> tuple[str | None, str | None]:
    if arm == "A":
        return None, None
    if arm == "B1":
        name = "arm-B1-context.md"
        return name, read_text(exp_dir / name)
    if arm == "B2":
        name = "arm-B2-context.md"
        return name, extract_b2_model_output(exp_dir / name)
    if arm == "C":
        name = "arm-C-context.md"
        return name, read_text(exp_dir / name)
    raise ValueError(f"unsupported arm: {arm}")


def build_bundle(candidate: str, arm: str) -> dict[str, Any]:
    if arm not in ALLOWED_ARMS:
        raise ValueError(f"arm must be one of {sorted(ALLOWED_ARMS)}")

    candidate_dir = DEMO / candidate
    exp_dir = candidate_dir / "experiment"
    if not exp_dir.is_dir():
        raise FileNotFoundError(f"no experiment dir: {exp_dir}")

    task_path = exp_dir / "task.md"
    context_name, context_text = context_for(exp_dir, arm)

    parts = [
        ("SUBJECT-PROMPT.md", read_text(SUBJECT_PROMPT)),
        ("task.md", read_text(task_path)),
    ]
    if context_name and context_text is not None:
        parts.append((context_name, context_text))

    bundle = "\n\n".join(f"----- BEGIN {name} -----\n{text}\n----- END {name} -----" for name, text in parts)
    files = [
        {
            "name": name,
            "sha256": sha256_text(text),
            "bytes": len(text.encode("utf-8")),
        }
        for name, text in parts
    ]

    return {
        "candidate": candidate,
        "arm": arm,
        "bundle": bundle,
        "bundle_sha256": sha256_text(bundle),
        "files": files,
        "context_file": context_name,
    }


def extract_output_text(response: dict[str, Any]) -> str:
    if isinstance(response.get("output_text"), str):
        return response["output_text"]

    choices = response.get("choices")
    if isinstance(choices, list) and choices:
        first = choices[0]
        message = first.get("message") if isinstance(first, dict) else None
        if isinstance(message, dict) and isinstance(message.get("content"), str):
            return message["content"]

    chunks: list[str] = []
    for item in response.get("output", []):
        if not isinstance(item, dict):
            continue
        for content in item.get("content", []):
            if not isinstance(content, dict):
                continue
            if isinstance(content.get("text"), str):
                chunks.append(content["text"])
    if chunks:
        return "\n".join(chunks)
    raise ValueError("could not extract text from API response")


def strip_markdown_fence(text: str) -> str:
    stripped = text.strip()
    match = re.fullmatch(r"```(?:python)?\s*(.*?)\s*```", stripped, flags=re.DOTALL)
    return match.group(1).strip() if match else stripped


def post_json(url: str, payload: dict[str, Any], api_key: str, timeout: int) -> dict[str, Any]:
    data = json.dumps(payload).encode("utf-8")
    request = urllib.request.Request(
        url,
        data=data,
        headers={
            "Authorization": f"Bearer {api_key}",
            "Content-Type": "application/json",
        },
        method="POST",
    )
    try:
        with urllib.request.urlopen(request, timeout=timeout) as response:
            return json.loads(response.read().decode("utf-8"))
    except urllib.error.HTTPError as exc:
        body = exc.read().decode("utf-8", errors="replace")
        raise RuntimeError(f"API HTTP {exc.code}: {body}") from exc


def main(argv: list[str]) -> int:
    load_dotenv(ROOT / ".env")

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("candidate")
    parser.add_argument("arm", choices=sorted(ALLOWED_ARMS))
    parser.add_argument("run_id")
    parser.add_argument("--provider", choices=sorted(DEFAULT_MODELS), default=os.environ.get("SUBJECT_PROVIDER", "openai"))
    parser.add_argument("--model")
    parser.add_argument("--out-dir", type=Path)
    parser.add_argument("--timeout", type=int, default=180)
    parser.add_argument("--max-output-tokens", type=int, default=2000)
    parser.add_argument("--dry-run", action="store_true", help="write bundle/request/attestation without calling API")
    args = parser.parse_args(argv[1:])

    model = args.model or os.environ.get("SUBJECT_MODEL") or DEFAULT_MODELS[args.provider]
    api_key_env = "OPENAI_API_KEY" if args.provider == "openai" else "DEEPSEEK_API_KEY"
    api_key = os.environ.get(api_key_env)
    if not api_key and not args.dry_run:
        print(f"{api_key_env} is required unless --dry-run is set", file=sys.stderr)
        return 2

    bundle = build_bundle(args.candidate, args.arm)
    out_dir = args.out_dir or (DEMO / args.candidate / "experiment" / "subject-api-runs" / args.arm / str(args.run_id))
    out_dir.mkdir(parents=True, exist_ok=True)

    if args.provider == "openai":
        api_url = OPENAI_RESPONSES_URL
        payload_kind = "openai.responses.single_shot"
        payload: dict[str, Any] = {
            "model": model,
            "input": bundle["bundle"],
            "tools": [],
            "store": False,
            "max_output_tokens": args.max_output_tokens,
        }
        store: bool | None = False
    else:
        api_url = DEEPSEEK_CHAT_URL
        payload_kind = "openai_compatible.chat_completions.single_shot"
        payload = {
            "model": model,
            "messages": [{"role": "user", "content": bundle["bundle"]}],
            "stream": False,
            "max_tokens": args.max_output_tokens,
            "thinking": {"type": "disabled"},
        }
        store = None

    attestation: dict[str, Any] = {
        "candidate": args.candidate,
        "arm": args.arm,
        "run_id": args.run_id,
        "provider": args.provider,
        "model": model,
        "created_at": datetime.now(timezone.utc).isoformat(),
        "runner": payload_kind,
        "api_url": api_url,
        "bundle_sha256": bundle["bundle_sha256"],
        "files": bundle["files"],
        "context_file": bundle["context_file"],
        "tools": "off",
        "network": "off",
        "session": "fresh",
        "store": store,
        "subject_visible_files": [],
        "request_json_sha256": sha256_text(json.dumps(payload, sort_keys=True, separators=(",", ":"))),
        "dry_run": args.dry_run,
    }

    (out_dir / "bundle.txt").write_text(bundle["bundle"], encoding="utf-8")
    (out_dir / "request.json").write_text(json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    (out_dir / "attestation.json").write_text(json.dumps(attestation, indent=2, sort_keys=True) + "\n", encoding="utf-8")

    if args.dry_run:
        print(f"dry-run wrote {out_dir}")
        print(f"bundle_sha256={bundle['bundle_sha256']}")
        return 0

    response = post_json(api_url, payload, api_key or "", args.timeout)
    response_text = extract_output_text(response)
    output_code = strip_markdown_fence(response_text)

    (out_dir / "response.json").write_text(json.dumps(response, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    (out_dir / "response.txt").write_text(response_text, encoding="utf-8")
    (out_dir / "output.py").write_text(output_code + "\n", encoding="utf-8")

    attestation["response_id"] = response.get("id")
    attestation["output_sha256"] = sha256_text(output_code + "\n")
    (out_dir / "attestation.json").write_text(json.dumps(attestation, indent=2, sort_keys=True) + "\n", encoding="utf-8")

    print(out_dir)
    print(f"bundle_sha256={bundle['bundle_sha256']}")
    print(f"output.py={out_dir / 'output.py'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
