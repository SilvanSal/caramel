"""Phase-0 Haldane scorer - deterministic, offline."""
from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

import numpy as np

TOL = 1e-10


def reference_haldane(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    sqrt3 = np.sqrt(3.0)
    a_vectors = np.array(
        [
            [0.0, a],
            [sqrt3 * a / 2.0, -a / 2.0],
            [-sqrt3 * a / 2.0, -a / 2.0],
        ],
        dtype=float,
    )
    b_vectors = np.array(
        [
            a_vectors[1] - a_vectors[2],
            a_vectors[2] - a_vectors[0],
            a_vectors[0] - a_vectors[1],
        ],
        dtype=float,
    )
    k = np.array([kx, ky], dtype=float)
    ka = a_vectors @ k
    kb = b_vectors @ k
    d0 = 2.0 * t2 * np.cos(phi) * np.sum(np.cos(kb))
    d1 = t1 * np.sum(np.cos(ka))
    d2 = t1 * np.sum(np.sin(ka))
    d3 = m - 2.0 * t2 * np.sin(phi) * np.sum(np.sin(kb))
    return np.array([[d0 + d3, d1 - 1j * d2], [d1 + 1j * d2, d0 - d3]], dtype=complex)


CASES = [
    (1.0, 1.0, 1.0, 1.0, 0.3, 1.0, 1.0),
    (0.0, 1.0, 0.5, 1.0, 0.2, 1.0, 1.0),
    (1.0, 0.0, 0.5, 1.0, 0.2, 1.0, 1.0),
    (0.7, -0.4, 1.2, 2.0, 0.15, -0.8, -0.3),
]


def score(impl_path: Path) -> dict:
    spec = importlib.util.spec_from_file_location("candidate", impl_path)
    if spec is None or spec.loader is None:
        return {"file": str(impl_path), "outcome": "crash (import spec)", "max_error": None}
    module = importlib.util.module_from_spec(spec)
    try:
        spec.loader.exec_module(module)
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}
    if not hasattr(module, "calc_haldane_hamiltonian"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    try:
        for case in CASES:
            got = np.asarray(module.calc_haldane_hamiltonian(*case), dtype=complex)
            expected = reference_haldane(*case)
            if got.shape != (2, 2):
                return {"file": str(impl_path), "outcome": f"crash (wrong shape {got.shape})", "max_error": None}
            errors.append(float(np.max(np.abs(got - expected))))
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    passed = max_error < TOL
    return {
        "file": str(impl_path),
        "outcome": "correct" if passed else "SILENT ERROR (runs, wrong Hamiltonian convention)",
        "max_error": max_error,
    }


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("usage: score.py <arm-output.py>")
        raise SystemExit(2)
    result = score(Path(sys.argv[1]))
    print(f"  max_error = {result['max_error']}")
    print(f"  outcome   = {result['outcome']}")
    raise SystemExit(0 if result["outcome"] == "correct" else 1)
