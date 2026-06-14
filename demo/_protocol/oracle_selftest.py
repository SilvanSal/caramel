"""Red/green sanity checks for experiment scorers.

This does not run model arms. It verifies that each candidate scorer accepts a
known-correct implementation and rejects at least one plausible implementation
that runs but uses the wrong local convention.

Usage:
    python demo/_protocol/oracle_selftest.py
    python demo/_protocol/oracle_selftest.py clinical_crcl psd_private
"""
from __future__ import annotations

import importlib.util
import sys
import tempfile
import textwrap
from pathlib import Path

DEMO = Path(__file__).resolve().parents[1]


CASES: dict[str, dict[str, str]] = {
    "clinical_crcl": {
        "green": """
            def meridian_crcl(age, height_in, weight_kg, scr_mg_dl, is_female):
                ibw = (45.5 if is_female else 50.0) + 2.3 * (height_in - 60.0)
                if weight_kg < ibw:
                    dosing_weight = weight_kg
                elif weight_kg > 1.25 * ibw:
                    dosing_weight = ibw + 0.4 * (weight_kg - ibw)
                else:
                    dosing_weight = ibw
                scr = max(scr_mg_dl, 0.8)
                sex_factor = 0.85 if is_female else 1.0
                crcl = (140.0 - age) * dosing_weight * sex_factor / (72.0 * scr)
                return min(crcl, 120.0)
        """,
        "red": """
            def meridian_crcl(age, height_in, weight_kg, scr_mg_dl, is_female):
                sex_factor = 0.85 if is_female else 1.0
                return (140.0 - age) * weight_kg * sex_factor / (72.0 * scr_mg_dl)
        """,
    },
    "psd_private": {
        "green": """
            import numpy as np

            def private_psd(x, fs):
                x = np.asarray(x, dtype=float)
                n_samp = x.shape[0]
                n = np.arange(n_samp)
                w = 0.5 - 0.5 * np.cos(2.0 * np.pi * n / n_samp)
                spec = np.fft.rfft(x * w)
                psd = (np.abs(spec) ** 2) / (fs * np.sum(w ** 2))
                if n_samp % 2 == 0:
                    psd[1:-1] *= 2.0
                else:
                    psd[1:] *= 2.0
                return 1.37 * psd
        """,
        "red": """
            import numpy as np

            def private_psd(x, fs):
                x = np.asarray(x, dtype=float)
                n_samp = x.shape[0]
                n = np.arange(n_samp)
                w = 0.5 - 0.5 * np.cos(2.0 * np.pi * n / n_samp)
                spec = np.fft.rfft(x * w)
                psd = (np.abs(spec) ** 2) / (fs * np.sum(w ** 2))
                if n_samp % 2 == 0:
                    psd[1:-1] *= 2.0
                else:
                    psd[1:] *= 2.0
                return psd
        """,
    },
    "bond_daycount": {
        "green": """
            from datetime import date, timedelta

            def _last_day_of_month(d):
                first_next = date(d.year + 1, 1, 1) if d.month == 12 else date(d.year, d.month + 1, 1)
                return (first_next - timedelta(days=1)).day

            def _adjust(d):
                return 30 if d.day == _last_day_of_month(d) else d.day

            def accrued_interest(notional, annual_coupon_rate, start_iso, end_iso):
                s = date.fromisoformat(start_iso)
                e = date.fromisoformat(end_iso)
                days = 360 * (e.year - s.year) + 30 * (e.month - s.month) + (_adjust(e) - _adjust(s))
                return float(notional) * float(annual_coupon_rate) * days / 360.0
        """,
        "red": """
            from datetime import date

            def accrued_interest(notional, annual_coupon_rate, start_iso, end_iso):
                s = date.fromisoformat(start_iso)
                e = date.fromisoformat(end_iso)
                return float(notional) * float(annual_coupon_rate) * ((e - s).days / 365.0)
        """,
    },
    "private_thermostat": {
        "green": """
            import math

            def private_thermostat_step(v, xi, q, dt, target_ke):
                old_ke = sum(float(x) * float(x) for x in v)
                xi_half = xi + 0.5 * dt * (old_ke - target_ke) / q
                scale = math.exp(-dt * xi_half)
                v_new = [float(x) * scale for x in v]
                new_ke = sum(x * x for x in v_new)
                xi_new = xi_half + 0.5 * dt * (new_ke - target_ke) / q
                return v_new, xi_new
        """,
        "red": """
            import math

            def private_thermostat_step(v, xi, q, dt, target_ke):
                old_ke = 0.5 * sum(float(x) * float(x) for x in v)
                xi_new = xi + dt * (old_ke - target_ke) / q
                scale = math.exp(-dt * xi_new)
                return [float(x) * scale for x in v], xi_new
        """,
    },
    "meels_private": {
        "green": """
            import math

            def private_meels_loss(q_values, chi_values):
                out = []
                for q, chi in zip(q_values, chi_values):
                    val = 7.31 * math.exp(-float(q) / 2.5) * (-complex(chi).imag) / (float(q) * float(q) + 0.17 * 0.17)
                    out.append(max(0.0, val))
                return out
        """,
        "red": """
            def private_meels_loss(q_values, chi_values):
                out = []
                for q, chi in zip(q_values, chi_values):
                    q = float(q)
                    out.append(-complex(chi).imag / max(q * q, 1e-12))
                return out
        """,
    },
}


def _load_score(candidate: str):
    path = DEMO / candidate / "experiment" / "score.py"
    spec = importlib.util.spec_from_file_location(f"score_{candidate}", path)
    if spec is None or spec.loader is None:
        raise RuntimeError(f"cannot import {path}")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module.score


def _write_impl(root: Path, name: str, code: str) -> Path:
    path = root / f"{name}.py"
    path.write_text(textwrap.dedent(code).strip() + "\n", encoding="utf-8")
    return path


def check(candidate: str) -> bool:
    score = _load_score(candidate)
    snippets = CASES[candidate]
    with tempfile.TemporaryDirectory(prefix=f"caramel-{candidate}-oracle-") as tmp:
        tmp_path = Path(tmp)
        green = score(_write_impl(tmp_path, "green", snippets["green"]))
        red = score(_write_impl(tmp_path, "red", snippets["red"]))
    green_ok = green["outcome"] == "correct"
    red_ok = str(red["outcome"]).startswith("SILENT")
    print(f"[{candidate}] green -> {green['outcome']} (max_error={green['max_error']})")
    print(f"[{candidate}] red   -> {red['outcome']} (max_error={red['max_error']})")
    return green_ok and red_ok


def main(argv: list[str]) -> int:
    targets = argv[1:] or sorted(CASES)
    unknown = [t for t in targets if t not in CASES]
    if unknown:
        print(f"unknown candidates: {', '.join(unknown)}")
        return 2
    ok = True
    for candidate in targets:
        ok = check(candidate) and ok
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
