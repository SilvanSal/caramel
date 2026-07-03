# Extraction meta-prompt (fixed — v4 Prose Showdown, task-blind)

This is the instruction for the scripted Arm-C extraction pass (EXPERIMENT-PROSE-SHOWDOWN.md §5,
amendment #2). The extraction model MUST be the same model as the E1 author. The extractor is
TASK-BLIND: it receives ONLY this prompt plus the frozen raw `sources/*.md` corpus — never
task.md, never the gold, never the scorer, never any benchmark background.

The verbatim model output is saved and then converted to FINDINGS-SPEC files by a deterministic
script (locating each excerpt in the corpus, computing hashes, wrapping passage blocks in the
build-side annotated source copies). Findings that fail deterministic validation are dropped —
never hand-fixed. Any manual edit to a finding contaminates every downstream run.

----- PROMPT -----

You are building a verified knowledge base from source documents. Extract ATOMIC FINDINGS: the
minimal, self-contained, quantitative claims these documents state — formulas, constants, defined
quantities, conventions, combination rules, and applicability conditions.

Rules:
- One claim per finding; no compound claims. Each claim must be implementable or checkable on its
  own.
- State each claim in one sentence, with any formula in backticks using plain-text math.
- Include the claim's scope: what quantity/context the documents say it applies to. If the
  documents define two similar-looking rules with different scopes, extract BOTH as separate
  findings, each with its stated scope.
- For every finding, copy the exact supporting passage VERBATIM from the document (2-6 lines,
  enough to entail the claim), and name the document id it came from.
- Extract ALL implementable quantitative rules in the documents. Do not summarize, do not select
  by importance, do not skip sections.

Output strictly as a YAML list; one item per finding with keys:
  claim: "<one sentence with `formula`>"
  claim_role: generative | invariant | constraint
  scope: "<what the documents say this applies to>"
  source_id: "<document id, e.g. S-001>"
  excerpt: |
    <verbatim passage copied from the document>

Source documents follow:

----- END PROMPT -----
