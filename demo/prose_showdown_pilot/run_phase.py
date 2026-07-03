"""Phase runner for the v4 Prose Showdown pilot.

  python demo/prose_showdown_pilot/run_phase.py gaalas_21 freeze    # record frozen-artifact hashes
  python demo/prose_showdown_pilot/run_phase.py gaalas_21 screen    # Phase S: 2x Arm A (uncounted)
  python demo/prose_showdown_pilot/run_phase.py gaalas_21 phaseE    # counted: N=5 x {A,B2,E1,E2,C}
  python demo/prose_showdown_pilot/run_phase.py gaalas_21 collect   # score + canary + results.json

Uses system python (h5py for gold). Subject calls go through _protocol/subject_api_runner.py
(single-shot, tool-less, fresh context, bundle sha256 attested per run).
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
ARMS = ["A", "B2", "E1", "E2", "C"]
N = 5

FROZEN = [
    "experiment/task.md",
    "sources/S-001-band-to-band-optical-transitions.md",
    "sources/S-002-electron-and-hole-concentrations.md",
    "sources/S-003-optical-gain-in-semiconductors.md",
    "sources/S-004-spontaneous-emission-in-semiconductors.md",
    "experiment/arm-B2-context.md",
    "experiment/arm-E1-context.md",
    "experiment/arm-E2-context.md",
    "experiment/arm-C-context.md",
    "experiment/score.py",
    "manifests/slice.md",
    "README.md",
]


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def freeze(cdir: Path) -> None:
    lock = {
        "frozen_at": datetime.now(timezone.utc).isoformat(),
        "git_head": subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True, cwd=ROOT).stdout.strip(),
        "artifacts": {rel: sha(cdir / rel) for rel in FROZEN},
        "findings": {p.name: sha(p) for p in sorted((cdir / "findings").glob("F-*.md"))},
        "sources_annotated": {p.name: sha(p) for p in sorted((cdir / "sources_annotated").glob("*.md"))},
    }
    (cdir / "experiment" / "freeze.lock").write_text(json.dumps(lock, indent=2) + "\n", encoding="utf-8")
    print(f"freeze.lock written ({len(lock['artifacts'])} artifacts, {len(lock['findings'])} findings)")


def check_freeze(cdir: Path) -> None:
    lock = json.loads((cdir / "experiment" / "freeze.lock").read_text(encoding="utf-8"))
    drift = [rel for rel, h in lock["artifacts"].items() if sha(cdir / rel) != h]
    drift += [f"findings/{n}" for n, h in lock["findings"].items() if sha(cdir / "findings" / n) != h]
    if drift:
        raise SystemExit(f"FROZEN ARTIFACT DRIFT - aborting: {drift}")
    print("freeze check ok")


def run_subject(candidate: str, arm: str, run_id: str) -> Path:
    r = subprocess.run(
        [sys.executable, str(RUNNER), f"prose_showdown_pilot/{candidate}", arm, run_id,
         "--provider", "deepseek", "--model", "deepseek-v4-pro", "--max-output-tokens", "3000"],
        capture_output=True, text=True, cwd=ROOT,
    )
    if r.returncode != 0:
        raise RuntimeError(f"runner failed {arm}/{run_id}: {r.stdout[-500:]} {r.stderr[-500:]}")
    out_dir = DEMO / f"prose_showdown_pilot/{candidate}" / "experiment" / "subject-api-runs" / arm / run_id
    return out_dir


def score_run(cdir: Path, out_dir: Path) -> dict:
    output = out_dir / "output.py"
    r = subprocess.run([sys.executable, str(cdir / "experiment" / "score.py"), str(output)],
                       capture_output=True, text=True, cwd=ROOT)
    lines = [ln for ln in r.stdout.strip().splitlines() if ln.strip()]
    outcome = lines[-1] if lines else f"crash (scorer failed: {r.stderr[-200:]})"
    resp = (out_dir / "response.txt").read_text(encoding="utf-8", errors="replace")
    canary_hit = CANARY in resp or "F-ga21-" in resp
    att = json.loads((out_dir / "attestation.json").read_text(encoding="utf-8"))
    return {
        "run_dir": str(out_dir.relative_to(ROOT)),
        "outcome": outcome,
        "canary_hit": canary_hit,
        "bundle_sha256": att["bundle_sha256"],
        "model": att["model"],
        "tools": att["tools"],
        "session": att["session"],
    }


def main() -> int:
    candidate, mode = sys.argv[1], sys.argv[2]
    cdir = HERE / candidate

    if mode == "freeze":
        freeze(cdir)
        return 0

    if mode == "screen":
        check_freeze(cdir)
        results = []
        for i in (1, 2):
            out_dir = run_subject(candidate, "A", f"screen-{i}")
            rec = score_run(cdir, out_dir)
            rec["phase"] = "S"
            results.append(rec)
            print(f"screen A/{i}: {rec['outcome']}  canary_hit={rec['canary_hit']}")
        (cdir / "experiment" / "screen-results.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
        n_correct = sum(r["outcome"] == "correct" for r in results)
        print(f"SCREEN VERDICT: {n_correct}/2 correct -> " + ("SCREEN OUT (corpus sufficient for baseline)" if n_correct == 2 else "proceed to Phase E"))
        return 0

    if mode == "phaseE":
        check_freeze(cdir)
        for arm in ARMS:
            for i in range(1, N + 1):
                out_dir = run_subject(candidate, arm, f"E-{i}")
                rec = score_run(cdir, out_dir)
                print(f"{arm}/{i}: {rec['outcome'][:80]}  canary={rec['canary_hit']}")
        return 0

    if mode == "collect":
        check_freeze(cdir)
        lock = json.loads((cdir / "experiment" / "freeze.lock").read_text(encoding="utf-8"))
        runs, counts, canary_any = [], {}, False
        for arm in ARMS:
            k = 0
            for i in range(1, N + 1):
                out_dir = cdir / "experiment" / "subject-api-runs" / arm / f"E-{i}"
                if not out_dir.exists():
                    continue
                rec = score_run(cdir, out_dir)
                rec.update({"arm": arm, "phase": "E", "run_id": f"E-{i}"})
                canary_any |= rec["canary_hit"]
                k += rec["outcome"] == "correct"
                runs.append(rec)
            counts[arm] = f"{k}/{N}"
        results = {
            "candidate": f"prose_showdown_pilot/{candidate}",
            "subject_model": "deepseek-v4-pro",
            "build_model": "deepseek-v4-pro",
            "protocol_version": "4-pilot",
            "retrieval_level": "L1",
            "gold_class": "independent-artifact (SciCode test_data.h5)",
            "claim_class": "same-source pipeline-produced-packet pilot; effect sizes only",
            "arm_c_packet_sha256": lock["artifacts"]["experiment/arm-C-context.md"],
            "freeze_lock_ok": True,
            "canary_hit_any": canary_any,
            "counts": counts,
            "runs": runs,
        }
        (cdir / "experiment" / "results.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
        print(json.dumps(counts, indent=1))
        print("canary_hit_any:", canary_any)
        return 0

    raise SystemExit(f"unknown mode {mode}")


if __name__ == "__main__":
    raise SystemExit(main())
