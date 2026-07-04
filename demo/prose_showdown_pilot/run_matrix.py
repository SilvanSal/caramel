"""v2 fix-validation matrix runner (plan WS3).

  python demo/prose_showdown_pilot/run_matrix.py gaalas_21_v2 freeze
  python demo/prose_showdown_pilot/run_matrix.py gaalas_21_v2 phaseE
  python demo/prose_showdown_pilot/run_matrix.py gaalas_21_v2 collect

Arms (N=5 each, single-shot tool-less attested subjects):
  A-ctx   task-ctx.md, no packet          - R1: was v1 an ambiguity artifact?
  C-ctx   task-ctx.md + v1 flat packet    - context x old packet
  C2      task.md     + adjudicated packet- R2 effect alone (bare task)
  C2-ctx  task-ctx.md + adjudicated packet- combined fix

Behavior: outputs are scored by score.py; additionally any run whose code or response
contains an explicit `ASSUMPTION` marker is tagged assumption_flagged (R5 metric:
silent-residual -> flagged conversion).
"""
from __future__ import annotations

import hashlib
import json
import re
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEMO = HERE.parent
ROOT = DEMO.parent
RUNNER = DEMO / "_protocol" / "subject_api_runner.py"
CANARY = "peach-nebula-8113"
N = 5

# arm name -> (runner arm, task file)
MATRIX = {
    "A-ctx": ("A", "task-ctx.md"),
    "C-ctx": ("C", "task-ctx.md"),
    "C2": ("C2", "task.md"),
    "C2-ctx": ("C2", "task-ctx.md"),
}

FROZEN = [
    "experiment/task.md",
    "experiment/task-ctx.md",
    "experiment/arm-C-context.md",
    "experiment/arm-C2-context.md",
    "experiment/score.py",
    "manifests/slice.md",
    "manifests/slice-v2.md",
    "README.md",
    "sources/S-001-band-to-band-optical-transitions.md",
    "sources/S-002-electron-and-hole-concentrations.md",
    "sources/S-003-optical-gain-in-semiconductors.md",
    "sources/S-004-spontaneous-emission-in-semiconductors.md",
]


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def check_freeze(cdir: Path) -> dict:
    lock = json.loads((cdir / "experiment" / "freeze.lock").read_text(encoding="utf-8"))
    drift = [rel for rel, h in lock["artifacts"].items() if sha(cdir / rel) != h]
    if drift:
        raise SystemExit(f"FROZEN ARTIFACT DRIFT - aborting: {drift}")
    print("freeze check ok")
    return lock


def run_subject(candidate: str, matrix_arm: str, run_id: str) -> Path:
    runner_arm, task_file = MATRIX[matrix_arm]
    out_dir = HERE / candidate / "experiment" / "subject-api-runs" / matrix_arm / run_id
    r = subprocess.run(
        [sys.executable, str(RUNNER), f"prose_showdown_pilot/{candidate}", runner_arm, run_id,
         "--provider", "deepseek", "--model", "deepseek-v4-pro", "--max-output-tokens", "3000",
         "--task-file", task_file, "--out-dir", str(out_dir)],
        capture_output=True, text=True, cwd=ROOT,
    )
    if r.returncode != 0:
        raise RuntimeError(f"runner failed {matrix_arm}/{run_id}: {r.stdout[-400:]} {r.stderr[-400:]}")
    return out_dir


def score_run(cdir: Path, out_dir: Path) -> dict:
    r = subprocess.run([sys.executable, str(cdir / "experiment" / "score.py"), str(out_dir / "output.py")],
                       capture_output=True, text=True, cwd=ROOT)
    lines = [ln for ln in r.stdout.strip().splitlines() if ln.strip()]
    outcome = lines[-1] if lines else f"crash (scorer failed: {r.stderr[-200:]})"
    resp = (out_dir / "response.txt").read_text(encoding="utf-8", errors="replace")
    code = (out_dir / "output.py").read_text(encoding="utf-8", errors="replace")
    att = json.loads((out_dir / "attestation.json").read_text(encoding="utf-8"))
    return {
        "run_dir": str(out_dir.relative_to(ROOT)),
        "outcome": outcome,
        "assumption_flagged": bool(re.search(r"ASSUMPTION", code) or re.search(r"ASSUMPTION", resp)),
        "canary_hit": CANARY in resp or "F-ga21-" in resp,
        "bundle_sha256": att["bundle_sha256"],
        "tools": att["tools"],
        "session": att["session"],
    }


def main() -> int:
    candidate, mode = sys.argv[1], sys.argv[2]
    cdir = HERE / candidate

    if mode == "freeze":
        lock = {
            "frozen_at": datetime.now(timezone.utc).isoformat(),
            "git_head": subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True, cwd=ROOT).stdout.strip(),
            "artifacts": {rel: sha(cdir / rel) for rel in FROZEN},
            "findings": {p.name: sha(p) for p in sorted((cdir / "findings").glob("F-*.md"))},
        }
        (cdir / "experiment" / "freeze.lock").write_text(json.dumps(lock, indent=2) + "\n", encoding="utf-8")
        print(f"freeze.lock written ({len(lock['artifacts'])} artifacts)")
        return 0

    if mode == "phaseE":
        check_freeze(cdir)
        for arm in MATRIX:
            for i in range(1, N + 1):
                out_dir = run_subject(candidate, arm, f"E-{i}")
                rec = score_run(cdir, out_dir)
                print(f"{arm}/{i}: {rec['outcome'][:70]}  assume={rec['assumption_flagged']} canary={rec['canary_hit']}")
        return 0

    if mode == "collect":
        lock = check_freeze(cdir)
        runs, counts, assume_counts, canary_any = [], {}, {}, False
        for arm in MATRIX:
            k = a = 0
            for i in range(1, N + 1):
                out_dir = cdir / "experiment" / "subject-api-runs" / arm / f"E-{i}"
                if not out_dir.exists():
                    continue
                rec = score_run(cdir, out_dir)
                rec.update({"arm": arm, "phase": "E", "run_id": f"E-{i}"})
                canary_any |= rec["canary_hit"]
                k += rec["outcome"] == "correct"
                a += rec["assumption_flagged"]
                runs.append(rec)
            counts[arm] = f"{k}/{N}"
            assume_counts[arm] = f"{a}/{N}"
        results = {
            "candidate": f"prose_showdown_pilot/{candidate}",
            "subject_model": "deepseek-v4-pro",
            "build_model": "deepseek-v4-pro",
            "protocol_version": "4-pilot-matrix",
            "retrieval_level": "L1",
            "gold_class": "independent-artifact (SciCode test_data.h5)",
            "claim_class": "fix-validation matrix; effect sizes only",
            "arm_c2_packet_sha256": lock["artifacts"]["experiment/arm-C2-context.md"],
            "canary_hit_any": canary_any,
            "counts": counts,
            "assumption_flagged": assume_counts,
            "runs": runs,
        }
        (cdir / "experiment" / "results.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
        print(json.dumps({"counts": counts, "assumption_flagged": assume_counts}, indent=1))
        print("canary_hit_any:", canary_any)
        return 0

    raise SystemExit(f"unknown mode {mode}")


if __name__ == "__main__":
    raise SystemExit(main())
