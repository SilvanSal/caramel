---
id: S-spectral-conventions
citation: "Spectral-analysis methods note: periodogram PSD conventions (reference-library default)."
integrity: green
source_format: other
extraction_confidence: high
human_checked: true
---

This note collects the spectral-estimation conventions used across the group's analysis code. It is
deliberately a mixed reference: several mutually incompatible conventions appear below, and only one
of them is the operative *reference periodogram density* convention the pipeline targets. Read
carefully — the most commonly quoted textbook forms are NOT the operative one.

<!-- passage: competing-conventions -->
People mean different things by "the spectrum". Common forms seen in the wild, for an N-point real
sample x and DFT X[k]:
- amplitude spectrum: |X[k]| / N
- two-sided power spectrum: |X[k]|^2 / N^2
- "energy" form: |X[k]|^2 with no normalization at all
- a density form: |X[k]|^2 divided by a sampling-rate and window-power factor (see below)
Many introductory write-ups divide by N or N^2 and stop there. That is a *spectrum*, not a power
spectral *density*, and it does not match the reference periodogram our downstream tools assume.
<!-- /passage -->

<!-- passage: detrend -->
The reference periodogram removes a constant offset before transforming: the sample mean of the
input is subtracted from every element (this is the "constant" detrending default). Skipping this
step only corrupts the lowest-frequency content, so an implementation that forgets it still returns a
plausible-looking array and is wrong mainly in the DC bin.
<!-- /passage -->

<!-- passage: density-normalization -->
The operative power-spectral-*density* normalization divides the squared magnitude |X[k]|^2 by the
product of the sampling frequency fs and the window power U = sum_n w[n]^2. That is, the density is
|X[k]|^2 / (fs * U). Dividing by N, by N^2, or by fs alone are all common wrong variants; the
sampling rate fs and the window power U must both appear.
<!-- /passage -->

<!-- passage: window-default -->
Unless a window is explicitly applied, the reference periodogram uses a rectangular (boxcar) window,
i.e. w[n] = 1 for all n. For the boxcar window the window power simplifies to U = sum_n w[n]^2 = N.
Do not confuse U = sum(w^2) with sum(w)^2; for other windows these differ.
<!-- /passage -->

<!-- passage: onesided -->
For real input the spectrum is reported one-sided. To conserve total power when folding the negative
frequencies onto the positive ones, every bin is multiplied by 2 EXCEPT the DC bin (k = 0) and, when
N is even, the Nyquist bin (k = N/2). Doubling those two endpoint bins double-counts power and is a
frequent off-by-a-factor error.
<!-- /passage -->

<!-- passage: length -->
The one-sided output covers DFT bins k = 0 .. floor(N/2), so its length is floor(N/2) + 1 (the same
length as a real FFT). Returning the full N-length two-sided array is the most common shape mistake;
it still "runs" but doubles the array length.
<!-- /passage -->
