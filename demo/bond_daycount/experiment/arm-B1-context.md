# Arm B1 - sanitized prose briefing (pre-registered, never re-tuned)

(Give the agent task.md + the briefing below.)

## Background briefing (sanitized prose)

Accrued interest on a fixed-rate note is convention-sensitive. The result depends on the instrument's
day-count convention, and different conventions disagree most around month ends and February. The
same dates and rate can produce materially different accrued figures under different but individually
standard conventions, and a wrong choice still returns a plausible number that settles incorrectly.

Do not assume a default day-count. Use whatever convention the instrument's terms specify — including
how each endpoint is treated at month end — rather than substituting a more familiar one.
