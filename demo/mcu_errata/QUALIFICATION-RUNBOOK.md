# SAME70 errata benchmark — qualification-screen runbook (self-contained handoff)

_2026-07-04. Execute top to bottom. Everything you need is in this repo or listed under
Environment. When done, deliver the Report (last section). Written for an agent with no other
context._

## Goal

Decide, with counted pre-registered runs, which of the 8 candidate tasks in
`demo/mcu_errata/tasks/SHORTLIST.md` qualify for the Caramel flagship benchmark. A task
QUALIFIES only if BOTH standard baselines fail it: (a) plain chunk+query RAG, (b) Graph-RAG.
Tasks a baseline solves are demoted to control rows (recorded, not deleted). This is the
operator's hard gate: "real problem = solvable AND no standard tooling can do it".

## Non-negotiable discipline (constitution + experiment law of this repo)

1. **Pre-register before any counted run**: task texts, arm definitions, N, retrieval k,
   GraphRAG query mode, and per-task-per-arm predictions committed to git FIRST.
2. **Freeze**: sha256-pin every subject-visible artifact (freeze.lock pattern — see
   `demo/prose_showdown_pilot/gaalas_21_v3/experiment/run_matrix_v3.py` modes freeze/collect).
3. **Single-shot subjects, no re-rolls, full attestation** (bundle sha256, model, session) —
   reuse `demo/_protocol/subject_api_runner.py` conventions.
4. **Never change `SUBJECT_MODEL`** in `.env` — it is `deepseek-v4-pro`, frozen for
   comparability with all prior counted runs. The cheap "flash" model is ONLY for GraphRAG
   indexing (its own settings file).
5. Honest nulls are wanted results. Record deviations; never silently fix a frozen artifact.
6. Do not touch anything under `demo/prose_showdown_pilot/` (frozen experiments).
7. Byte-pinned artifacts are written LF (`newline="\n"`); commit after each numbered step
   (format per `best-practices.md`).

## Environment (verified working 2026-07-04)

- Renode 1.16: `C:\Program Files\Renode\bin\Renode.exe` (also on user PATH as `renode`).
- ARM GCC 14.2.Rel1: `C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.2 rel1\bin`
  (add to PATH in your shell; session shells may predate the PATH change).
- Baseline-arms venv: `C:\Users\Admin\Documents\System_PM\.venv` — verified imports:
  rank-bm25 0.2.2, sentence-transformers 5.6.0, faiss-cpu 1.14.3, chromadb 1.5.9,
  graphrag 3.1.0. Pinned list: `C:\Users\Admin\Documents\System_PM\requirements-baseline-arms.txt`.
- `DEEPSEEK_API_KEY` in project `.env` (auto-loaded by subject_api_runner.load_dotenv).
- Vendor HAL clones (untracked, 223MB): `demo/mcu_errata/vendor/microchip/{asf3-sam-mirror,
  harmony-csp}`, commits pinned in `demo/mcu_errata/vendor-manifest.json`. Errata-relevant
  ASF drivers confirmed present: `sam/drivers/{mcan,pmc,rstc,supc,twihs,usbhs,wdt,xdmac}`.

## What already exists (do not rebuild)

- Frozen corpus: `demo/mcu_errata/raw/` (datasheet 2007pp + errata 42pp, sha256 in
  `raw-manifest.json`), page-tagged text in `extracted/`.
- Task shortlist T1–T8 with traps + predicate sketches: `tasks/SHORTLIST.md`. T1/T4/T5/T6 are
  the compositional qualification hopefuls; T2/T7 expected RAG-solvable controls.
- Plain-RAG baseline: `infra/rag_baseline.py` (deterministic BM25, `bundle` mode renders the
  retrieved-context block). Smoke-tested: 2370 chunks.
- Write-trace harness, PROVEN end-to-end and deterministic: `harness/run_trace.py`
  (bare-metal C → arm-none-eabi-gcc → headless Renode → ordered trace JSON). Platform:
  `harness/same70_trace.repl` (Cortex-M7, real memory map, Python write-logging stubs for
  MCAN0 @0x40030000 and SYSC/RSTC @0x400E1800; reads return all-ones so polling never hangs).
- Design doc + gold rules: `demo/EXPERIMENT-MCU-ERRATA.md` (write-trace predicates; HAL
  reference; non-vacuity; emulator-observability constraint).

## Tasks (in order)

### 1. Extend the trace platform

Add stub peripherals (same Python pattern as mcan0/sysc in `harness/same70_trace.repl`) for
every range T1–T8 touches: PMC @0x400E0600 (size 0x200), EEFC @0x400E0C00 (0x200), TWIHS0
@0x40018000 (0x400), USBHS @0x40038000 (0x1000), XDMAC @0x40078000 (0x1000), PIOA–PIOE
(0x400E0E00..0x400E1600, 0x200 each), WDT @0x400E1850 if not covered by sysc range. Tag each
stub distinctly (trace `periph` field). Caution: all-ones read fakes can take wrong branches
in code that tests for zero bits; if a reference driver misbehaves, give that stub a
per-offset read map instead (document it).

