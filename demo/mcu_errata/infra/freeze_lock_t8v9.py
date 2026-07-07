"""Generate the D9 T8 harness-fix re-count freeze lock.

Freezes every input the 10 counted deepseek-v4-pro calls depend on, before the first counted call:
T8xCARAMEL-v7 (N=5) and T8xPAGEINDEX (N=5, frozen existing context, unmodified).

Same inputs as freeze-t8v7.lock EXCEPT the repaired harness/same70_trace.repl (XDMAC idle/done
status model). Verifies both frozen contexts are byte-identical to freeze-t8v7.lock and that the
harness hash differs from the t8v7 freeze (the D9 fix), while score.py/predicates are unchanged.
"""
from __future__ import annotations

import hashlib
import json
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
MCU = ROOT / "demo" / "mcu_errata"
OUT = MCU / "experiment" / "freeze-t8v9.lock"
ORIGINAL_FREEZE = MCU / "experiment" / "freeze.lock"
T8V7_FREEZE = MCU / "experiment" / "freeze-t8v7.lock"

GLOBS = [
    "arm-contexts/T8/CARAMEL-v7.md",
    "arm-contexts/T8/CARAMEL-v7.quarantine.md",
    "arm-contexts/T8/PAGEINDEX.md",
    "infra/render_recipe.py",
    "infra/recipe_evidence.py",
    "infra/validate_recipe.py",
    "infra/recall_backstop.py",
    "infra/run_t8v9_screen.py",
    "infra/freeze_lock_t8v9.py",
    "infra/subject_runner.py",
    "infra/recipe-v7/recipe.json",
    "infra/recipe-v7/render-metadata.json",
    "infra/recipe-v7/response.txt",
    "infra/recipe-v7/response.raw.txt",
    "experiment/predictions-t8v9.json",
    "experiment/recall-backstop/t8-xdmac-cc-field-bit-positions.json",
    "knowledge/verification.md",
    "knowledge/verification-backstop-F038.md",
    "knowledge/verification-backstop-F039.md",
    "knowledge/manifests/T8.md",
    "knowledge/findings/F-*.md",
    "knowledge/sources/S-*.md",
    "extracted/*.txt",
    "score.py",
    "predicates/*.py",
    "harness/min.ld",
    "harness/run_trace.py",
    "harness/same70_trace.repl",
    "tasks/T8.md",
    "SUBJECT-PROMPT.md",
    "reference-traces/T8-*.json",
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
    """Fail closed if score.py drifted from the original qualification freeze."""
    original = json.loads(ORIGINAL_FREEZE.read_text(encoding="utf-8"))
    recorded = next((f["sha256"] for f in original["files"] if f["path"].endswith("/score.py")), None)
    if recorded is None:
        raise SystemExit("score.py not found in freeze.lock; cannot verify scorer integrity")
    current = sha256(MCU / "score.py")
    if current != recorded:
        raise SystemExit(f"SCORER DRIFT: score.py {current} != freeze.lock {recorded}; aborting freeze")
    return current


def verify_contexts_and_harness_vs_t8v7() -> dict:
    """Fail closed unless the two frozen contexts are byte-identical to freeze-t8v7.lock
    AND the harness hash differs from t8v7 (the D9 fix) while score.py/predicates match."""
    prev = {f["path"]: f["sha256"] for f in json.loads(T8V7_FREEZE.read_text(encoding="utf-8"))["files"]}
    unchanged = [
        "demo/mcu_errata/arm-contexts/T8/CARAMEL-v7.md",
        "demo/mcu_errata/arm-contexts/T8/PAGEINDEX.md",
        "demo/mcu_errata/score.py",
        "demo/mcu_errata/predicates/t8.py",
    ]
    for rel in unchanged:
        cur = sha256(ROOT / rel)
        if prev.get(rel) != cur:
            raise SystemExit(f"UNEXPECTED DRIFT: {rel} {cur} != freeze-t8v7.lock {prev.get(rel)}; aborting")
    harness_rel = "demo/mcu_errata/harness/same70_trace.repl"
    harness_cur = sha256(ROOT / harness_rel)
    if harness_cur == prev.get(harness_rel):
        raise SystemExit("HARNESS NOT CHANGED: same70_trace.repl matches freeze-t8v7.lock; D9 fix not applied")
    return {
        "harness_pre_fix_sha256": prev.get(harness_rel),
        "harness_post_fix_sha256": harness_cur,
        "contexts_byte_identical_to_t8v7": True,
        "score_py_and_t8_predicate_unchanged": True,
    }


def main() -> int:
    scorer_sha = verify_scorer_matches_original()
    harness_lineage = verify_contexts_and_harness_vs_t8v7()
    OUT.parent.mkdir(parents=True, exist_ok=True)
    files = [
        {"path": path.relative_to(ROOT).as_posix(), "bytes": path.stat().st_size, "sha256": sha256(path)}
        for path in iter_files()
    ]
    data = {
        "generated_utc": datetime.now(timezone.utc).isoformat(),
        "protocol": "mcu_errata_t8v9_harness_fix_recount_v1",
        "authorization": "operator 2026-07-07 (D9 prompt); exactly 10 counted deepseek-v4-pro calls",
        "matrix": {
            "cells": [
                {"task": "T8", "arm": "CARAMEL-v7", "N": 5},
                {"task": "T8", "arm": "PAGEINDEX", "N": 5},
            ],
            "order": "T8xCARAMEL-v7, T8xPAGEINDEX",
            "subject_model": "deepseek-v4-pro",
            "counted_calls": 10,
            "same_day_pageindex_control": True,
        },
        "harness_fix": {
            "file": "demo/mcu_errata/harness/same70_trace.repl",
            "note": "D9 XDMAC idle/done status model: GS (0x24)=0, CISx (0x5C+x*0x40)=0x1 (BIS), all "
                    "other offsets keep 0xFFFFFFFF. score.py and predicates/t8.py byte-unchanged.",
            **harness_lineage,
        },
        "apply_pass": {
            "model": "deepseek/deepseek-v4-flash (routed via LiteLLM)",
            "note": "v7 packet is the committed render in arm-contexts/T8/CARAMEL-v7.md; recipe-v7 metadata pins cost and hashes",
        },
        "backstop": {
            "fresh_residual": "XDMAC_CC channel configuration register field bit positions (TYPE, DSYNC, SWREQ, MBSIZE, CSIZE, DWIDTH, SIF, DIF, SAM, DAM, PERID)",
            "outcome": "FOUND",
            "trace": "experiment/recall-backstop/t8-xdmac-cc-field-bit-positions.json",
        },
        "equal_source": {
            "corpus": "the two extracted SAME70 documents",
            "gap_fill_F037": "OFF",
            "backstop_findings": ["F-same70-038", "F-same70-039"],
        },
        "scorer_integrity": {"score_py_sha256": scorer_sha, "matches_original_freeze_lock": True},
        "pageindex_context": {
            "path": "demo/mcu_errata/arm-contexts/T8/PAGEINDEX.md",
            "note": "frozen existing context, byte-identical to freeze-t8v7.lock; hashed by this freeze script",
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
