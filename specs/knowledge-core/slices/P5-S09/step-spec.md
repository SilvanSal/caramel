# Step Spec: P5-S09 — S06 worked-packing fix: task-target values, never reset

_Phase P5 (B-post B1) · Rigor: standard · 2026-07-05_

## Motivation (a core defect proven by a counted experiment)
The D-phase W4 counted retest REGRESSED T1 from 2/5 to **0/5**. Root cause (results-followup.md
§D-phase, REPORT.md §2.5): the S06 worked-packing example decomposes the register **reset** word
(`0x06000A03`, whose `NSJW = 3`) and displays `NSJW = 3`. The 40 MHz task's gold requires
`NSJW[31:25] = 0`; **3 of 5 runs wrote `NSJW = 3`** — exactly the value the table showed. On a task
whose correct field values differ from reset, a reset decomposition **anchors the subject on reset
values**. A falsifiable negative result about the S06 format, not about the corpus gap.

## Outcome
A worked packing example is rendered **only from task-target field values** — the values the bound
claim states for the task at hand (`LayoutField.target`). If no field carries a target, the worked
example is **omitted entirely** and the field table stands alone. Reset values appear only inside
the field table (the `reset` column, clearly labelled) and are **never** composed into a packed
example value.

For the current mcu_errata corpus (register-definition findings that carry `reset` but no
task-target values — task targets live in the task, not the corpus fact), the correct behaviour is:
field table with the reset column, worked example omitted. This removes the anchor precisely without
inventing task values into corpus facts.

## Schema delta (additive, backward-compatible)
- **`LayoutField.target: str | None = None`** — optional task-target value for this field (hex
  `0x…` or decimal), stated by the bound claim. Drives the worked packing example. Absent on every
  field ⇒ no worked example.
- No other schema change. `Layout.reset` / `LayoutField.reset` keep their meaning (reset word /
  per-field reset); they are display-only in the field table now.

## Rendering (`src/caramel/layout.py`, invoked by `packet.py`)
- Field table: unchanged (field, bits, derived width, reset).
- Worked packing example (`_worked_packing_lines`): collect fields with a parseable `target` and
  `bits`. If none ⇒ return `[]` (omit). Else render `worked packing (task target):`, one
  `name[bits] = 0xVALUE` line per target field (value masked to field width), then
  `named target fields assemble to 0x…` (OR of `target << lo`). The register `reset` is never read
  here.
- `packet.py` is unchanged: it already delegates to `render_layout_lines` in both flat and bound
  formats, gated on `finding.layout is not None`.

## Demo renderer port (`demo/mcu_errata/infra/render_packet.py`)
It calls the core `render_layout_lines`, so the fix is **inherited** (demo findings have no target ⇒
worked example omitted). Two edits: (1) header note recording the B-post B1 change; (2) the
`## Cite or Flag` prose no longer promises "a worked packing of each reset value" — it now describes
a task-target packing where the claim states one. Frozen rendered packets
(`arm-contexts/*/CARAMEL-v3.md`, pinned in `freeze-dphase.lock`) are **not** re-rendered.

## Eval
- E-P5-09.1 `test_worked_packing_omitted_when_no_target` — layout with a reset but no target ⇒ no
  `worked packing` line; the field table + reset column are present; the reset value never appears
  as a packed `name[bits] = …` value. (The T1 regression lock.)
- E-P5-09.2 `test_worked_packing_uses_task_target_values` — fields carry targets ⇒ the example shows
  `name[bits] = 0xTARGET` and assembles from targets.
- E-P5-09.3 `test_worked_packing_never_packs_reset_when_reset_differs` (the B1-mandated T1 case) —
  a field whose `reset` ≠ `target` (NSJW reset 3, target 0) ⇒ the worked example shows the target
  (`0x0`) and the reset value (`3`) is never packed.
- E-P5-09.4 `test_target_worked_packing_deterministic`.
- Updated: `test_worked_packing_example_shows_zero_fields` → replaced by the above;
  `test_layout_fixture_loads_and_renders` no longer asserts `matches reset` (fixture has no target ⇒
  example omitted).
- R-01: full existing suite green (195 at start).

## Scope guards / deferrals
- Pure rendering change over an optional field; no routing/gate/schema-role change.
- **Do NOT** author `target:` values into the demo corpus findings — corpus findings state register
  definitions, not task configs; task-target values belong to the task/manifest layer. Inventing
  them would re-introduce an anchor. The `target` field exists so a finding that legitimately states
  a task packing can render one; the regression tests exercise both paths.
- **Do NOT** edit frozen rendered packets or freeze-lock-pinned artifacts.
- The T1 v4 counted retest of this fix is **B5 (operator-gated)** — out of scope here.