### 2. HAL reference traces

For each task T1–T8: build a minimal bare-metal reference program that calls the pinned ASF
driver code (preferred; `vendor/.../sam/drivers/...`) or, where ASF wiring is impractical, a
register-level init transcribed from the Harmony CSP PLIB — label which. Compile+run via
`harness/run_trace.py`, save `reference-traces/T<i>-hal.json`. Also build the
**workaround-free variant** (datasheet-naive init) for each: `reference-traces/T<i>-naive.json`.
If the HAL itself does not implement a task's workaround, record that and either drop the
task or mark its predicate `oracle-informed` (weaker claim class; still runnable).

### 3. Predicates

`predicates/t<i>.py`: pure function over trace JSON → PASS/FAIL + reason, per the sketches in
`tasks/SHORTLIST.md` (register offsets from the datasheet; document each offset with a page
cite as a comment). **Non-vacuity gate before freeze**: every predicate must PASS on
`T<i>-hal.json` and FAIL on `T<i>-naive.json`; wire that as a pytest-style check
(`predicates/test_nonvacuity.py`). A predicate that cannot get both is dropped with a note.

### 4. GraphRAG arm

- Workspace `infra/graphrag/`; `graphrag init --root .` then edit settings:
  chat model = **deepseek flash tier** (OpenAI-compatible, base `https://api.deepseek.com`,
  key from env; the operator explicitly wants the cheap/fast model for indexing).
  Embeddings: deepseek has NO embeddings endpoint — stand up a tiny local OpenAI-compatible
  `/v1/embeddings` server wrapping sentence-transformers (installed; pin the embedding model
  name in the settings and note it in the pre-registration). Known issue: the installed
  graphrag 3.1.0 does not expose `graphrag.config.enums.ModelType` — inspect the generated
  settings.yaml / package docs for the actual provider keys rather than assuming.
- **Index the SUBSET first** (operator decision): build `subset/` = full errata text + the
  datasheet chapters for MCAN, RSTC, PMC, EEFC, TWIHS, USBHS, SUPC, XDMAC, QSPI, PIO
  (slice `extracted/` by chapter headings; keep page tags; sha256 manifest). Index it; verify
  local + global query return sane answers; record token/cost usage. Escalate to full corpus
  only if subset retrieval is degenerate (and say so in the report).
- Query mode for the arm (local vs global vs both) is YOUR pre-registered choice — pick what
  a competent practitioner would use for "configure peripheral X per the docs" (likely local
  search) and freeze it.

### 5. Subject runner wiring

Subjects: single-shot `deepseek-v4-pro`, tools off, fresh session. The bundle for this
benchmark = SUBJECT-PROMPT + task text + the arm's context block ONLY (the corpus is
un-pasteable — that's the point; there is NO same-source full-text section here, unlike the
gaalas candidates). `subject_api_runner.py` assumes a `sources/` dir in same-source mode —
either add a bundle mode or write a thin candidate-local runner reusing its
`post_json`/attestation helpers (keep the attestation fields identical). Arms per task:
  - `A`    bare task (contamination probe)
  - `RAG`  task + `rag_baseline.py bundle` top-k (pre-register k, suggest 12)
  - `GRAG` task + GraphRAG answer/context for the same query budget
Subject output = one C function/file per the task text; the task text must specify the exact
function signature and that code must be freestanding (no HAL includes).

### 6. Pre-register + freeze

`tasks/T<i>.md` task texts (bare technical ask + silicon revision; NO mention of errata or
workarounds). README with the full matrix (8 tasks × 3 arms × N; N=3 suggested for screen
budget ≈ 72 calls), per-cell predictions, and the qualification rule:
**task qualifies iff RAG 0/N AND GRAG 0/N (and A 0/N confirms no contamination).**
Freeze.lock over task texts, arm contexts (RAG bundles + GRAG outputs are generated ONCE,
saved, hashed — retrieval runs before freeze, subjects after), predicates, reference traces,
platform, scorer. Commit before the first counted call.

### 7. Run + score + report

Run all cells; score every output: compile+trace via `run_trace.py` (compile failure =
`crash`, counted), predicate verdict, plus scan responses for a canary string of your choice
embedded in predicates/reference files (must never appear). Collect `results.json` +
`results.md` (counted table vs predictions, per-task qualification verdict, deviations,
GraphRAG indexing cost, everything frozen with hashes).

## Report back (deliverable)

1. Qualification table: task × {A, RAG, GRAG} counts → QUALIFIES / control / dropped(reason).
2. `results.md` + `results.json` committed; freeze.lock hash; list of commits made.
3. Infra notes: GraphRAG settings that worked (model names, embedding server), subset vs full
   decision, total API cost, any stub read-map overrides added.
4. Open problems found (honestly, including "baseline solved everything" if so).

STOP after the report — task authoring for the Caramel arms (knowledge extraction, findings,
bindings) is a separate next phase and NOT in this handoff.
