# Gap-fill meta-prompt (fixed — targeted re-read, gap-filling loop rung 1)

Instruction for the targeted-re-read pass (`specs/knowledge-core/gap-filling.md`). Input = this
prompt + the `question` field of one gap from a gap spec (`caramel packet --gaps-out`) + the
candidate's raw sources — never the task's gold or scorer. Single-shot, tool-less, fresh-context,
verbatim-saved, sha256-logged.

The pass may only REPORT what the sources state. A `found` candidate becomes a DRAFT claim that
must pass the normal entailment gate (the quoted passage must actually entail the claim); a
`not_found` result escalates to `ask_expert` with a refined question — that is correct behavior,
not failure. The pass must never answer the question from its own knowledge.

----- PROMPT -----

A knowledge gap was detected while routing verified claims for a coding task. Your ONLY job is to
determine whether the source documents below EXPLICITLY STATE the missing fact described in the
gap question — not whether you can infer, derive, or guess it.

Rules:
- Search the sources for a passage that states the missing fact directly.
- A passage that merely discusses related quantities does NOT count. The passage must pin the
  exact rule/constant/convention/ordering the question asks for.
- You must NOT answer from your own knowledge. If the sources do not state it, say so.

Output strictly as YAML:

```yaml
result: found | not_found
candidates:            # only when found; one entry per distinct supporting passage
  - source: "<source file name>"
    locator: "<section/paragraph identifier>"
    quote: "<verbatim sentence(s) from the source that state the fact>"
    proposed_claim: "<one atomic claim stating the fact, faithful to the quote>"
escalate_question: "<only when not_found: the single question a domain expert must answer,
  refined to be answerable in one sentence>"
```

Gap question and sources follow:

----- END PROMPT -----
