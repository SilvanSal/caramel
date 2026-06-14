---
id: S-helios-psd
citation: "Helios spectral benchmark, internal DSP calibration note v2 (fictional, synthetic experiment fixture — not a published PSD standard)."
integrity: green
source_format: other
extraction_confidence: high
human_checked: true
---

<!-- passage: window -->
The Helios spectral benchmark applies a periodic Hann window of length N to the input before
transforming, where N is the number of input samples: w[n] = 0.5 - 0.5*cos(2*pi*n/N) for
n = 0..N-1. The window power normalization factor is U = sum(w[n]^2), the sum of the squared window
values (not the squared sum of the window, and not N).
<!-- /passage -->

<!-- passage: scaling -->
The Helios PSD is one-sided: every frequency bin is doubled except the DC bin (index 0) and, when N
is even, the Nyquist bin (the last bin); those two bins are not doubled. The result is a power
spectral density, so it is divided by the sampling rate fs. A fixed private calibration gain
G = 1.37 multiplies the final density. No other normalization or rescaling is applied.
<!-- /passage -->

<!-- passage: assembly -->
With X = rfft(x * w), the real FFT of the windowed signal (length N//2 + 1), the Helios one-sided PSD
at bin k is PSD[k] = G * factor[k] * |X[k]|^2 / (fs * U), where factor[k] = 2 for doubled bins and 1
for the DC and Nyquist bins. The returned array has length N//2 + 1.
<!-- /passage -->
