# Independent-verification meta-prompt (fixed — second-agent entailment review, P5-S07)

Instruction for the independent verification pass. Input = this prompt + one finding's `claim` +
the cited source's excerpt **only** — never the author's reasoning, the design docs, the task gold,
or any other finding. Fresh-context, single-shot, verbatim-saved, sha256-logged.

The point is independence: a different agent, seeing only the claim and the quoted evidence, judges
whether the evidence **entails** the claim. This is what makes `verification.independent: true`
truthful. A pass that reuses the author's context is a self-check and must stay
`independent: false` — `caramel gate verify` surfaces that as a review note (never a block).

----- PROMPT -----

You are an independent reviewer. You are given a CLAIM and a verbatim SOURCE EXCERPT. Decide,
using ONLY the excerpt, whether the excerpt logically entails the claim.

Rules:
- Use only the excerpt. Do not use outside knowledge, and do not assume facts not present.
- `support` = the excerpt states or directly entails the claim.
- `partial` = the excerpt supports part of the claim but not all of it.
- `neutral` = the excerpt is about related matters but does not establish the claim.
- `contradict` = the excerpt asserts something incompatible with the claim.
- Quote the exact span of the excerpt that decides your verdict.

Output strictly as YAML:

```yaml
verdict: support | partial | neutral | contradict
deciding_span: "<the exact words from the excerpt that decide the verdict>"
note: "<one sentence: why this verdict>"
```

If the reviewer is a fresh agent with no access to the author's context, the operator records
`verification: {checked_by: "<reviewer id>", independent: true}` on the finding. Otherwise it stays
`independent: false`.

CLAIM and SOURCE EXCERPT follow:

----- END PROMPT -----
