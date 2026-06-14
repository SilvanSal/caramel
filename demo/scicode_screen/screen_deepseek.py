"""Screen vanilla deepseek (no background) on SciCode validation substeps.

For each substep we first confirm the gold validates (screenable); then we ask deepseek
to implement the function with NO step_background (its own knowledge only), with the same
dependencies and previous gold solutions SciCode provides. We classify the output against
gold-derived targets: correct / silent_residual / crash / timeout / skip.

Silent residuals where the missing piece is a fact/convention are the Caramel targets.
"""
from __future__ import annotations

import json
import os
import re
import sys
import urllib.request
from pathlib import Path

from harness2 import evaluate, iter_substeps

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
RUNS = HERE / "runs"
RUNS.mkdir(exist_ok=True)
DEEPSEEK_URL = "https://api.deepseek.com/chat/completions"
MODEL = "deepseek-v4-pro"


def load_dotenv(path: Path) -> None:
    if not path.is_file():
        return
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        k, v = line.split("=", 1)
        if k.strip() and k.strip() not in os.environ:
            os.environ[k.strip()] = v.strip().strip('"').strip("'")


def call_deepseek(prompt: str, key: str, timeout: int = 120) -> dict:
    payload = {
        "model": MODEL,
        "messages": [{"role": "user", "content": prompt}],
        "stream": False,
        "max_tokens": 1800,
        "thinking": {"type": "disabled"},
    }
    req = urllib.request.Request(
        DEEPSEEK_URL,
        data=json.dumps(payload).encode(),
        headers={"Authorization": f"Bearer {key}", "Content-Type": "application/json"},
        method="POST",
    )
    with urllib.request.urlopen(req, timeout=timeout) as r:
        return json.loads(r.read())


def strip_fence(text: str) -> str:
    t = text.strip()
    m = re.search(r"```(?:python)?\s*(.*?)\s*```", t, re.DOTALL)
    return m.group(1).strip() if m else t


def build_prompt(s: dict) -> str:
    prior = "\n\n".join(s["prior_golds"]) if s["prior_golds"] else "(none)"
    return (
        "You are completing ONE function from a scientific-computing problem.\n"
        "Use only the dependencies and previously-defined functions below. Return ONLY a complete\n"
        "Python function definition for the requested function - no markdown fences, no prose, no tests.\n\n"
        f"DEPENDENCIES (already available):\n{s['deps']}\n\n"
        f"PREVIOUSLY IMPLEMENTED FUNCTIONS (you may call these):\n{prior}\n\n"
        f"IMPLEMENT THIS FUNCTION:\n{s['desc']}\n\n{s['function_header']}\n{s['return_line']}\n"
    )


def main() -> int:
    load_dotenv(ROOT / ".env")
    key = os.environ.get("DEEPSEEK_API_KEY")
    if not key:
        print("DEEPSEEK_API_KEY missing", file=sys.stderr)
        return 2

    results = []
    for s in iter_substeps():
        tag = f"{s['problem_name']}_{s['step_number']}"
        # 1) screenability: gold must validate
        gold_outcome, _ = evaluate(s["deps"], s["prior_golds"], s["gold"], s["gold"], s["test_cases"])
        if gold_outcome != "correct":
            results.append({"tag": tag, **_meta(s), "screenable": False, "gold_outcome": gold_outcome, "deepseek_outcome": None})
            print(f"--  {tag:34} non-screenable ({gold_outcome})", flush=True)
            continue
        # 2) vanilla deepseek
        prompt = build_prompt(s)
        try:
            resp = call_deepseek(prompt, key)
            text = resp["choices"][0]["message"]["content"]
            code = strip_fence(text)
        except Exception as exc:  # noqa: BLE001
            results.append({"tag": tag, **_meta(s), "screenable": True, "gold_outcome": gold_outcome, "deepseek_outcome": "api_error", "detail": str(exc)})
            print(f"!!  {tag:34} api_error {exc}", flush=True)
            continue
        (RUNS / f"{tag}.py").write_text(code + "\n", encoding="utf-8")
        outcome, detail = evaluate(s["deps"], s["prior_golds"], s["gold"], code, s["test_cases"])
        results.append({"tag": tag, **_meta(s), "screenable": True, "gold_outcome": gold_outcome,
                        "deepseek_outcome": outcome, "detail": detail, "response_id": resp.get("id")})
        mark = {"correct": "ok ", "silent_residual": ">> ", "crash": "xx ", "timeout": "TO ", "skip": "-- "}.get(outcome, "?? ")
        print(f"{mark}{tag:34} deepseek->{outcome:16} {detail}", flush=True)

    (HERE / "screen_results.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
    sr = [r for r in results if r.get("deepseek_outcome") == "silent_residual"]
    print(f"\n=== {len(sr)} SILENT RESIDUALS (candidate-rich) ===", flush=True)
    for r in sr:
        print(f"  {r['tag']:34} {r['detail']}", flush=True)
    return 0


def _meta(s: dict) -> dict:
    return {"problem_id": s["problem_id"], "step": s["step_number"],
            "desc": s["desc"][:200], "has_background": bool(s["background"].strip()),
            "background": s["background"][:400]}


if __name__ == "__main__":
    raise SystemExit(main())
