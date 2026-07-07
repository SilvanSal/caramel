"""Counted-run orchestrator for the D2 PageIndex screen (operator-authorized 2026-07-06).

20 counted deepseek-v4-pro calls, FIXED ORDER, N=5 each:
    T1×PAGEINDEX, T6×PAGEINDEX, T8×PAGEINDEX, T8×CARAMEL-v4

For each run it shells out to the FROZEN, unmodified scripts:
    infra/subject_runner.py  → the counted single-shot API call (enforces deepseek-v4-pro),
                               writing bundle/attestation/response/output.c
    score.py                 → compile+Renode+predicate, writing score/result.json

Then it tallies pass/fail, records the canary check on every run, and writes
experiment/results-pageindex.json. Nothing here is scored by anything other than the frozen
score.py.

STOP RULE (verbatim from the task): if the API dies mid-cell, record exactly what ran, report
partial, never re-roll. A non-zero subject_runner exit (or any exception) stops the whole screen;
completed runs are written; nothing is retried.

Use --dry-run FIRST (before the freeze / before any counted call) to validate that every arm
context loads and the bundle builds — subject_runner --dry-run writes bundle+attestation and makes
NO API call.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
MCU = HERE.parent
ROOT = MCU.parent.parent
SUBJECT_RUNNER = HERE / "subject_runner.py"
SCORE = MCU / "score.py"
RUNS_ROOT = MCU / "experiment" / "followup" / "pageindex"
RESULTS = MCU / "experiment" / "results-pageindex.json"

CELLS = [("T1", "PAGEINDEX"), ("T6", "PAGEINDEX"), ("T8", "PAGEINDEX"), ("T8", "CARAMEL-v4")]
N = 5
SUBJECT_MODEL = "deepseek-v4-pro"


def _py() -> str:
    return sys.executable


def run_subject(task: str, arm: str, run_id: str, out_dir: Path, dry_run: bool) -> subprocess.CompletedProcess:
    cmd = [_py(), str(SUBJECT_RUNNER), task, arm, run_id, "--out-dir", str(out_dir)]
    if dry_run:
        cmd.append("--dry-run")
    return subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT), timeout=400)


def run_score(task: str, output_c: Path, score_dir: Path) -> dict:
    cmd = [_py(), str(SCORE), task, str(output_c), "--out-dir", str(score_dir)]
    subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT), timeout=500)
    result_path = score_dir / "result.json"
    return json.loads(result_path.read_text(encoding="utf-8"))


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--dry-run", action="store_true", help="validate bundling only; NO counted API call")
    args = ap.parse_args(argv)

    per_cell: dict[str, dict] = {}
    canary_hits = 0
    total_runs = 0
    stopped = None

    for task, arm in CELLS:
        cell_key = f"{task}:{arm}"
        runs = []
        for i in range(1, N + 1):
            run_id = f"r{i}"
            out_dir = RUNS_ROOT / task / arm / run_id
            out_dir.mkdir(parents=True, exist_ok=True)
            proc = run_subject(task, arm, run_id, out_dir, args.dry_run)
            if proc.returncode != 0:
                stopped = {
                    "cell": cell_key,
                    "run_id": run_id,
                    "returncode": proc.returncode,
                    "stderr_tail": (proc.stderr or "")[-800:],
                }
                runs.append({"run_id": run_id, "status": "not_run_api_error"})
                break
            total_runs += 1
            if args.dry_run:
                runs.append({"run_id": run_id, "status": "dry_run_ok"})
                continue
            score_dir = out_dir / "score"
            result = run_score(task, out_dir / "output.c", score_dir)
            canary = bool(result.get("canary_present"))
            if canary:
                canary_hits += 1
            runs.append(
                {
                    "run_id": run_id,
                    "status": result.get("status"),
                    "predicate_pass": bool(result.get("predicate", {}).get("pass")),
                    "canary_present": canary,
                    "reason": result.get("predicate", {}).get("reason"),
                }
            )
        passes = sum(1 for r in runs if r.get("predicate_pass"))
        completed = sum(1 for r in runs if r.get("status") not in (None, "not_run_api_error"))
        per_cell[cell_key] = {
            "task": task,
            "arm": arm,
            "N": N,
            "completed_runs": completed,
            "passes": passes,
            "tally": f"{passes}/{completed}" if not args.dry_run else f"dry-run {completed}/{N}",
            "runs": runs,
        }
        if stopped:
            break

    payload = {
        "generated_utc": datetime.now(timezone.utc).isoformat(),
        "protocol": "mcu_errata_pageindex_screen_v1",
        "subject_model": SUBJECT_MODEL,
        "dry_run": args.dry_run,
        "order": [f"{t}×{a}" for t, a in CELLS],
        "N_per_cell": N,
        "counted_calls_planned": len(CELLS) * N,
        "counted_calls_made": total_runs if not args.dry_run else 0,
        "canary": {"scanned_runs": total_runs, "hits": canary_hits, "clean": canary_hits == 0},
        "stopped_early": stopped,
        "cells": per_cell,
    }
    if not args.dry_run:
        RESULTS.write_text(json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    print(json.dumps({k: payload[k] for k in ("dry_run", "counted_calls_made", "canary", "stopped_early")}, indent=2))
    for key, cell in per_cell.items():
        print(f"{key}: {cell['tally']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
