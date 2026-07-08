"""F0-C counted-run driver for the +CARAMEL-tc arm (task-conditioned re-selection).

A focused sibling of run_counted.py for the follow-up. Only PINNED problems get a tc cell
(currently just tweezer_32/packet-tc). Same harness, gold, scorer, canary, and freeze discipline;
separate artifacts (freeze-tc.lock, runs-tc/, results-tc.json) so the frozen F0 run is untouched.
The tc packet is delivered in the SAME aid slot the F0 packet/background use (equal-slot).

    python demo/scicode_flagship/infra/run_tc.py freeze
    python demo/scicode_flagship/infra/run_tc.py run
    python demo/scicode_flagship/infra/run_tc.py collect
"""
from __future__ import annotations

import hashlib
import json
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
FLAGSHIP = HERE.parent
SCREEN = FLAGSHIP.parent / "scicode_screen"
ROOT = FLAGSHIP.parents[1]
sys.path.insert(0, str(HERE))

from harness import (  # noqa: E402
    canary_hit, call_subject, load_dotenv, load_problem, score_candidate, strip_fence, subject_prompt,
)

EXP = FLAGSHIP / "experiment"
RUNS = EXP / "runs-tc"
LOCK = EXP / "freeze-tc.lock"
N = 5

# (problem tag, tc packet path relative to FLAGSHIP). Only PINNED problems (ADJUDICATION.md).
TC_CELLS: list[tuple[str, str]] = [("tweezer_32", "tweezer_32/experiment/tc/packet-tc.md")]

FROZEN_INFRA = [HERE / "harness.py", HERE / "build_apply.py", HERE / "validate_grounding.py",
                SCREEN / "screen_test.py", SCREEN / "targets.py"]


def sha_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def do_freeze() -> int:
    h5 = SCREEN / "eval_data" / "test_data.h5"
    lock = {
        "frozen_at_utc": datetime.now(timezone.utc).isoformat(),
        "arm": "CARAMEL-tc",
        "git_head": subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True, cwd=ROOT).stdout.strip(),
        "subject_model": "deepseek-v4-pro",
        "N_per_cell": N,
        "cells": [f"{p}/packet-tc" for p, _ in TC_CELLS],
        "packets": {p: sha_file(FLAGSHIP / rel) for p, rel in TC_CELLS},
        "manifests": {p: sha_file(FLAGSHIP / p / "manifests" / "slice-tc.md") for p, _ in TC_CELLS},
        "frozen_infra": {p.name: sha_file(p) for p in FROZEN_INFRA},
        "gold_h5": {"path": str(h5.relative_to(ROOT)), "bytes": h5.stat().st_size, "sha256": sha_file(h5),
                    "loader_verified": "137/137 vs gold (preflight)"},
        "predictions_sha256": sha_file(EXP / "predictions-tc.json"),
        "adjudication_sha256": sha_file(EXP / "ADJUDICATION.md"),
    }
    LOCK.write_text(json.dumps(lock, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(f"freeze-tc.lock written: {len(lock['packets'])} tc packet(s), git {lock['git_head'][:10]}")
    return 0


def check_freeze() -> dict:
    if not LOCK.is_file():
        raise SystemExit("freeze-tc.lock ABSENT — run `freeze` and commit it before any counted tc call")
    lock = json.loads(LOCK.read_text(encoding="utf-8"))
    drift = [p for (p, rel) in TC_CELLS if sha_file(FLAGSHIP / rel) != lock["packets"].get(p)]
    if drift:
        raise SystemExit(f"FROZEN tc PACKET DRIFT — aborting: {drift}")
    return lock


def do_run() -> int:
    import os

    load_dotenv(ROOT / ".env")
    key = os.environ["DEEPSEEK_API_KEY"]
    check_freeze()
    for tag, rel in TC_CELLS:
        prob = load_problem(tag)
        pkt = (FLAGSHIP / rel).read_text(encoding="utf-8")
        prompt = subject_prompt(prob, "packet", pkt)
        for i in range(1, N + 1):
            out_dir = RUNS / tag / "packet-tc" / f"run-{i}"
            if (out_dir / "score.json").is_file():
                continue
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
                "problem": tag, "arm": "packet-tc", "run": i, "outcome": outcome, "detail": detail,
                "canary_hit": leak, "response_id": resp.get("id"),
                "prompt_sha256": hashlib.sha256(prompt.encode()).hexdigest(),
                "created_at": datetime.now(timezone.utc).isoformat(),
            }, indent=2) + "\n", encoding="utf-8", newline="\n")
            mark = {"correct": "ok ", "silent_residual": ">> "}.get(outcome, "xx ")
            print(f"{mark}{tag}/packet-tc/{i}: {outcome} {detail}{'  CANARY!' if leak else ''}", flush=True)
    return 0


def do_collect() -> int:
    lock = check_freeze()
    counts: dict[str, str] = {}
    canary_any = False
    runs = []
    for tag, _ in TC_CELLS:
        k = 0
        for i in range(1, N + 1):
            sc = RUNS / tag / "packet-tc" / f"run-{i}" / "score.json"
            if not sc.is_file():
                continue
            rec = json.loads(sc.read_text(encoding="utf-8"))
            canary_any |= bool(rec.get("canary_hit"))
            k += rec["outcome"] == "correct"
            runs.append(rec)
        counts[f"{tag}/packet-tc"] = f"{k}/{N}"
    results = {
        "candidate": "scicode_flagship",
        "arm": "CARAMEL-tc (task-conditioned re-selection)",
        "subject_model": lock["subject_model"],
        "gold": "independent SciCode test_data.h5 (137/137 loader-verified), withheld from arm",
        "frozen_git_head": lock["git_head"],
        "canary_hit_any": canary_any,
        "counts": counts,
        "f0_baseline": {"tweezer_32/vanilla": "0/5", "tweezer_32/packet": "0/5", "tweezer_32/background": "5/5"},
        "runs": runs,
    }
    (EXP / "results-tc.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8", newline="\n")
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
    raise SystemExit("usage: run_tc.py freeze|run|collect")


if __name__ == "__main__":
    raise SystemExit(main())
