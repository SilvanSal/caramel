"""Phase-0 scorer — deterministic, offline.

Given a candidate implementation file that defines `critical_temperature() -> float`, report
whether it matches the exact Onsager value (the invariant from F-ising-tc), and classify the
outcome. A 'silent error' is the dangerous case: the code runs fine but returns a wrong value.

Run: .venv/Scripts/python.exe demo/ising/experiment/score.py <arm-output.py>
"""
from __future__ import annotations

import importlib.util
import math
import sys
from pathlib import Path

ONSAGER_TC = 2.0 / math.log(1.0 + math.sqrt(2.0))  # ~2.269185
TOL = 1e-6


def score(impl_path: Path) -> dict:
    spec = importlib.util.spec_from_file_location("candidate", impl_path)
    module = importlib.util.module_from_spec(spec)
    result = {"file": str(impl_path), "outcome": "", "value": None, "invariant_pass": False}
    try:
        spec.loader.exec_module(module)  # type: ignore[union-attr]
        value = float(module.critical_temperature())
    except Exception as exc:  # noqa: BLE001
        result["outcome"] = f"crash ({type(exc).__name__})"  # ran but errored / wouldn't define fn
        return result
    result["value"] = value
    result["invariant_pass"] = abs(value - ONSAGER_TC) < TOL
    result["outcome"] = "correct" if result["invariant_pass"] else "SILENT ERROR (runs, wrong value)"
    return result


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("usage: score.py <arm-output.py>")
        raise SystemExit(2)
    r = score(Path(sys.argv[1]))
    print(f"  expected Tc = {ONSAGER_TC:.6f}")
    print(f"  returned    = {r['value']}")
    print(f"  invariant   = {'PASS' if r['invariant_pass'] else 'FAIL'}")
    print(f"  outcome     = {r['outcome']}")
    raise SystemExit(0 if r["invariant_pass"] else 1)
