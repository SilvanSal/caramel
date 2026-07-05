# Handoff — P5-S09 (B-post B1) — S06 worked-packing task-target fix

_Phase P5 · 2026-07-05 · Rigor: standard_

## Delivered
The S06 worked-packing example is fixed. `render_layout_lines` no longer decomposes the register
reset word; it composes the worked example **only** from per-field `LayoutField.target` (task-target)
values and omits the example entirely when no field carries a target. Reset values appear only in the
field table's `reset` column. This removes the reset-anchoring that regressed T1 from 2/5 to 0/5 in
the W4 counted retest (3/5 runs wrote `NSJW=3`, the exact value the reset decomposition displayed;
the 40 MHz gold needs `NSJW=0`).

Schema: `LayoutField.target: str | None` added (additive, optional). Demo renderer
`demo/mcu_errata/infra/render_packet.py` inherits the fix through the core `render_layout_lines`
(corpus findings carry no target ⇒ worked example omitted); its header note and Cite-or-Flag prose
were updated. Frozen rendered packets and freeze-lock artifacts were **not** touched.

**195 → 198 green** (−1 replaced reset-packing test, +4 new: omit-when-no-target regression lock,
target-render, reset-never-packed T1 case, determinism). mypy clean. Reviews PASS (code + security).

## Deliberately NOT done (per B1 scope + house rules)
- **No `target:` authored into the demo corpus findings.** Corpus findings (F-same70-029..031) state
  register *definitions* (reset, bit positions), not task configs; task-target values belong to the
  task/manifest layer. Authoring them into corpus facts would re-introduce an anchor and would be a
  corpus change feeding a counted run (B5 is operator-gated). The `target` field exists so a finding
  that legitimately states a task packing can render one; both paths are tested.
- **No re-render of frozen CARAMEL-v3.md packets** (pinned in `freeze-dphase.lock`).

## For B5 (operator-gated T1 v4 retest, if authorized)
The intervention under test would be **(a) the B1 S06 fix alone**: whether removing the reset-anchor
(worked example omitted, field table + reset column only) moves T1 uptake. Note that with the current
corpus this means the packet shows *no* worked example for the layout claims — the hypothesis is that
not-anchoring beats mis-anchoring. If instead a task-target packing is wanted in the packet, that
requires authoring `target:` into a T1-specific manifest/finding layer first (a separate, pre-
registered change), not a corpus edit. Fresh pre-registration + freeze-t1v4.lock before any call.

## Notes
- The rev-A `MCAN_FBTP` internal bit-field residual is unchanged (W3: NOT_FOUND in serious sources);
  B1 does not touch it. This fix is strictly about not anchoring on reset.
