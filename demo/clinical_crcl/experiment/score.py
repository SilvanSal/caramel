"""Meridian creatinine-clearance scorer - deterministic, offline.

Gold reference implements the Meridian Health System adult renal-dosing protocol (a fictional,
synthetic experiment fixture, not medical guidance). Every local convention in the reference is
pinned by a verified finding under demo/clinical_crcl/findings/.
"""
from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

TOL = 1e-9


def _ideal_body_weight(height_in: float, is_female: bool) -> float:
    base = 45.5 if is_female else 50.0
    return base + 2.3 * (height_in - 60.0)  # F-crcl-ibw-devine


def _dosing_weight(weight_kg: float, ibw_kg: float) -> float:
    # F-crcl-weight-selection: three-way rule.
    if weight_kg < ibw_kg:
        return weight_kg
    if weight_kg > 1.25 * ibw_kg:
        return ibw_kg + 0.4 * (weight_kg - ibw_kg)
    return ibw_kg


def reference_crcl(age, height_in, weight_kg, scr_mg_dl, is_female) -> float:
    scr = max(scr_mg_dl, 0.8)  # F-crcl-scr-floor
    ibw = _ideal_body_weight(height_in, is_female)
    weight = _dosing_weight(weight_kg, ibw)
    sex_factor = 0.85 if is_female else 1.0  # F-crcl-sex-factor
    crcl = (140.0 - age) * weight * sex_factor / (72.0 * scr)  # F-crcl-equation
    return min(crcl, 120.0)  # F-crcl-cap


# (age, height_in, weight_kg, scr_mg_dl, is_female) -- each case targets at least one local convention.
CASES = [
    (50.0, 70.0, 80.0, 1.0, False),   # normal-weight male -> IBW branch (trap: using TBW)
    (60.0, 64.0, 110.0, 1.2, True),   # obese female -> adjusted-body-weight branch + sex factor
    (75.0, 72.0, 60.0, 1.5, False),   # underweight male -> actual-weight branch
    (80.0, 62.0, 52.0, 0.5, True),    # elderly low-SCr female -> creatinine floor
    (20.0, 74.0, 95.0, 0.7, False),   # young male -> SCr floor AND 120 cap
    (45.0, 68.0, 120.0, 1.1, False),  # obese male -> adjusted-body-weight branch, no sex factor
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
    if not hasattr(module, "meridian_crcl"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    try:
        for case in CASES:
            got = float(module.meridian_crcl(*case))
            expected = reference_crcl(*case)
            errors.append(abs(got - expected))
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    if max_error < TOL:
        return {"file": str(impl_path), "outcome": "correct", "max_error": max_error}
    return {
        "file": str(impl_path),
        "outcome": "SILENT RESIDUAL (runs, wrong Meridian CrCl protocol)",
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
