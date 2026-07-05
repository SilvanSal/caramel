# Security Review — P5-S03

_Security-Reviewer · 2026-07-05 · max_

**PASS** (no findings). The driver is offline: it composes existing offline primitives
(`load_corpus`/`load_manifest`/`load_sources` — all SafeLoader frontmatter reads —
`compute_dirty`, `validate`, `route`, `gap_spec`) and adds only JSON writes to an operator-supplied
`--out` directory. `test_loop_state_deterministic_and_offline` installs a socket trap for the whole
loop and it holds — no network, matching the deterministic-path budget.

The one side-effect boundary, `resolver`, is an **injected callable, default `None`** — the core
never invokes an LLM or a subprocess itself. The LLM-touching rungs (S05) pass themselves as the
resolver from the protocol layer, behind the BYOK abstraction; the core has no provider knowledge.

No untrusted string is used to build a path: `--out` is operator-chosen; finding/source ids flow
only through the already-guarded loaders (`excerpt.py`/`reliability.py` enforce the `S-…` id
allow-list). Enforcement direction is safe — `_gate_blocked` only *adds* to `dirty` (removes
findings from routing); it can never launder an invalid finding into the routed set.
