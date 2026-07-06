"""Generate the D2 PageIndex-screen freeze lock (experiment/freeze-pageindex.lock).

Freezes every input the 20 counted deepseek-v4-pro calls of the PageIndex screen depend on, BEFORE
the first counted call (operator authorization 2026-07-06). Two counted arms:
  - PAGEINDEX (headline)  — native LLM tree + tree-navigation retrieval, T1/T6/T8
  - CARAMEL-v4            — T8 format-symmetry cell (amendment 3)

Hashes (see GLOBS):
  - both arms' frozen contexts (arm-contexts/T{1,6,8}/PAGEINDEX.md, arm-contexts/T8/CARAMEL-v4.md;
    the T1/T6 CARAMEL-v4 comparison packets and the deterministic PAGEINDEX-SAMPLE secondary are
    hashed too so every referenced context is pinned);
  - the native tree workspace + deterministic secondary workspace + both build/render metadata;
  - the renderer scripts (pageindex_native.py, pageindex_baseline.py, render_packet.py) and this
    freeze script;
  - the counted-run harness (infra/subject_runner.py);
  - the FROZEN scorer chain — score.py, predicates/*.py, harness/*, tasks/T*.md, SUBJECT-PROMPT.md,
    knowledge/manifests/*.md, knowledge/findings/F-*.md, extracted/*.txt (sources),
    reference-traces/T*-*.json;
  - the pre-registration (experiment/predictions-pageindex.json, experiment/README.md).

Fail-closed: score.py's sha256 MUST equal the one recorded in experiment/freeze.lock (the original
qualification-screen freeze). If the scorer drifted, this script aborts and no freeze is written.
The pinned PageIndex submodule commit is recorded in the lock metadata (its files are not hashed
individually — the git submodule pin is the reproducibility anchor).
"""
from __future__ import annotations

import hashlib
import json
import sys
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
MCU = ROOT / "demo" / "mcu_errata"
OUT = MCU / "experiment" / "freeze-pageindex.lock"
ORIGINAL_FREEZE = MCU / "experiment" / "freeze.lock"

PAGEINDEX_COMMIT = "f413c66fee0bfbb7291c389333f9cc1adac68d57"

GLOBS = [
    # Counted arm contexts (both arms) + referenced comparison/secondary contexts.
    "arm-contexts/T1/PAGEINDEX.md",
    "arm-contexts/T6/PAGEINDEX.md",
    "arm-contexts/T8/PAGEINDEX.md",
    "arm-contexts/T8/CARAMEL-v4.md",
    "arm-contexts/T1/CARAMEL-v4.md",
    "arm-contexts/T6/CARAMEL-v4.md",
    "arm-contexts/T1/PAGEINDEX-SAMPLE.md",
    "arm-contexts/T6/PAGEINDEX-SAMPLE.md",
    "arm-contexts/T8/PAGEINDEX-SAMPLE.md",
    # Native tree workspace (headline) + deterministic secondary workspace + metadata.
    "infra/pageindex/native-workspace/*.json",
    "infra/pageindex/workspace/*.json",
    "infra/pageindex/build-metadata.json",
    "infra/pageindex/native-render-metadata.json",
    "infra/pageindex/sample-render-metadata.json",
    "infra/pageindex/requirements-pageindex.txt",
    # Renderer + freeze scripts.
    "infra/pageindex_native.py",
    "infra/pageindex_baseline.py",
    "infra/render_packet.py",
    "infra/freeze_lock_pageindex.py",
    # Counted-run harness.
    "infra/subject_runner.py",
    # Frozen scorer chain (must match freeze.lock for score.py; the rest binds the gold).
    "score.py",
    "predicates/*.py",
    "harness/min.ld",
    "harness/run_trace.py",
    "harness/same70_trace.repl",
    "tasks/T*.md",
    "SUBJECT-PROMPT.md",
    "knowledge/manifests/*.md",
    "knowledge/findings/F-*.md",
    "extracted/*.txt",
    "reference-traces/T*-*.json",
    # Pre-registration.
    "experiment/predictions-pageindex.json",
    "experiment/README.md",
]


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def iter_files() -> list[Path]:
    files: dict[str, Path] = {}
    for pattern in GLOBS:
        for path in MCU.glob(pattern):
            if path.is_file():
                files[path.relative_to(ROOT).as_posix()] = path
    return [files[key] for key in sorted(files)]


def verify_scorer_matches_original() -> str:
    """Fail-closed: score.py sha256 must equal the one in experiment/freeze.lock."""
    original = json.loads(ORIGINAL_FREEZE.read_text(encoding="utf-8"))
    recorded = next((f["sha256"] for f in original["files"] if f["path"].endswith("/score.py")), None)
    if recorded is None:
        raise SystemExit("score.py not found in freeze.lock; cannot verify scorer integrity")
    current = sha256(MCU / "score.py")
    if current != recorded:
        raise SystemExit(f"SCORER DRIFT: score.py {current} != freeze.lock {recorded}; aborting freeze")
    return current


def main() -> int:
    scorer_sha = verify_scorer_matches_original()
    OUT.parent.mkdir(parents=True, exist_ok=True)
    files = [
        {
            "path": path.relative_to(ROOT).as_posix(),
            "bytes": path.stat().st_size,
            "sha256": sha256(path),
        }
        for path in iter_files()
    ]
    data = {
        "generated_utc": datetime.now(timezone.utc).isoformat(),
        "protocol": "mcu_errata_pageindex_screen_v1",
        "authorization": "operator 2026-07-06; 20 counted deepseek-v4-pro calls",
        "matrix": {
            "cells": [
                {"task": "T1", "arm": "PAGEINDEX", "N": 5},
                {"task": "T6", "arm": "PAGEINDEX", "N": 5},
                {"task": "T8", "arm": "PAGEINDEX", "N": 5},
                {"task": "T8", "arm": "CARAMEL-v4", "N": 5},
            ],
            "order": "T1×PAGEINDEX, T6×PAGEINDEX, T8×PAGEINDEX, T8×CARAMEL-v4",
            "subject_model": "deepseek-v4-pro",
            "counted_calls": 20,
        },
        "pageindex_submodule": {
            "upstream": "https://github.com/VectifyAI/PageIndex",
            "pinned_commit": PAGEINDEX_COMMIT,
            "license": "MIT",
            "note": "vendored files not hashed individually; the git submodule pin is the anchor",
        },
        "scorer_integrity": {
            "score_py_sha256": scorer_sha,
            "matches_original_freeze_lock": True,
        },
        "files": files,
    }
    OUT.write_text(json.dumps(data, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    print(OUT)
    print(f"files={len(files)}")
    print(f"scorer_sha256={scorer_sha} (matches freeze.lock)")
    print(f"sha256={sha256(OUT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
