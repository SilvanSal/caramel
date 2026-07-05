# Handoff — P5-S05 → P5-S06

_Phase P5 · 2026-07-05 · Rigor: max_

## Delivered
External research rung — protocol/demo layer, opt-in, BYOK. `demo/_protocol/RESEARCH-PROMPT.md`
(serious-source ladder, rejected-source log, strict YAML, "never answer from your own knowledge") +
`demo/_protocol/research_runner.py`: `materialize_found` writes a researched Source (ladder tier +
rejected log) + a **draft** claim with no entailment verdict; `escalate_not_found` writes an
ask_expert escalation; a BYOK single-shot caller (off by default, `--dry-run` no network, provider
abstracted). No `src/caramel/` change — the runner reuses `validate`/`verify_eligibility` unchanged.

**174/174 green** (168 + 6). Containment proven: the draft cannot route until entailment is
independently verified; a fabricated source is rejected by the excerpt floor. Reviews PASS.

## Deferred (not done — do NOT write demo/mcu_errata/)
- **D2 live smoke test** (rev-A `MCAN_FBTP` field positions): needs the mcu_errata corpus, blocked
  by the concurrent GRAG-v2 agent. Mechanism + fixtures done; the live pre-registered run rides
  with D1/D2.

## For P5-S06 (packet rendering — structured layout facts — standard, core)
- Back in `src/caramel/` (this is a core packet-rendering slice, not protocol layer).
- Register-layout / structured-table claims should render in packets as an explicit **field table**
  (field, bits, width, reset) + a **worked packing example** where the claim set supports one —
  not prose. Evidence: T1's two inspected failures missed nominal `NSJW==0` packing that *was* in
  the packet, but as prose (an uptake failure, not a routing failure).
- The renderer needs the structured layout data. Options: (a) parse it from the claim text (brittle),
  or (b) add an optional structured `layout:` block to the finding (field/bits/width/reset rows) that
  packet rendering consumes. Prefer (b) — a small optional schema field (like S01's `scope`),
  populated for register-layout findings, empty for everyone else. Keep it **optional** so non-layout
  packets are **byte-identical** to pre-S06 (the same regression-lock discipline as S02).
- **Eval:** a layout finding renders the field table + worked example; snapshot tests for the
  renderer; existing non-layout packets unchanged. **Implement with fixtures** — the live T1
  CARAMEL-v2 re-render is deferred to D2 (mcu_errata write). Note it.

## Carried advisories
- (S03) stalemate labels `budget_exhausted`. (S01) reliability cap scoped to direct sources.

## Next: P5-S06 — packet layout rendering (standard, core).
