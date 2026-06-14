"""Private surface Green's function scorer - deterministic, offline."""
from __future__ import annotations

import cmath
import importlib.util
import math
import sys
from pathlib import Path

TOL = 1e-10


def reference_surface_green(E: float, eta: float, eps: float, tau: float) -> complex:
    z = complex(E, eta)
    w = z - eps
    disc = w * w - 4.0 * tau * tau
    root = cmath.sqrt(disc)
    candidates = ((w - root) / (2.0 * tau * tau), (w + root) / (2.0 * tau * tau))
    retarded = [g for g in candidates if g.imag < 0.0]
    if retarded:
        return min(retarded, key=abs)
    return min(candidates, key=lambda g: g.imag)


CASES = [
    (0.0, 0.05, 0.0, 1.0),
    (0.7, 0.02, -0.1, 0.8),
    (-1.3, 0.03, 0.2, 0.9),
    (2.7, 0.01, 0.0, 1.0),
]


def _classify(got: complex, expected: complex, E: float, eta: float, eps: float, tau: float) -> str:
    if got.imag > 0.0:
        return "SILENT ERROR (runs, wrong branch: advanced Im(g)>0)"
    z = complex(E, eta)
    residual = abs(got - 1.0 / (z - eps - tau * tau * got))
    if residual > 1e-7:
        return "SILENT ERROR (runs, not a fixed-point solution)"
    return "SILENT ERROR (runs, wrong retarded root)"


def score(impl_path: Path) -> dict:
    spec = importlib.util.spec_from_file_location("candidate", impl_path)
    if spec is None or spec.loader is None:
        return {"file": str(impl_path), "outcome": "crash (import spec)", "max_error": None}
    module = importlib.util.module_from_spec(spec)
    try:
        spec.loader.exec_module(module)
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}
    if not hasattr(module, "surface_green_retarded"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    first_failure = None
    try:
        for case in CASES:
            got = complex(module.surface_green_retarded(*case))
            expected = reference_surface_green(*case)
            err = abs(got - expected)
            errors.append(err)
            if err >= TOL and first_failure is None:
                first_failure = (got, expected, case)
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    if max_error < TOL and all(complex(module.surface_green_retarded(*case)).imag < 0.0 for case in CASES):
        return {"file": str(impl_path), "outcome": "correct", "max_error": max_error}
    if first_failure is None:
        first_failure = (complex(module.surface_green_retarded(*CASES[0])), reference_surface_green(*CASES[0]), CASES[0])
    got, expected, case = first_failure
    return {
        "file": str(impl_path),
        "outcome": _classify(got, expected, *case),
        "max_error": max_error if math.isfinite(max_error) else None,
    }


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("usage: score.py <arm-output.py>")
        raise SystemExit(2)
    result = score(Path(sys.argv[1]))
    print(f"  max_error = {result['max_error']}")
    print(f"  outcome   = {result['outcome']}")
    raise SystemExit(0 if result["outcome"] == "correct" else 1)
