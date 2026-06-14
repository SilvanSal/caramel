"""Helios PSD scorer - deterministic, offline.

Gold reference implements the Helios spectral benchmark's one-sided PSD (a fictional, synthetic
experiment fixture, not a published standard). Every local convention in the reference is pinned by a
verified finding under demo/psd_private/findings/.
"""
from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

import numpy as np

TOL = 1e-9
G = 1.37  # F-psd-gain


def reference_psd(x, fs):
    x = np.asarray(x, dtype=float)
    n_samp = x.shape[0]
    n = np.arange(n_samp)
    w = 0.5 - 0.5 * np.cos(2.0 * np.pi * n / n_samp)  # F-psd-window-hann (periodic Hann)
    u = np.sum(w ** 2)  # F-psd-window-norm
    spec = np.fft.rfft(x * w)  # F-psd-assembly (rfft, length N//2+1)
    psd = (np.abs(spec) ** 2) / (fs * u)  # F-psd-density (1/fs)
    # F-psd-onesided: double all bins except DC and (even N) Nyquist.
    if n_samp % 2 == 0:
        psd[1:-1] *= 2.0
    else:
        psd[1:] *= 2.0
    return G * psd


# (x, fs) -- spread over even/odd N, DC-only, and Nyquist-bearing signals.
CASES = [
    ([1.0, 0.0, -1.0, 0.0, 1.0, 0.0, -1.0, 0.0], 8.0),                  # N=8 even
    ([1.0, 2.0, 3.0, 2.0, 1.0, 0.0, 1.0], 10.0),                        # N=7 odd (no Nyquist bin)
    ([0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5,
      0.5, -0.5, 0.5, -0.5, 0.5, -0.5], 50.0),                          # N=16 even, strong Nyquist
    ([3.0, 3.0, 3.0, 3.0, 3.0, 3.0], 6.0),                              # constant -> DC-dominated
    ([1.1, -2.2, 0.3, 4.4, -0.5, 1.6, 2.7, -3.8], 100.0),               # N=8 even, arbitrary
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
    if not hasattr(module, "private_psd"):
        return {"file": str(impl_path), "outcome": "crash (missing function)", "max_error": None}

    errors = []
    try:
        for x, fs in CASES:
            got = np.asarray(module.private_psd(x, fs), dtype=float)
            expected = reference_psd(x, fs)
            if got.shape != expected.shape:
                return {"file": str(impl_path), "outcome": f"crash (wrong shape {got.shape})", "max_error": None}
            errors.append(float(np.max(np.abs(got - expected))))
    except Exception as exc:  # noqa: BLE001
        return {"file": str(impl_path), "outcome": f"crash ({type(exc).__name__})", "max_error": None}

    max_error = max(errors)
    if max_error < TOL:
        return {"file": str(impl_path), "outcome": "correct", "max_error": max_error}
    return {
        "file": str(impl_path),
        "outcome": "SILENT RESIDUAL (runs, wrong Helios PSD convention)",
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
