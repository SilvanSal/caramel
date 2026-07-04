"""v3 right-way quarantine matrix runner (P3-S03 plan WS5).

  python demo/prose_showdown_pilot/gaalas_21_v3/experiment/run_matrix_v3.py freeze
  python demo/prose_showdown_pilot/gaalas_21_v3/experiment/run_matrix_v3.py phaseR
  python demo/prose_showdown_pilot/gaalas_21_v3/experiment/run_matrix_v3.py collect

Arms (N=5 each, single-shot tool-less attested subjects, bare task.md):
  D  correct human adjudication, no procedure   - R2 success side (coverage incomplete)
  E  D's bindings + procedure claim F-ga21-047  - R3 outcome (coverage complete)
  F  same claims incl. procedure, flat packet   - E-F isolates quarantine's marginal value

Outputs scored by score.py; any run whose code or response contains an explicit
ASSUMPTION marker is tagged assumption_flagged. Canary: token in score.py plus the
finding-id contamination check (packets contain no F-ga21- ids by construction).
"""
from __future__ import annotations

import hashlib
import json
import re
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

CAND = Path(__file__).resolve().parents[1]
DEMO = CAND.parents[1]
ROOT = DEMO.parent
RUNNER = DEMO / "_protocol" / "subject_api_runner.py"
CANDIDATE = f"prose_showdown_pilot/{CAND.name}"
CANARY = "peach-nebula-8113"
N = 5

ARMS = ["D", "E", "F"]

FROZEN = [
    "experiment/task.md",
    "experiment/score.py",
    "experiment/build_packet_v3.py",
    "experiment/arm-D-context.md",
    "experiment/arm-E-context.md",
    "experiment/arm-F-context.md",
    "manifests/slice-D.md",
    "manifests/slice-E.md",
    "manifests/slice-F.md",
    "README.md",
    "sources/S-001-band-to-band-optical-transitions.md",
    "sources/S-002-electron-and-hole-concentrations.md",
    "sources/S-003-optical-gain-in-semiconductors.md",
    "sources/S-004-spontaneous-emission-in-semiconductors.md",
]


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def check_freeze() -> dict:
    lock = json.loads((CAND / "experiment" / "freeze.lock").read_text(encoding="utf-8"))
    drift = [rel for rel, h in lock["artifacts"].items() if sha(CAND / rel) != h]
    drift += [name for name, h in lock["findings"].items() if sha(CAND / "findings" / name) != h]
    if drift:
        raise SystemExit(f"FROZEN ARTIFACT DRIFT - aborting: {drift}")
    print("freeze check ok")
    return lock


def run_subject(arm: str, run_id: str) -> Path:
    out_dir = CAND / "experiment" / "subject-api-runs" / arm / run_id
    r = subprocess.run(
        [sys.executable, str(RUNNER), CANDIDATE, arm, run_id,
         "--provider", "deepseek", "--model", "deepseek-v4-pro", "--max-output-tokens", "3000",
         "--task-file", "task.md", "--out-dir", str(out_dir)],
        capture_output=True, text=True, cwd=ROOT,
    )
    if r.returncode != 0:
        raise RuntimeError(f"runner failed {arm}/{run_id}: {r.stdout[-400:]} {r.stderr[-400:]}")
    return out_dir


def score_run(out_dir: Path) -> dict:
    r = subprocess.run([sys.executable, str(CAND / "experiment" / "score.py"), str(out_dir / "output.py")],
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
    mode = sys.argv[1]

    if mode == "freeze":
        lock = {
            "frozen_at": datetime.now(timezone.utc).isoformat(),
            "git_head": subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True, cwd=ROOT).stdout.strip(),
            "artifacts": {rel: sha(CAND / rel) for rel in FROZEN},
            "findings": {p.name: sha(p) for p in sorted((CAND / "findings").glob("F-*.md"))},
        }
        (CAND / "experiment" / "freeze.lock").write_text(json.dumps(lock, indent=2) + "\n", encoding="utf-8")
        print(f"freeze.lock written ({len(lock['artifacts'])} artifacts, {len(lock['findings'])} findings)")
        return 0

    if mode == "phaseR":
        check_freeze()
        for arm in ARMS:
            for i in range(1, N + 1):
                out_dir = run_subject(arm, f"R-{i}")
                rec = score_run(out_dir)
                print(f"{arm}/{i}: {rec['outcome'][:70]}  assume={rec['assumption_flagged']} canary={rec['canary_hit']}")
        return 0

    if mode == "collect":
        lock = check_freeze()
        runs, counts, assume_counts, canary_any = [], {}, {}, False
        for arm in ARMS:
            k = a = 0
            for i in range(1, N + 1):
                out_dir = CAND / "experiment" / "subject-api-runs" / arm / f"R-{i}"
                if not out_dir.exists():
                    continue
                rec = score_run(out_dir)
                rec.update({"arm": arm, "phase": "R", "run_id": f"R-{i}"})
                canary_any |= rec["canary_hit"]
                k += rec["outcome"] == "correct"
                a += rec["assumption_flagged"]
                runs.append(rec)
            counts[arm] = f"{k}/{N}"
            assume_counts[arm] = f"{a}/{N}"
        results = {
            "candidate": CANDIDATE,
            "subject_model": "deepseek-v4-pro",
            "build_model": "deepseek-v4-pro",
            "protocol_version": "4-pilot-matrix-v3",
            "retrieval_level": "L1",
            "gold_class": "independent-artifact (SciCode test_data.h5)",
            "claim_class": "mechanism validation; adjudication oracle-informed; effect sizes only",
            "arm_packet_sha256": {arm: lock["artifacts"][f"experiment/arm-{arm}-context.md"] for arm in ARMS},
            "canary_hit_any": canary_any,
            "counts": counts,
            "assumption_flagged": assume_counts,
            "runs": runs,
        }
        (CAND / "experiment" / "results.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
        print(json.dumps({"counts": counts, "assumption_flagged": assume_counts}, indent=1))
        print("canary_hit_any:", canary_any)
        return 0

    raise SystemExit(f"unknown mode {mode}")


if __name__ == "__main__":
    raise SystemExit(main())
