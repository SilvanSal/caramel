# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [invariant] Helios one-sided PSD: with X = rfft(x*w) (length N//2+1), PSD[k] = G * factor[k] * |X[k]|^2 / (fs * U); returned length is N//2+1.  (cite: S-helios-psd#assembly)
- [invariant] Helios PSD is a density: the power is divided by the sampling rate fs.  (cite: S-helios-psd#scaling)
- [invariant] Helios applies a fixed private calibration gain G = 1.37 to the final density; no other normalization is applied.  (cite: S-helios-psd#scaling)
- [constraint] Helios PSD is one-sided: every bin is doubled except the DC bin (index 0) and, when N is even, the Nyquist bin (last); those two are not doubled.  (cite: S-helios-psd#scaling)
- [invariant] Helios applies a periodic Hann window of length N to the input: w[n] = 0.5 - 0.5*cos(2*pi*n/N) for n = 0..N-1.  (cite: S-helios-psd#window)
- [invariant] Helios window power normalization is U = sum(w[n]^2), the sum of squared window values (not the squared sum, not N).  (cite: S-helios-psd#window)
