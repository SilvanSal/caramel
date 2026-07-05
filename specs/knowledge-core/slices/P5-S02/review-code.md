# Code Review — P5-S02

_Code-Reviewer · 2026-07-05 · standard_

**PASS.** Scope filtering is additive and byte-identity-preserving. `scope_exclusion_reason` is a
pure, first-match-wins predicate (device → revision → temporal); an empty task scope or a
scope-less/validity-less finding returns `None`, so scope-free findings route exactly as pre-S02.
`route` checks scope **after** dirty/adjacent, so a retracted or manifest-quarantined finding keeps
its existing classification (scope never masks a stronger quarantine). `scope_excluded` is sorted →
deterministic; `test_scope_routing_deterministic` shuffles corpus order 10× and locks the result +
rendered packet.

Byte-identity is enforced two ways in tests: `render_packet` with `TaskScope()` == without it, and
a no-scope corpus renders identically with or without a task scope — because the `applies:` line is
gated on `result.task_scope is not None AND finding.scope is not None`, and the OUT-OF-SCOPE section
on a non-empty `scope_excluded`. The 154-test suite (incl. all pre-S02 packet/route goldens) is
green, confirming no existing packet changed shape.

No advisory. `valid_to` exclusivity (`[from, to)`) is documented and boundary-tested.
