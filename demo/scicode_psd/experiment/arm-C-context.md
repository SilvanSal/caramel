# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [invariant] Reference periodogram subtracts the sample mean (constant detrend) before transforming.  (cite: S-spectral-conventions#detrend)
- [invariant] Reference PSD density divides squared magnitude by fs times window power: |X|^2 / (fs * sum(w^2)).  (cite: S-spectral-conventions#density-normalization)
- [invariant] Default reference window is boxcar (w[n]=1), so window power U = sum(w^2) = N.  (cite: S-spectral-conventions#window-default)
- [constraint] One-sided PSD doubles every bin except DC (k=0) and, for even N, the Nyquist bin (k=N/2).  (cite: S-spectral-conventions#onesided)
- [constraint] One-sided output length is floor(N/2)+1 (DFT bins 0..floor(N/2)).  (cite: S-spectral-conventions#length)
