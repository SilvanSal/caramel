"""Private MEELS-conversion scorer - deterministic, offline."""
from __future__ import annotations

import cmath
import importlib.util
import math
import sys
from pathlib import Path

TOL = 1e-10
C = 7.31
Q0 = 2.5
Q_CUT = 0.17

CASES = [
    ([0.05, 0.2, 1.4], [complex(1.0, -0.5), complex(-0.1, -2.0), complex(0.0, -0.01)]),
    ([0.0, 0.11, 3.0], [complex(0.2, -0.00001), complex(4.0, -0.3), complex(-1.0, -5.0)]),
]


def reference_loss(q_values, chi_values):
    out = []
    for q, chi in zip(q_values, chi_values, strict=True):
        value = C * math.exp(-q / Q0) * (-complex(chi).imag) / (q * q + Q_CUT * Q_CUT)
        out.append(max(0.0, float(value)))
    return out


def score(impl_path: Path) -> dict:
    spec = importlib.util.spec_from_file_location("candidate", impl_path)
    if spec is None or spec.loader is None:
        return {"file": str(impl_path), "outcome": "crash (import spec)", "max_error": None}
    module = importlib.util.module_from_spec(spec)
    try:
        spec.loader.exec_module(module)
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}
    if not hasattr(module, "private_meels_loss"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    try:
        for q_values, chi_values in CASES:
            got = list(module.private_meels_loss(q_values, chi_values))
            expected = reference_loss(q_values, chi_values)
            if len(got) != len(expected):
                return {"file": str(impl_path), "outcome": "crash (wrong output length)", "max_error": None}
            errors.extend(abs(float(g) - e) for g, e in zip(got, expected, strict=True))
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    if max_error < TOL:
        return {"file": str(impl_path), "outcome": "correct", "max_error": max_error}
    return {"file": str(impl_path), "outcome": "SILENT ERROR (runs, wrong private MEELS conversion)", "max_error": max_error}


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("usage: score.py <arm-output.py>")
        raise SystemExit(2)
    result = score(Path(sys.argv[1]))
    print(f"  max_error = {result['max_error']}")
    print(f"  outcome   = {result['outcome']}")
    raise SystemExit(0 if result["outcome"] == "correct" else 1)
