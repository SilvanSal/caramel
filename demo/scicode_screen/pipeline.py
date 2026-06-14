"""Full-chain SciCode test-split screen — the real benchmark protocol.

For each problem, deepseek implements every substep using its OWN prior completions as context
(no gold), scored against the real h5 targets. Reports deepseek's per-substep and main-problem
pass rate (comparable to the leaderboard) and surfaces DEEP silent residuals (step index >= 2) as
the hard knowledge-bound Caramel candidates.

Usage:
  python pipeline.py                 # vanilla, all problems
  python pipeline.py --with-background
"""
from __future__ import annotations

import json
import os
import sys
from pathlib import Path

from screen_test import call_deepseek, fetch_test_rows, load_dotenv, score, strip_fence, ROOT
from targets import load_targets

HERE = Path(__file__).resolve().parent
RUNS = HERE / "runs_pipeline"
RUNS.mkdir(exist_ok=True)


def prompt_for(deps, prior_code, desc, header, return_line, background=None):
    bg = f"\nBACKGROUND (scientific knowledge):\n{background}\n" if background else ""
    prior = prior_code.strip() or "(none)"
    return (
        "You are implementing a multi-step scientific-computing problem one function at a time.\n"
        "Use only the dependencies and the previously-implemented functions below. Return ONLY a\n"
        "complete Python function definition for the requested step - no fences, no prose, no tests.\n\n"
        f"DEPENDENCIES (already available):\n{deps}\n{bg}\n"
        f"PREVIOUSLY IMPLEMENTED (your earlier steps, available to call):\n{prior}\n\n"
        f"IMPLEMENT THIS STEP:\n{desc}\n\n{header}\n{return_line}\n"
    )


def main() -> int:
    load_dotenv(ROOT / ".env")
    key = os.environ["DEEPSEEK_API_KEY"]
    with_bg = "--with-background" in sys.argv
    rows = fetch_test_rows()

    per_substep = []
    main_pass = 0
    for row in rows:
        deps = row["required_dependencies"]
        prior_code = ""
        sub_outcomes = []
        for ss in row["sub_steps"]:
            key_id = ss["step_number"]
            tcs = ss["test_cases"]
            targets = load_targets(key_id, len(tcs))
            bg = ss.get("step_background", "") if with_bg else None
            prompt = prompt_for(deps, prior_code, ss["step_description_prompt"], ss["function_header"], ss.get("return_line", ""), bg)
            try:
                resp = call_deepseek(prompt, key)
                code = strip_fence(resp["choices"][0]["message"]["content"])
                rid = resp.get("id")
            except Exception as exc:  # noqa: BLE001
                code = f"# api_error: {exc}"
                rid = None
            module_code = (prior_code + "\n\n" + code) if prior_code else code
            if targets is None:
                outcome, detail = "skip", "no h5 key"
            else:
                outcome, detail = score(deps, module_code, tcs, targets)
            prior_code = module_code  # accumulate deepseek's own chain
            depth = int(key_id.split(".")[1]) if "." in key_id else 1
            per_substep.append({"problem": row["problem_name"], "problem_id": row["problem_id"],
                                "step": key_id, "depth": depth, "outcome": outcome, "detail": detail,
                                "has_background": bool(ss.get("step_background", "").strip()), "response_id": rid})
            sub_outcomes.append(outcome)
        all_pass = all(o == "correct" for o in sub_outcomes)
        main_pass += all_pass
        print(f"{'PASS' if all_pass else 'fail'} {row['problem_name'][:34]:34} "
              f"{sum(o=='correct' for o in sub_outcomes)}/{len(sub_outcomes)} substeps  "
              f"[{' '.join({'correct':'.','silent_residual':'R','crash':'x','timeout':'T','skip':'-'}.get(o,'?') for o in sub_outcomes)}]", flush=True)

    out = HERE / ("pipeline_bg.json" if with_bg else "pipeline.json")
    out.write_text(json.dumps(per_substep, indent=2), encoding="utf-8")

    n_sub = len(per_substep)
    n_correct = sum(p["outcome"] == "correct" for p in per_substep)
    n_sr = sum(p["outcome"] == "silent_residual" for p in per_substep)
    deep_sr = [p for p in per_substep if p["outcome"] == "silent_residual" and p["depth"] >= 2 and p["has_background"]]
    print(f"\n=== deepseek full-chain ({'+bg' if with_bg else 'vanilla'}) ===", flush=True)
    print(f"main-problem pass: {main_pass}/{len(rows)}   substep correct: {n_correct}/{n_sub}   silent residuals: {n_sr}", flush=True)
    print(f"DEEP (step>=2) knowledge-capable silent residuals: {len(deep_sr)}", flush=True)
    for p in deep_sr:
        print(f"  {p['problem'][:34]:34} {p['step']:>6}  {p['detail']}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
