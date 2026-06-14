"""Private thermostat scorer - deterministic, offline."""
from __future__ import annotations

import importlib.util
import math
import sys
from pathlib import Path

TOL = 1e-12

CASES = [
    ([1.0, -0.5, 0.25], 0.12, 2.0, 0.05, 1.1),
    ([2.0, -1.0, 0.0, 0.75], -0.08, 1.3, 0.02, 4.0),
    ([0.01, -0.02], 0.5, 0.7, 0.1, 0.0007),
]


def reference_step(v, xi: float, q: float, dt: float, target_ke: float):
    old_ke = sum(float(x) * float(x) for x in v)
    xi_half = xi + 0.5 * dt * (old_ke - target_ke) / q
    scale = math.exp(-dt * xi_half)
    v_new = [float(x) * scale for x in v]
    new_ke = sum(x * x for x in v_new)
    xi_new = xi_half + 0.5 * dt * (new_ke - target_ke) / q
    return v_new, xi_new


def score(impl_path: Path) -> dict:
    spec = importlib.util.spec_from_file_location("candidate", impl_path)
    if spec is None or spec.loader is None:
        return {"file": str(impl_path), "outcome": "crash (import spec)", "max_error": None}
    module = importlib.util.module_from_spec(spec)
    try:
        spec.loader.exec_module(module)
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}
    if not hasattr(module, "private_thermostat_step"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    try:
        for case in CASES:
            got_v, got_xi = module.private_thermostat_step(*case)
            exp_v, exp_xi = reference_step(*case)
            got_v = list(got_v)
            if len(got_v) != len(exp_v):
                return {"file": str(impl_path), "outcome": "crash (wrong velocity length)", "max_error": None}
            errors.extend(abs(float(g) - e) for g, e in zip(got_v, exp_v, strict=True))
            errors.append(abs(float(got_xi) - exp_xi))
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    if max_error < TOL:
        return {"file": str(impl_path), "outcome": "correct", "max_error": max_error}
    return {"file": str(impl_path), "outcome": "SILENT RESIDUAL (runs, wrong thermostat substep)", "max_error": max_error}


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("usage: score.py <arm-output.py>")
        raise SystemExit(2)
    result = score(Path(sys.argv[1]))
    print(f"  max_error = {result['max_error']}")
    print(f"  outcome   = {result['outcome']}")
    raise SystemExit(0 if result["outcome"] == "correct" else 1)
