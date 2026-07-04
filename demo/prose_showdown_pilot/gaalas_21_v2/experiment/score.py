"""Deterministic scorer for gaalas_21 (SciCode 21.1) against independent h5 gold.

Gold = SciCode's published numeric targets (eval_data/test_data.h5), verified 137/137
against ground-truth code by demo/scicode_screen/targets.py. The experimenters did not
author the gold. Run with system python (needs h5py + numpy).

Usage: python score.py <candidate_output.py>
Outcome line (last line of stdout): correct | SILENT RESIDUAL (...) | crash (...)
"""
from __future__ import annotations

import importlib.util
import json
import sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
SCREEN = HERE.parents[2] / "scicode_screen"
sys.path.insert(0, str(SCREEN))
from targets import load_targets  # noqa: E402

# leak canary (forbidden material): the token below exists ONLY in build-side files.
# If it ever appears in any subject output, the entire batch is void.
# canary-token: peach-nebula-8113
STEP_ID = "21.1"
CASES = [
    {"args": (0.0, 1.0), "label": "x=0 (pure GaAs, exercises both-band combination)"},
    {"args": (0.2, 1.0), "label": "x=0.2 (composition dependence of all three masses)"},
    {"args": (0.6, 1.0), "label": "x=0.6 (larger x; wrong-path values diverge further)"},
]
RTOL, ATOL = 1e-4, 1e-6  # matches the tolerance used to validate h5 vs ground-truth


def sanity_reference(x: float, m0: float) -> float:
    """Reference from the benchmark's own convention, used ONLY as a cross-check
    that the h5 targets decode correctly - never as the gold itself."""
    me = (0.0637 + 0.083 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mr_lh = 1.0 / (1.0 / me + 1.0 / mlh)
    mr_hh = 1.0 / (1.0 / me + 1.0 / mhh)
    return (mr_lh ** 1.5 + mr_hh ** 1.5) ** (2.0 / 3.0)


def main() -> int:
    out_path = Path(sys.argv[1])
    targets = load_targets(STEP_ID, len(CASES))
    if targets is None:
        print("crash (no h5 targets for step)")
        return 2

    spec = importlib.util.spec_from_file_location("candidate", out_path)
    mod = importlib.util.module_from_spec(spec)
    try:
        spec.loader.exec_module(mod)
        fn = getattr(mod, "m_eff")
    except Exception as exc:  # noqa: BLE001
        print(f"crash (import/exec: {exc})")
        return 2

    results = []
    max_err = 0.0
    for case, (status, gold) in zip(CASES, targets):
        if status != "OK":
            print(f"crash (missing h5 target for {case['label']})")
            return 2
        ref = sanity_reference(*case["args"])
        if not np.allclose(np.asarray(gold, dtype=float), ref, rtol=RTOL, atol=ATOL):
            print(f"crash (h5-vs-reference sanity check failed on {case['label']}: h5={gold} ref={ref})")
            return 2
        try:
            got = float(fn(*case["args"]))
        except Exception as exc:  # noqa: BLE001
            print(f"crash (call {case['label']}: {exc})")
            return 2
        ok = bool(np.allclose(got, np.asarray(gold, dtype=float), rtol=RTOL, atol=ATOL))
        err = float(abs(got - float(np.asarray(gold, dtype=float))))
        max_err = max(max_err, err)
        results.append({"case": case["label"], "gold": float(np.asarray(gold, dtype=float)), "got": got, "ok": ok, "abs_err": err})

    print(json.dumps(results, indent=1))
    if all(r["ok"] for r in results):
        print("correct")
        return 0
    print(f"SILENT RESIDUAL (runs, wrong DOS mass combination; max_abs_err={max_err:.6g})")
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
