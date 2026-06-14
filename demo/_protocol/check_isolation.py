"""Check subject-run isolation attestations for an experiment.

This checker verifies clean recorded Phase-E runs have a bundle hash matching the expected arm bundle
and that tools/network/session attestations are clean. Explicitly discarded rows are audit artifacts
and are ignored for countability.

Usage:
  python demo/_protocol/check_isolation.py <candidate>
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

from subject_api_runner import build_bundle

DEMO = Path(__file__).resolve().parents[1]


def _run_is_countable(run: dict) -> bool:
    return run.get("phase") == "E" and run.get("contamination") == "clean"


def check(candidate: str) -> int:
    results_path = DEMO / candidate / "experiment" / "results.json"
    results = json.loads(results_path.read_text(encoding="utf-8"))
    is_canary = bool(results.get("isolation", {}).get("canary_arm_a"))
    default_bundle_mode = results.get("isolation", {}).get("bundle_mode", "same-source")

    errors: list[str] = []
    countable = [run for run in results.get("runs", []) if _run_is_countable(run)]
    if not countable:
        errors.append("no clean Phase-E runs with isolation attestations")

    for idx, run in enumerate(results.get("runs", []), start=1):
        if run.get("phase") != "E":
            continue
        contamination = run.get("contamination")
        if contamination != "clean":
            continue

        arm = run.get("arm")
        bundle_mode = run.get("bundle_mode", default_bundle_mode)
        expected = build_bundle(candidate, arm, bundle_mode)["bundle_sha256"]
        actual = run.get("bundle_sha256")
        if actual != expected:
            errors.append(f"run {idx} {run.get('file')}: bundle_sha256 mismatch")
        if run.get("tools") != "off":
            errors.append(f"run {idx} {run.get('file')}: tools not off")
        if run.get("network") != "off":
            errors.append(f"run {idx} {run.get('file')}: network not off")
        if run.get("session") != "fresh":
            errors.append(f"run {idx} {run.get('file')}: session not fresh")
        if is_canary and bundle_mode == "legacy-packet-only" and arm == "A" and run.get("outcome") == "correct":
            errors.append(f"run {idx} {run.get('file')}: Arm A canary hit; batch is void")

    if errors:
        print(f"[{candidate}] ISOLATION CHECK FAILED")
        for error in errors:
            print(f"  - {error}")
        return 1

    print(f"[{candidate}] OK - {len(countable)} clean Phase-E runs have matching isolation attestations.")
    return 0


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print("usage: check_isolation.py <candidate>")
        return 2
    return check(argv[1])


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
