"""Generate the D6 T8-v6 head-to-head freeze lock (experiment/freeze-t8v6.lock).

Freezes every input the 10 counted deepseek-v4-pro calls depend on, BEFORE the first counted call
(V6-RUNBOOK step 4). Two counted arms, N=5 each:
  - CARAMEL       — the frozen pre-B1 v1 packet (arm-contexts/T8/CARAMEL.md)
  - CARAMEL-v6    — the apply-pass worked recipe (arm-contexts/T8/CARAMEL-v6.md)

Hashes (see GLOBS):
  - both counted arm contexts + the v6 quarantine audit sibling;
  - the apply-pass pipeline (render_recipe.py, recipe_evidence.py, validate_recipe.py) and its
    committed output artifacts (recipe.json, render-metadata.json, response.txt) — so the exact
    render under test is pinned;
  - the counted-run harness (infra/subject_runner.py) and this freeze script;
  - the FROZEN scorer chain — score.py, predicates/*.py, harness/*, tasks/T8.md, SUBJECT-PROMPT.md,
    knowledge/manifests/T8.md, knowledge/findings/F-*.md, knowledge/sources/S-*.md, extracted/*.txt,
    reference-traces/T8-*.json;
  - the pre-registration (experiment/predictions-t8v6.json).

Fail-closed: score.py's sha256 MUST equal the one recorded in experiment/freeze.lock (the original
qualification-screen freeze). If the scorer drifted, this script aborts and no freeze is written.
"""
from __future__ import annotations

import hashlib
import json
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
MCU = ROOT / "demo" / "mcu_errata"
OUT = MCU / "experiment" / "freeze-t8v6.lock"
ORIGINAL_FREEZE = MCU / "experiment" / "freeze.lock"

GLOBS = [
    # Counted arm contexts + the v6 quarantine audit sibling.
    "arm-contexts/T8/CARAMEL.md",
    "arm-contexts/T8/CARAMEL-v6.md",
    "arm-contexts/T8/CARAMEL-v6.quarantine.md",
    # Apply-pass pipeline + its committed output artifacts (pins the exact render under test).
    "infra/render_recipe.py",
    "infra/recipe_evidence.py",
    "infra/validate_recipe.py",
    "infra/recipe/recipe.json",
    "infra/recipe/render-metadata.json",
    "infra/recipe/response.txt",
    # Counted-run harness + this freeze script.
    "infra/subject_runner.py",
    "infra/freeze_lock_t8v6.py",
    # Frozen scorer chain (score.py must match freeze.lock; the rest binds the gold + evidence).
    "score.py",
    "predicates/*.py",
    "harness/min.ld",
    "harness/run_trace.py",
    "harness/same70_trace.repl",
    "tasks/T8.md",
    "SUBJECT-PROMPT.md",
    "knowledge/manifests/T8.md",
    "knowledge/findings/F-*.md",
    "knowledge/sources/S-*.md",
    "extracted/*.txt",
    "reference-traces/T8-*.json",
    # Pre-registration.
    "experiment/predictions-t8v6.json",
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
        {"path": path.relative_to(ROOT).as_posix(), "bytes": path.stat().st_size, "sha256": sha256(path)}
        for path in iter_files()
    ]
    # F-same70-038 (the D7 recall-backstop XDMAC base candidate) must NOT be in the corpus this
    # screen freezes: equal-source, gap-fill OFF, D7 excluded (branch based on the clean D2 tip).
    f038 = [f["path"] for f in files if f["path"].endswith("F-same70-038.md")]
    if f038:
        raise SystemExit(f"D7 leakage: {f038} present in the corpus; this screen must exclude it")
    data = {
        "generated_utc": datetime.now(timezone.utc).isoformat(),
        "protocol": "mcu_errata_t8v6_head_to_head_v1",
        "authorization": "operator 2026-07-06 (D6 prompt); 10 counted deepseek-v4-pro calls",
        "matrix": {
            "cells": [
                {"task": "T8", "arm": "CARAMEL", "N": 5},
                {"task": "T8", "arm": "CARAMEL-v6", "N": 5},
            ],
            "order": "T8×CARAMEL, T8×CARAMEL-v6",
            "subject_model": "deepseek-v4-pro",
            "counted_calls": 10,
            "standing_from_D2_not_recounted": {"T8×PAGEINDEX": "3/5", "T8×CARAMEL-v4": "0/5"},
        },
        "apply_pass": {
            "model": "deepseek/deepseek-v4-flash (routed via LiteLLM)",
            "note": "the v6 packet is a single committed render; recipe.json + render-metadata.json pin it",
        },
        "equal_source": {
            "bound_claims": "F-same70-022..028 (same as CARAMEL-v4)",
            "gap_fill_F037": "OFF",
            "d7_f038_excluded": True,
        },
        "scorer_integrity": {"score_py_sha256": scorer_sha, "matches_original_freeze_lock": True},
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
