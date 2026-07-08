"""Counted-run driver for the F0 flagship (freeze / run / collect).

Fixed cell order: headline problems x {vanilla, packet, background}, then controls x {vanilla,
packet}; N=5 each; 65 counted subject calls total (<= 70 authorized). Gold is withheld from every
arm and applied only by the scorer. Raw per-run artifacts (prompt, response, output.py, score,
attestation) are written under experiment/runs/ and are resumable (an existing scored run is
skipped). A canary scan runs on every output. The freeze.lock must be written (and committed)
BEFORE the first counted call; `run` refuses to start if freeze.lock is absent, and re-checks that
every frozen packet still matches its recorded hash.

    python demo/scicode_flagship/infra/run_counted.py freeze
    python demo/scicode_flagship/infra/run_counted.py run       # all remaining cells, in order
    python demo/scicode_flagship/infra/run_counted.py collect
"""
from __future__ import annotations

import hashlib
import json
import sys
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
FLAGSHIP = HERE.parent
SCREEN = FLAGSHIP.parent / "scicode_screen"
ROOT = FLAGSHIP.parents[1]
sys.path.insert(0, str(HERE))

from harness import (  # noqa: E402
    CONTROLS, HEADLINE, canary_hit, call_subject, load_dotenv, load_problem,
    score_candidate, strip_fence, subject_prompt,
)

EXP = FLAGSHIP / "experiment"
RUNS = EXP / "runs"
LOCK = EXP / "freeze.lock"
N = 5

# Fixed cell order.
CELLS: list[tuple[str, str]] = (
    [(p, arm) for p in HEADLINE for arm in ("vanilla", "packet", "background")]
    + [(p, arm) for p in CONTROLS for arm in ("vanilla", "packet")]
)

FROZEN_FILES = [
    *[f"{p}/experiment/packet.md" for p in (*HEADLINE, *CONTROLS)],
    "experiment/predictions.json",
]
FROZEN_INFRA = [
    FLAGSHIP / "infra" / "harness.py",
    FLAGSHIP / "infra" / "build_apply.py",
    FLAGSHIP / "infra" / "validate_grounding.py",
    SCREEN / "screen_test.py",
    SCREEN / "targets.py",
]


def sha_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def packet_text(problem: str) -> str:
    return (FLAGSHIP / problem / "experiment" / "packet.md").read_text(encoding="utf-8")


def do_freeze() -> int:
    import subprocess

    h5 = SCREEN / "eval_data" / "test_data.h5"
    lock = {
        "frozen_at_utc": datetime.now(timezone.utc).isoformat(),
        "git_head": subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True, cwd=ROOT).stdout.strip(),
        "subject_model": "deepseek-v4-pro",
        "N_per_cell": N,
        "cells": [f"{p}/{a}" for p, a in CELLS],
        "packets": {p: sha_file(FLAGSHIP / p / "experiment" / "packet.md") for p in (*HEADLINE, *CONTROLS)},
        "frozen_files": {rel: sha_file(FLAGSHIP / rel) for rel in FROZEN_FILES},
        "frozen_infra": {p.name: sha_file(p) for p in FROZEN_INFRA},
        "gold_h5": {"path": str(h5.relative_to(ROOT)), "bytes": h5.stat().st_size, "sha256": sha_file(h5),
                    "loader_verified": "137/137 vs gold (preflight)"},
        "env_freeze_sha256": sha_file(FLAGSHIP / "preflight" / "env-freeze.txt"),
    }
    LOCK.write_text(json.dumps(lock, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(f"freeze.lock written: {len(lock['packets'])} packets, git {lock['git_head'][:10]}")
    return 0


def check_freeze() -> dict:
    if not LOCK.is_file():
        raise SystemExit("freeze.lock ABSENT — run `freeze` and commit it before any counted call")
    lock = json.loads(LOCK.read_text(encoding="utf-8"))
    drift = [p for p, h in lock["packets"].items()
             if sha_file(FLAGSHIP / p / "experiment" / "packet.md") != h]
    if drift:
        raise SystemExit(f"FROZEN PACKET DRIFT — aborting: {drift}")
    return lock


def do_run() -> int:
    load_dotenv(ROOT / ".env")
    import os

    key = os.environ["DEEPSEEK_API_KEY"]
    check_freeze()
    problems = {p: load_problem(p) for p in (*HEADLINE, *CONTROLS)}
    for problem, arm in CELLS:
        prob = problems[problem]
        pkt = packet_text(problem) if arm == "packet" else None
        prompt = subject_prompt(prob, arm, pkt)
        for i in range(1, N + 1):
            out_dir = RUNS / problem / arm / f"run-{i}"
            if (out_dir / "score.json").is_file():
                continue  # resumable: already scored
            out_dir.mkdir(parents=True, exist_ok=True)
            resp = call_subject(prompt, key)
            text = resp["choices"][0]["message"]["content"]
            code = strip_fence(text)
            outcome, detail = score_candidate(prob, code)
            leak = canary_hit(text)
            (out_dir / "prompt.txt").write_text(prompt, encoding="utf-8", newline="\n")
            (out_dir / "response.txt").write_text(text, encoding="utf-8", newline="\n")
            (out_dir / "output.py").write_text(code + "\n", encoding="utf-8", newline="\n")
            (out_dir / "score.json").write_text(json.dumps({
                "problem": problem, "arm": arm, "run": i, "outcome": outcome, "detail": detail,
                "canary_hit": leak, "response_id": resp.get("id"),
                "prompt_sha256": hashlib.sha256(prompt.encode()).hexdigest(),
                "created_at": datetime.now(timezone.utc).isoformat(),
            }, indent=2) + "\n", encoding="utf-8", newline="\n")
            mark = {"correct": "ok ", "silent_residual": ">> "}.get(outcome, "xx ")
            print(f"{mark}{problem}/{arm}/{i}: {outcome} {detail}{'  CANARY!' if leak else ''}", flush=True)
    return 0


def do_collect() -> int:
    lock = check_freeze()
    counts: dict[str, str] = {}
    canary_any = False
    runs = []
    for problem, arm in CELLS:
        k = 0
        for i in range(1, N + 1):
            sc = RUNS / problem / arm / f"run-{i}" / "score.json"
            if not sc.is_file():
                continue
            rec = json.loads(sc.read_text(encoding="utf-8"))
            canary_any |= bool(rec.get("canary_hit"))
            k += rec["outcome"] == "correct"
            runs.append(rec)
        counts[f"{problem}/{arm}"] = f"{k}/{N}"
    results = {
        "candidate": "scicode_flagship",
        "subject_model": lock["subject_model"],
        "gold": "independent SciCode test_data.h5 (137/137 loader-verified), withheld from arms",
        "frozen_git_head": lock["git_head"],
        "canary_hit_any": canary_any,
        "counts": counts,
        "runs": runs,
    }
    (EXP / "results.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(json.dumps(counts, indent=2))
    print("canary_hit_any:", canary_any)
    return 0


def main() -> int:
    mode = sys.argv[1] if len(sys.argv) > 1 else ""
    if mode == "freeze":
        return do_freeze()
    if mode == "run":
        return do_run()
    if mode == "collect":
        return do_collect()
    raise SystemExit("usage: run_counted.py freeze|run|collect")


if __name__ == "__main__":
    raise SystemExit(main())
