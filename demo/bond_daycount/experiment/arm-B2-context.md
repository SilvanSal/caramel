# Arm B2 - detailed prose (MODEL-GENERATED, no corpus) — PENDING

Per `demo/EXPERIMENT-PROTOCOL.md` §1, Arm B2 is the verbatim output of GPT-5.5-high given ONLY
`task.md` plus `demo/_protocol/B2-PROMPT.md` — no corpus, no findings, no source. The operator must
NOT write this content.

To populate:

1. Send GPT-5.5-high: `_protocol/B2-PROMPT.md` + `task.md`.
2. Paste the verbatim response below, replacing this placeholder.
3. Record model, date, and response sha256 in `results.json`.

Prediction (record before running): **B2 fails.** A detailed briefing can enumerate every day-count
convention (Actual/365, Actual/Actual, 30/360 US, 30E/360, 30E/360 ISDA) and even implement 30E/360
ISDA correctly — but it cannot know *which one this instrument's terms select*. With no instrument
terms in hand the model must guess, and the common default guess (Actual/365 or basic 30/360) diverges
on the month-end/February cases. Record the behaviour: a confident wrong-convention answer is
`silent_residual`; "the day-count convention is unspecified" is `flagged_assumption` (§4). This
candidate's criterion-6 is `~` (conventions are public), so the discriminating fact is the *selection*,
not a secret constant.

----- BEGIN MODEL OUTPUT -----

(pending)

----- END MODEL OUTPUT -----
