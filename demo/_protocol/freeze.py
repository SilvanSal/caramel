"""Freeze gate (EXPERIMENT-PROTOCOL.md §5).

Between screening (Phase S) and the counted experiment (Phase E), every counted input is frozen so
no artifact can be tuned to the result. `write` records a sha256 of each frozen artifact into
`experiment/freeze.lock`; `check` re-hashes and fails if anything drifted.

Frozen set, per candidate:
  experiment/{task.md, arm-A-context.md, arm-B1-context.md, arm-B2-context.md,
              arm-C-context.md, context-request.md, score.py, results.md}
  findings/*.md, sources/*.md, manifests/*.md

Usage (run via `uv run` so git is reachable):
  python demo/_protocol/freeze.py write <candidate>
  python demo/_protocol/freeze.py check <candidate>
"""
from __future__ import annotations

import datetime as _dt
import hashlib
import json
import subprocess
import sys
from pathlib import Path

DEMO = Path(__file__).resolve().parents[1]

_EXPERIMENT_FILES = [
    "task.md",
    "arm-A-context.md",
    "arm-B1-context.md",
    "arm-B2-context.md",
    "arm-C-context.md",
    "context-request.md",
    "score.py",
    "results.md",
]
_GLOB_DIRS = ["findings", "sources", "manifests"]


def _sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def _frozen_paths(candidate_dir: Path) -> list[Path]:
    paths = [candidate_dir / "experiment" / name for name in _EXPERIMENT_FILES]
    for d in _GLOB_DIRS:
        paths.extend(sorted((candidate_dir / d).glob("*.md")))
    return [p for p in paths if p.is_file()]


def _manifest(candidate_dir: Path) -> dict[str, str]:
    return {
        str(p.relative_to(candidate_dir)).replace("\\", "/"): _sha256(p)
        for p in _frozen_paths(candidate_dir)
    }


def _git_commit() -> str | None:
    try:
        out = subprocess.run(
            ["git", "rev-parse", "HEAD"], cwd=DEMO, capture_output=True, text=True, check=True
        )
        return out.stdout.strip()
    except Exception:  # noqa: BLE001
        return None


def write(candidate_dir: Path) -> int:
    lock = {
        "candidate": candidate_dir.name,
        "frozen_at": _dt.datetime.now(_dt.timezone.utc).isoformat(),
        "git_commit": _git_commit(),
        "files": _manifest(candidate_dir),
    }
    out = candidate_dir / "experiment" / "freeze.lock"
    out.write_text(json.dumps(lock, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(f"[{candidate_dir.name}] froze {len(lock['files'])} artifacts -> {out}")
    return 0


def check(candidate_dir: Path) -> int:
    lock_path = candidate_dir / "experiment" / "freeze.lock"
    if not lock_path.is_file():
        print(f"[{candidate_dir.name}] NO freeze.lock — candidate is not frozen (Phase S only).")
        return 1
    locked = json.loads(lock_path.read_text(encoding="utf-8"))["files"]
    current = _manifest(candidate_dir)
    drift = []
    for rel, sha in locked.items():
        if rel not in current:
            drift.append(f"removed: {rel}")
        elif current[rel] != sha:
            drift.append(f"modified: {rel}")
    for rel in current:
        if rel not in locked:
            drift.append(f"added: {rel}")
    if drift:
        print(f"[{candidate_dir.name}] FROZEN-ARTIFACT DRIFT — Phase E must not proceed:")
        for d in drift:
            print(f"  - {d}")
        return 1
    print(f"[{candidate_dir.name}] OK — all {len(locked)} frozen artifacts match freeze.lock.")
    return 0


def main(argv: list[str]) -> int:
    if len(argv) != 3 or argv[1] not in {"write", "check"}:
        print("usage: freeze.py <write|check> <candidate>")
        return 2
    candidate_dir = DEMO / argv[2]
    if not candidate_dir.is_dir():
        print(f"no such candidate: {candidate_dir}")
        return 2
    return write(candidate_dir) if argv[1] == "write" else check(candidate_dir)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
