# Phase-0 Helios PSD task

Implement, in Python, a single function:

    def private_psd(x, fs):

returning the Helios spectral benchmark's one-sided power spectral density of the real-valued signal
`x` sampled at rate `fs`.

Inputs:

- `x` — a 1-D sequence of real samples (length N).
- `fs` — the sampling rate in Hz (float).

Use NumPy. Return a NumPy array of length `N // 2 + 1` (the one-sided spectrum).
