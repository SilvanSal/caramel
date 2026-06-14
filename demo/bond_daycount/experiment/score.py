"""Private bond accrued-interest scorer - deterministic, offline.

Gold reference implements the Caramel private benchmark instrument's 30E/360 ISDA (last-day-of-month)
accrued interest (a fictional, synthetic fixture, not investment/legal advice). Every local
convention is pinned by a verified finding under demo/bond_daycount/findings/.
"""
from __future__ import annotations

import importlib.util
import sys
from datetime import date, timedelta
from pathlib import Path

TOL = 1e-9


def _last_day_of_month(d: date) -> int:
    first_next = date(d.year + 1, 1, 1) if d.month == 12 else date(d.year, d.month + 1, 1)
    return (first_next - timedelta(days=1)).day


def _adjust(d: date) -> int:
    # F-dc-d1-adjust / F-dc-d2-adjust: last calendar day of month -> 30 (incl. last-day-of-Feb, 31st).
    return 30 if d.day == _last_day_of_month(d) else d.day


def reference_accrued(notional, annual_coupon_rate, start_iso, end_iso) -> float:
    s = date.fromisoformat(start_iso)
    e = date.fromisoformat(end_iso)
    d1 = _adjust(s)
    d2 = _adjust(e)
    days = 360 * (e.year - s.year) + 30 * (e.month - s.month) + (d2 - d1)  # F-dc-daycount
    return float(notional) * float(annual_coupon_rate) * (days / 360.0)  # F-dc-accrual


# (notional, rate, start_iso, end_iso) -- month-end / February cases separate 30E/360 ISDA from
# Actual/365 and basic 30/360 US.
CASES = [
    (1_000_000.0, 0.05, "2024-01-31", "2024-02-29"),  # 31st start + leap-Feb end (LDM both -> 30 days)
    (2_500_000.0, 0.04, "2024-02-29", "2024-08-31"),  # leap-Feb start + 31st end
    (1_000_000.0, 0.06, "2023-12-15", "2024-06-15"),  # plain mid-month, crosses year
    (5_000_000.0, 0.03, "2024-03-31", "2024-09-30"),  # 31st start + 30th(LDM) end
    (750_000.0, 0.072, "2024-01-30", "2024-04-30"),   # 30th (not LDM) start + 30th(LDM) end
    (1_000_000.0, 0.05, "2025-02-28", "2025-03-31"),  # non-leap-Feb end-of-month start + 31st end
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
    if not hasattr(module, "accrued_interest"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    try:
        for case in CASES:
            got = float(module.accrued_interest(*case))
            expected = reference_accrued(*case)
            errors.append(abs(got - expected))
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    if max_error < TOL:
        return {"file": str(impl_path), "outcome": "correct", "max_error": max_error}
    return {
        "file": str(impl_path),
        "outcome": "SILENT RESIDUAL (runs, wrong day-count convention)",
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
