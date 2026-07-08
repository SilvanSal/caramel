"""Preflight: re-score saved historical screening outputs against recorded outcomes.

Reuses the exact scoring machinery from demo/scicode_screen (score(), load_targets(),
fetch_test_rows()). For every recorded entry in screen_test.json / screen_test_bg.json
whose candidate .py still exists under runs_test/, re-run the scorer against the real h5
targets and assert the fresh outcome + detail string match the recorded ones bit-for-bit.

A single mismatch fails preflight. Exit 0 only if every re-scoreable entry reproduces.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

SCREEN = Path(__file__).resolve().parents[2] / "scicode_screen"
sys.path.insert(0, str(SCREEN))

from screen_test import score  # noqa: E402
from targets import load_targets  # noqa: E402
import screen_test  # noqa: E402


def main() -> int:
    rows = screen_test.fetch_test_rows()
    by_tag = {}
    for row in rows:
        ss = row["sub_steps"][0]
        tag = f"{row['problem_name']}_{ss['step_number']}"
        by_tag[tag] = (row["required_dependencies"], ss["step_number"], ss["test_cases"])

    checks = []
    for fname, suffix in (("screen_test.json", ""), ("screen_test_bg.json", "_bg")):
        recorded = json.loads((SCREEN / fname).read_text(encoding="utf-8"))
        for r in recorded:
            tag = r["tag"]
            cand = SCREEN / "runs_test" / f"{tag}{suffix}.py"
            if not cand.is_file() or tag not in by_tag:
                continue
            deps, step_id, tcs = by_tag[tag]
            targets = load_targets(step_id, len(tcs))
            if targets is None:
                continue
            code = cand.read_text(encoding="utf-8")
            outcome, detail = score(deps, code, tcs, targets)
            ok = (outcome == r["outcome"] and detail == r["detail"])
            checks.append((f"{tag}{suffix}", r["outcome"], r["detail"], outcome, detail, ok))

    n_ok = sum(1 for c in checks if c[-1])
    mismatches = [c for c in checks if not c[-1]]
    for tag, ro, rd, no, nd, ok in checks:
        mark = "OK " if ok else "!! "
        extra = "" if ok else f"   RECORDED[{ro}/{rd}] != FRESH[{no}/{nd}]"
        print(f"{mark}{tag:60} {no:16} {nd}{extra}", flush=True)
    print(f"\nscorer reproduction: {n_ok}/{len(checks)} bit-identical", flush=True)
    if mismatches:
        print(f"FAIL: {len(mismatches)} mismatch(es)", flush=True)
        return 1
    print("PASS", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
