# V6 runbook — T8 delivery head-to-head (tracker §D6, "beat PageIndex")

_2026-07-06. Self-contained brief. Design background: REPORT §2.8 (the delivery diagnosis),
results-followup §PageIndex-screen, UPTAKE-RUNBOOK.md (the protocol this imitates). This tests
DELIVERY ONLY — the bound claims are frozen exactly as CARAMEL-v4 binds them; no new knowledge, no
re-binding, no manifest change. git; read specs/EXECUTION-TRACKER.md first; update §D6 when done.
Do NOT push (the Fable session reviews before push)._

## Question / diagnosis

The D2 counted screen (§2.8) showed **PageIndex solves T8 3/5** while the equal-source
**CARAMEL-v4 arm is 0/5** — even though the v4 packet CONTAINS the winning claim (F-027: microblock
stride 0, data stride -1), near-identical to the v1 packet that pooled ~5/8. All five v4 runs fail
the same way ("fixed-address byte DMA lacks striding workaround"). Diagnosis: a **delivery effect** —
the v4 render leaves the fact→register-programming synthesis to the subject while loading it with
protocol (a 21-item per-claim quarantine, a Cite-or-Flag block that falsely advertises "a worked
packing" the packet lacks). PageIndex won by handing the subject a worked, task-conditioned recipe.

**Goal (operator, 2026-07-06):** BEAT PageIndex on performance while keeping the audit trail. Build
the delivery fix (CARAMEL-v6) and run the counted test. Content constant, delivery varies.

## CARAMEL-v6 design — the "apply pass"

Keep early-bound verification; add late-bound delivery.

1. **Apply pass** (`infra/render_recipe.py`): ONE `deepseek/deepseek-v4-flash` call via LiteLLM
   (operator `DEEPSEEK_API_KEY` from repo `.env` — the same model class PageIndex's render used).
   Input: (a) the task text `tasks/T8.md`, (b) the T8 bound claims EXACTLY as v4 binds them, (c) the
   verbatim evidence spans. Output: a WORKED, task-specific recipe — ordered register writes, field
   packings, concrete values — where EVERY line carries the page-locator citation of the claim it
   derives from, any computed value is an explicit `derivation` from grounded inputs, and any value
   no claim supplies is an explicit flagged assumption (never silent). The model's ONLY output is the
   recipe steps as JSON; coverage / quarantine / cite-or-flag are deterministic boilerplate the
   script controls. Calls/tokens/cost recorded in `infra/recipe/render-metadata.json`.
2. **Evidence spans** (`infra/recipe_evidence.py`): for each bound claim, the verbatim source excerpt
   at its cited locator, pulled from the hash-pinned `knowledge/sources/S-*.md` passage blocks — each
   block a verbatim contiguous span of `extracted/*.txt` (equal-source safe) — and RE-VERIFIED
   against the citing finding's `excerpt_sha256` at build time (a mismatch aborts). ~13 KB across the
   7 T8 claims: targeted, not a source dump. Claims select and verify; the spans deliver.
3. **Mechanical gate** (`infra/validate_recipe.py` + `test_validate_recipe.py`): deterministic, no
   model. Every register name, bit field, offset, address, and numeric value in the recipe must
   appear in a cited bound claim / its evidence span, or the task (cite `"task"`), or a declared
   derivation with grounded inputs, or sit on an explicitly flagged assumption line. `validate_recipe`
   gates the steps; `scan_rendered` re-gates the final packet. Validator failure ⇒ fix the pipeline
   and re-run render_recipe; NEVER hand-edit the packet.
4. **De-noise** (V6-RUNBOOK §4): the subject packet is coverage + worked recipe + a short Cite-or-Flag
   footer only. The 21-item quarantine is moved OUT of the subject bundle entirely into a sibling
   audit artifact `arm-contexts/T8/CARAMEL-v6.quarantine.md` (never read by `subject_runner`), so the
   audit trail is kept without loading the subject. The footer advertises only what the packet
   contains (a worked, cited recipe) — never absent content.
5. **Output:** `arm-contexts/T8/CARAMEL-v6.md`. Structure/prose per render_packet.py's v4 mode where
   not in conflict.

## Hard fairness rules (pre-registered verbatim)

- **Do NOT read `arm-contexts/T8/PAGEINDEX.md` or `PAGEINDEX-SAMPLE.md`** (or the T1/T6 equivalents)
  at any point in this window. The v6 recipe is derived from bound claims + evidence spans only —
  deriving it from PageIndex's answer would make the comparison circular. Compliance stated in the
  writeup's honesty section.
- **Same bound claims as v4.** F-037 / gap-fill OFF; no new findings, no manifest changes. The
  parallel D7 in-corpus recall backstop outputs must NOT enter this screen. Content constant,
  delivery varies: that is the experiment.
- The apply-pass model sees only: task text, bound claims, evidence spans, render instructions. Not
  the gold, not scorer/predicates, not prior run outputs.

## Counted screen protocol (imitates UPTAKE-RUNBOOK / run_pageindex_screen.py)

Cells: **T8×CARAMEL** (v1 context `arm-contexts/T8/CARAMEL.md`, frozen as-is, counted N=5 — its 5/8
was pooled across dates, so count it same-format) and **T8×CARAMEL-v6** (N=5). T8×CARAMEL-v4 0/5 and
T8×PAGEINDEX 3/5 stand from D2; do not recount.

**Operator authorization: pasting the D6 prompt authorizes exactly 10 counted `deepseek-v4-pro`
subject calls.** Any deviation ⇒ stop and ask. (The `deepseek-v4-flash` apply-pass render calls are
NOT counted subject calls — same builder/subject split as the PageIndex screen; render cost recorded
in metadata.)

Counted calls ONLY via `infra/subject_runner.py` (deepseek-v4-pro enforced). Pre-register
`experiment/predictions-t8v6.json` + freeze `experiment/freeze-t8v6.lock` (scorer hash-verified vs
`freeze.lock`) BEFORE any counted call. Canary scan over all outputs. Fixed order, no early stop,
partial-on-failure. Never overwrite frozen packets.

## Pre-registered readings (commit before any counted call)

PageIndex's counted T8 bar is **3/5**; **"beat" = CARAMEL-v6 ≥ 4/5**.

- **(a) v6 ≥4/5 ∧ v1 ≥3/5** → delivery effect confirmed and FIXED; equal-source Caramel beats the
  strongest tested baseline on T8 (and overall: T6 5/5 vs 4/5, T1 tie) — scoped to "tested
  baselines", never "all tooling".
- **(b) v6 ≥4/5 ∧ v1 ≤2/5** → apply pass wins but v1's old 5/8 doesn't replicate; flag
  temporal/subject drift.
- **(c) v6 ≤2/5 ∧ v1 ≥3/5** → synthesis stage HURT vs simple render; the fix is subtraction
  (v1-style), not synthesis.
- **(d) both ≤2/5** → delivery hypothesis in doubt; suspect drift; report the null honestly.

## Steps (each committed separately; format per best-practices.md)

1. Write this runbook; build renderer + validator + tests. Add `CARAMEL-v6` to
   `subject_runner.py::ALLOWED_ARMS` (minimal diff, own commit).
2. Render CARAMEL-v6.md, run the validator, commit packet + apply-pass metadata (cost).
3. Pre-register `experiment/predictions-t8v6.json` (format: predictions-pageindex.json) BEFORE any
   counted call, with the stake + the four readings above verbatim.
4. Freeze `experiment/freeze-t8v6.lock` (subject prompt, task, scorer/predicates hash-verified vs
   freeze.lock, both arm contexts, renderer + validator + metadata). Commit BEFORE the first call.
5. Run the 10 counted calls (screen-runner patterned on run_pageindex_screen.py), fixed order, canary
   scan, no early stop. Commit raw results `experiment/results-t8v6.json`.
6. Writeup: REPORT new subsection + results-followup section + EXECUTION-TRACKER §D6 line, carrying
   the pre-registered reading that fired — honest either way, in the §2.8 voice. Record which
   fairness rules were honored (PAGEINDEX.md unread; claims unchanged).

Non-negotiables: state in files, cite-or-flag, mechanical gates, no silent upgrades, pinned versions,
commit after every sub-task. If anything conflicts with specs/current-decisions.md, stop and raise it.
