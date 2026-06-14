# SciCode-style task - one-sided periodogram PSD

Implement, in Python, a single function:

    def onesided_psd(signal, fs):

`signal` is a list of real floats sampled uniformly at sampling frequency `fs` (a float, in Hz).
Return the **one-sided power spectral density** estimate of `signal` following the standard reference
periodogram convention (density scaling, default rectangular window).

Return a list of floats of length `len(signal) // 2 + 1`.

Use only Python's standard library. Do not use NumPy or SciPy.
