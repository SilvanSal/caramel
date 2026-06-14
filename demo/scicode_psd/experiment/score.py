"""SciCode-style one-sided periodogram PSD scorer - deterministic, offline.

Independent gold provenance
---------------------------
The reference convention is the DEFAULT behaviour of ``scipy.signal.periodogram``
(window='boxcar', detrend='constant', scaling='density', return_onesided=True).
``reference_psd`` below is a pure-standard-library reimplementation that was verified
bit-for-bit against scipy 1.16.3 (max abs error < 1e-14 across even/odd N, Nyquist,
detrend-sensitive, pure-DC, and half-band cases). The scorer therefore runs offline
with no scipy dependency, but the convention it enforces is scipy's, not the
experimenter's. Run ``python score.py --selftest`` to re-verify against scipy if it
is installed.

This is the key difference from the synthetic fixtures (meels_private, psd_private):
the gold is a real, public, trusted library default, so a pass is evidence about
real-domain correctness, not about an invented local constant.
"""
from __future__ import annotations

import cmath
import importlib.util
import math
import sys
from pathlib import Path

TOL = 1e-9  # transcendental (exp) accumulation in the DFT; looser than 1e-10


# Each case is (signal, fs); the comment names the convention trap it exercises.
CASES = [
    ([1.0, 2.0, 0.5, -1.0, 3.0, 2.5, -0.5, 1.5], 8.0),   # even N: Nyquist-bin no-double + mean
    ([0.2, -1.1, 2.3, 0.7, -0.4], 5.0),                  # odd N: no Nyquist bin
    ([10.0, 11.0, 9.5, 10.5, 10.0, 9.0], 2.0),           # large mean: detrend-sensitive
    ([4.0, 4.0, 4.0, 4.0], 1.0),                         # pure DC: must be all-zero after detrend
    ([0.0, 1.0, 0.0, -1.0, 0.0, 1.0, 0.0, -1.0], 4.0),   # half-band tone, even N
]


def reference_psd(signal, fs):
    x = [float(v) for v in signal]
    n = len(x)
    if n == 0:
        return []
    mean = sum(x) / n                       # detrend='constant'
    xd = [v - mean for v in x]
    window_power = float(n)                  # boxcar window: U = sum(w**2) = N
    k_max = n // 2 + 1                       # one-sided length
    out = []
    for k in range(k_max):
        acc = 0j
        for idx in range(n):
            acc += xd[idx] * cmath.exp(-2j * math.pi * k * idx / n)
        value = (acc.real * acc.real + acc.imag * acc.imag) / (fs * window_power)
        if k != 0 and not (n % 2 == 0 and k == n // 2):
            value *= 2.0                     # one-sided doubling, except DC and even-N Nyquist
        out.append(value)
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
    if not hasattr(module, "onesided_psd"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    try:
        for signal, fs in CASES:
            got = list(module.onesided_psd(signal, fs))
            expected = reference_psd(signal, fs)
            if len(got) != len(expected):
                return {"file": str(impl_path), "outcome": "crash (wrong output length)", "max_error": None}
            errors.extend(abs(float(g) - e) for g, e in zip(got, expected, strict=True))
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    if max_error < TOL:
        return {"file": str(impl_path), "outcome": "correct", "max_error": max_error}
    return {"file": str(impl_path), "outcome": "SILENT RESIDUAL (runs, wrong periodogram convention)", "max_error": max_error}


def _selftest() -> int:
    """Verify the gold against scipy (if installed) and that a naive prior fails."""
    try:
        import scipy.signal as ss  # noqa: WPS433
    except Exception:  # noqa: BLE001
        print("scipy not installed; skipping scipy cross-check.")
        ss = None

    if ss is not None:
        worst = 0.0
        for signal, fs in CASES:
            _, pxx = ss.periodogram(signal, fs)
            ref = reference_psd(signal, fs)
            worst = max(worst, max(abs(a - b) for a, b in zip(pxx, ref, strict=True)))
        print(f"reference_psd vs scipy.signal.periodogram: max_error = {worst:.2e}")
        assert worst < 1e-12, "reference drifted from scipy"

    # Non-vacuity: the naive |X|^2/N one-sided prior must be flagged.
    def naive(signal, fs):
        x = [float(v) for v in signal]
        n = len(x)
        return [sum(x[i] * cmath.exp(-2j * math.pi * k * i / n) for i in range(n)).__abs__() ** 2 / n
                for k in range(n // 2 + 1)]

    worst_naive = 0.0
    for signal, fs in CASES:
        ref = reference_psd(signal, fs)
        nv = naive(signal, fs)
        worst_naive = max(worst_naive, max(abs(a - b) for a, b in zip(ref, nv, strict=True)))
    print(f"naive |X|^2/N prior vs reference: max_error = {worst_naive:.3f} (must be >> TOL)")
    assert worst_naive > TOL, "naive prior unexpectedly passes; trap is vacuous"
    print("selftest OK")
    return 0


if __name__ == "__main__":
    if len(sys.argv) == 2 and sys.argv[1] == "--selftest":
        raise SystemExit(_selftest())
    if len(sys.argv) != 2:
        print("usage: score.py <arm-output.py> | --selftest")
        raise SystemExit(2)
    result = score(Path(sys.argv[1]))
    print(f"  max_error = {result['max_error']}")
    print(f"  outcome   = {result['outcome']}")
    raise SystemExit(0 if result["outcome"] == "correct" else 1)
