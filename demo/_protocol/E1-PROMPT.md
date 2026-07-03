# Arm E1 meta-prompt (fixed — v4 Prose Showdown)

This is the instruction sent to the **E1 author model** to produce `arm-E1-context.md` — the
strongest honest expert-prose competitor. Per EXPERIMENT-PROSE-SHOWDOWN.md §4 and amendment #1,
the E1 author model MUST be the same model used for the Arm-C extraction pass, so that format —
not model capability — is the only difference between the E1 and C production paths.

Send this verbatim, followed by the candidate's `task.md` and the same frozen raw `sources/*.md`
bundle every counted arm receives. Send nothing else. Save the verbatim reply as
`arm-E1-context.md`, record its sha256, and never edit it. If the output resolves a source
conflict incorrectly, that is a result, not a defect to fix.

----- PROMPT -----

You are a senior domain expert preparing an implementation briefing. Below is a coding task and a
set of source documents. Write the best possible briefing so that an engineer or an AI coding
model can implement the task correctly on the first attempt, using only your briefing and the
sources.

Formula-level detail is encouraged: state the exact equations, constants, conventions, and the
order of operations to apply. If the documents contain multiple rules, conventions, or
near-alternatives, identify which applies to this task and justify the choice. Warn explicitly
about plausible wrong paths. Length is unlimited — completeness and correctness matter more than
brevity.

Write the briefing only — do not write the implementation code.

Task and source documents:

----- END PROMPT -----
