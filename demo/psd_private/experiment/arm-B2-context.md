# Arm B2 - detailed prose (MODEL-GENERATED, no corpus) — PENDING

Per `demo/EXPERIMENT-PROTOCOL.md` §1, Arm B2 is the verbatim output of GPT-5.5-high given ONLY
`task.md` plus `demo/_protocol/B2-PROMPT.md` — no corpus, no findings, no source. The operator must
NOT write this content.

To populate:

1. Send GPT-5.5-high: `_protocol/B2-PROMPT.md` + `task.md`.
2. Paste the verbatim response below, replacing this placeholder.
3. Record model, date, and response sha256 in `results.json`.

Prediction (record before running): **B2 fails.** A detailed model briefing may well recover the
standard PSD conventions (Hann window, `sum(w**2)` normalization, the one-sided factor of 2 with
DC/Nyquist exceptions, `1/fs` density scaling) — but it cannot supply Helios's private calibration
gain `G = 1.37`, which is an invented local fact. So B2 is predicted to be *close in shape but off by
the gain*. Note: this trap is only B2-resistant because of the private gain; record the behaviour
(silent_residual vs flagged_assumption) carefully.

----- BEGIN MODEL OUTPUT -----

(pending)

----- END MODEL OUTPUT -----
