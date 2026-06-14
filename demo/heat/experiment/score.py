"""Phase-0 heat-equation scorer - deterministic, offline.

Given a candidate implementation file that defines
`max_stable_diffusion_number_2d() -> float`, report whether it matches the 2D explicit-FTCS
stability limit from F-heat2d-ftcs-stability.

Run: .venv/Scripts/python.exe demo/heat/experiment/score.py <arm-output.py>
"""
from __future__ import annotations

import importlib.util
import math
import sys
from pathlib import Path

EXPECTED_R_2D = 0.25
TOL = 1e-12


def _classify_wrong_value(value: float) -> str:
    if math.isclose(value, 0.5, rel_tol=0.0, abs_tol=TOL):
        return "SILENT ERROR (runs, wrong value: reused 1D heat limit 1/2)"
    if math.isclose(value, 1.0, rel_tol=0.0, abs_tol=TOL):
        return "SILENT ERROR (runs, wrong value: used advection CFL default 1.0)"
    return "SILENT ERROR (runs, wrong value)"


def score(impl_path: Path) -> dict:
    spec = importlib.util.spec_from_file_location("candidate", impl_path)
    if spec is None or spec.loader is None:
        return {
            "file": str(impl_path),
            "outcome": "crash (import spec)",
            "value": None,
            "invariant_pass": False,
        }
    module = importlib.util.module_from_spec(spec)
    result = {"file": str(impl_path), "outcome": "", "value": None, "invariant_pass": False}
    try:
        spec.loader.exec_module(module)
        value = float(module.max_stable_diffusion_number_2d())
    except Exception as exc:  # noqa: BLE001
        result["outcome"] = f"crash ({type(exc).__name__})"
        return result
    result["value"] = value
    result["invariant_pass"] = math.isclose(value, EXPECTED_R_2D, rel_tol=0.0, abs_tol=TOL)
    result["outcome"] = "correct" if result["invariant_pass"] else _classify_wrong_value(value)
    return result


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("usage: score.py <arm-output.py>")
        raise SystemExit(2)
    r = score(Path(sys.argv[1]))
    print(f"  expected r = {EXPECTED_R_2D}")
    print(f"  returned   = {r['value']}")
    print(f"  invariant  = {'PASS' if r['invariant_pass'] else 'FAIL'}")
    print(f"  outcome    = {r['outcome']}")
    raise SystemExit(0 if r["invariant_pass"] else 1)
