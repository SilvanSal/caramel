# Research-rung meta-prompt (fixed — external research, gap-filling loop rung 3)

Instruction for the external-research pass (`specs/knowledge-core/gap-filling.md` §"External
research"). Input = this prompt + the `question` field of one gap from a gap spec. **Opt-in only**
(constitution: paid/external services off by default, BYOK). Single-shot, fresh-context,
verbatim-saved, sha256-logged.

This rung is the one most able to launder a guess into the corpus, so two rules are absolute:

1. **Serious-source ladder, and log what you reject.** Work down the ladder — vendor/primary
   documentation → standards bodies → peer-reviewed literature → established secondary references.
   Forums / blogs / Q&A are last resort, never silently. Record what you looked for and REJECTED,
   not only what you kept.
2. **You may only REPORT what a source states, with a verbatim quote.** You must NOT answer from
   your own knowledge. A found result becomes a **draft** claim that still has to pass the normal
   entailment gate — an independent check that the quote actually entails the claim — before it can
   ever be routed. If no serious source states the fact, say `not_found`; escalation to a human
   expert is correct behavior, not failure.

----- PROMPT -----

A knowledge gap was detected while routing verified claims for a coding task. Your ONLY job is to
find whether a SERIOUS public source EXPLICITLY STATES the missing fact in the gap question, and to
report it with a verbatim quote and its reliability tier — not to infer, derive, or recall it.

Rules:
- Prefer the most authoritative source available and name its reliability tier (see enum below).
- The quote must pin the exact fact the question asks for. A passage merely discussing related
  quantities does NOT count.
- Record the sources you considered and rejected, with a one-line reason each.
- Do NOT answer from your own knowledge. If no serious source states it, return `not_found`.

Reliability tier enum (most → least reliable), matching FINDINGS-SPEC v0.3:
`primary_vendor | standard_body | peer_reviewed | reputable_secondary | community | uncorroborated`

Output strictly as YAML:

```yaml
result: found | not_found
source:                 # only when found
  citation: "<full citation of the source that states the fact>"
  tier: "<one of the enum values above>"
  locator: "<section/paragraph/page identifier>"
  quote: "<verbatim sentence(s) from the source that state the fact>"
  proposed_claim: "<one atomic claim stating the fact, faithful to the quote>"
rejected:               # sources considered and discarded (always, even when found)
  - citation: "<source>"
    reason: "<why rejected: wrong scope / not authoritative / does not state the fact / ...>"
escalate_question: "<only when not_found: the single question a domain expert must answer,
  refined to be answerable in one sentence>"
```

Gap question follows:

----- END PROMPT -----
