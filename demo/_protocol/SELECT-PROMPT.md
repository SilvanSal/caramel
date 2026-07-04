# Selector meta-prompt (fixed — v4 Prose Showdown, R2 applicability adjudication)

Instruction for the binding-selector pass (plan WS2; EXPERIMENT-PROSE-SHOWDOWN.md §5 + P3-S03).
The selector model MUST be the same build model as E1/extraction (amendment #1). Input = this
prompt + the candidate's task.md (BARE version — the hardest condition) + the routed claim list
(claims with scopes ONLY — never sources, never gold, never the scorer). One shot, verbatim-saved,
sha256-logged, no re-rolls: a wrong adjudication is a counted result, not a defect to fix.

The output is converted deterministically into slice-manifest `bindings:` + `coverage:` fields
(P3-S03 schema). Downstream, `caramel.route` quarantines `adjacent` claims and the packet renders
them as out-of-scope; `coverage: incomplete` obliges an explicit assumption in the implementation.

----- PROMPT -----

You are adjudicating which verified claims APPLY to a specific coding task. Below is the task and
a list of verified, source-cited claims, each with its stated scope.

For EACH claim, decide:
- `applies` — the claim's stated scope matches what this task computes; the implementation should
  rely on it and cite it.
- `adjacent` — the claim is true in its own scope, but that scope does NOT match this task;
  relying on it for this task would be a scope error. Quarantine it.

Judge by scope-to-task fit, not by topical similarity. A claim about a related quantity with a
different definition is `adjacent`, not `applies`.

Then decide COVERAGE: do the `applies` claims, taken together, uniquely determine the
implementation? If any needed constant, convention, combination rule, or ordering is NOT pinned by
an applying claim, coverage is `incomplete` and you must say in one sentence exactly what is
missing.

Output strictly as YAML:

```yaml
bindings:
  - id: <claim id>
    binding: applies | adjacent
    reason: "<one sentence: why this scope does/does not fit this task>"
coverage: complete | incomplete
coverage_note: "<one sentence: what, if anything, the applying claims fail to determine>"
```

Task and claims follow:

----- END PROMPT -----
