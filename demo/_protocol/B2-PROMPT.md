# Arm B2 meta-prompt (fixed)

This is the instruction sent to the target model to produce `arm-B2-context.md`. Send this verbatim,
followed by the candidate's `task.md` and the same frozen raw `sources/*.md` bundle that every
counted arm will receive. Send **nothing else**: no findings, no Arm C packet, no manifest, no
scorer, no prior runs, and no hints outside the raw source bundle. Save the model's verbatim reply
as the candidate's `arm-B2-context.md`.

----- PROMPT -----

You are about to be asked to implement the function described in the task below. Before writing any
code, write thorough background notes for an engineer who will implement it: explain the relevant
domain, the standard formulas and constants, the conventions that matter, and the mistakes that are
easy to make. Be detailed and concrete. Write the notes only — do not write the implementation yet.

Task and raw source material:

----- END PROMPT -----

Rationale: this is the realistic free alternative to Caramel: a user asking the model for detailed
domain notes from the same source material before coding. B2 is a strong control precisely because
it lets the model perform its own free-form extraction and explanation. If routed atomic findings
(Arm C) still beat it, the value is structured source-grounded routing, not merely "having facts."
