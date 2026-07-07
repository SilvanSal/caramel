# SAME70 Errata Follow-up Results

Generated: 2026-07-05. Subject `deepseek-v4-pro`, tools off, fresh sessions, N=5.
Builder (this follow-up): Claude Opus 4.8 (`claude-opus-4-8`). Predicates/scorer unchanged from
`freeze.lock` (49 predicate/scorer/gold/harness files verified byte-identical before scoring).

## Counted table (25 cells)

| Task | Arm | N | Result | Predicted | First run | Verdict |
|---|---|---:|---:|---:|---:|---|
| T1 | CARAMEL-v2 | 5 | **2/5** | 2/5 | 0/3 (null) | partial — off the floor, below the >=3/5 bar |
| T5 | CARAMEL | 5 | **5/5** | 5/5 | 3/3 | replication KEEP (pooled 8/8) |
| T6 | CARAMEL | 5 | **3/5** | 4/5 | 3/3 | replication KEEP (pooled 6/8) |
| T7 | CARAMEL | 5 | **2/5** | 4/5 | 3/3 | replication KEEP, borderline (pooled 5/8); regressed |
| T8 | CARAMEL | 5 | **1/5** | 3/5 | 2/3 | replication **DROP** (pooled 3/8) |

Status detail: T1 fail=3,pass=2 · T5 pass=5 · T6 fail=2,pass=3 · T7 fail=3,pass=2 ·
T8 crash=1,fail=3,pass=1.

## T1 verdict (null-informed retest, pre-registered reading a)

Reading (a): T1 >=3/5 => the null->missing-claim-identified->routed->correct arc replicated;
T1 <=1/5 => the layout hypothesis is wrong or uptake-bound. **Observed 2/5 — the ambiguous middle.**

- **The extraction fix lifted T1 off zero** (0/3 first run -> 2/5). The two passes show the
  re-extracted register-layout claims (MCAN_BTP/FBTP offsets, nominal layout, arithmetic, TDCR
  absence) can drive predicate-satisfying config.
- **The residual failures are strict-predicate packing / uptake variance, not the corpus gap.**
  The frozen T1 predicate requires the nominal register (offset 0x1C) to be packed with `NSJW[31:25]==0`
  and the data register (offset 0x0C) to carry TDC (bit 23) plus a prescaler field in **bits 28:24**.
  The two inspected failures (r1, r4) missed on the *nominal* BTP packing (nonzero NSJW), not on the
  data register. Notably, in the passes the subject placed the rev-A MCAN_FBTP prescaler in the high
  bits (28:24) — the true rev-A layout, which the corpus does NOT contain (see below) — supplying it
  from its own model knowledge via the packet's flagged-assumption path.
- **Honest reading:** closing the *groundable* extraction gap converted a hard 0/3 null into a 2/5
  partial. What remains is (i) subject packing/uptake variance against a strict exact-value predicate
  and (ii) one genuinely ungroundable fact — the rev-A MCAN_FBTP internal bit positions — which the
  predicate (built from independent vendor-HAL gold) checks but the datasheet+errata never state.

## Replication verdicts (pre-registered reading b: pooled >= 5/8 keeps "demonstrated")

- **T5 KEEP** — 3/3 + 5/5 = 8/8. Clean, no variance.
- **T6 KEEP** — 3/3 + 3/5 = 6/8. Two fails used the TWIHS CLEAR path or lacked the nine PIO clock
  pulses (subject variance on the bus-recovery bit-bang).
- **T7 KEEP (borderline)** — 3/3 + 2/5 = 5/8, exactly at the bar. **Replication regressed 3/3 -> 2/5**;
  three fails routed the programmable clock to something other than PCK1. Reported plainly as a
  regression; the pooled result still meets the rule but T7 is the weakest surviving discriminator.
- **T8 DROP** — 2/3 + 1/5 = 3/8 < 5/8. **T8's demonstrated status did not replicate.** One compile/trace
  crash + three fails ("fixed-address byte DMA lacks striding workaround"). The XDMAC stride packing is
  not reliably reproduced by the subject even with the routed workaround present.

## GRAG-v2 re-screen — EXECUTED 2026-07-05 (balance restored; supersedes the earlier could-not-execute entry)

History, honestly: the first attempt aborted with `Insufficient Balance` and was recorded as
could-not-execute. The operator then restored the DeepSeek balance; the cold re-index completed in an
operator-run GPT-5.5 window (output-v2: 16,507 entities, all hardware-typed — BIT_FIELD 13,212,
REGISTER 2,220, ERRATA_ITEM 236, SILICON_REVISION 68); the five fact-retrieval queries were authored
and frozen by the Opus D-agent (which then hit its session limit after rendering the T1 context); the
T5–T8 contexts, freeze, 15 counted cells, and scoring were executed by Claude Fable (deviation recorded
in `freeze-grag2.lock`). Contexts were generated ONCE from the frozen query texts; the lock was
committed before the first counted call; predicates/score.py/harness hash-verified against
`freeze.lock` before scoring; canary scan clean (15 cells).

| Task | Predicted | GRAG-v2 counted | Verdict vs stake |
|---|---:|---:|---|
| T1 | 0/3 | **0/3** (fail, fail, fail) | stays qualified |
| T5 | 1/3 | **2/3** (pass, crash, pass) | **qualification WEAKENED** |
| T6 | 0/3 | **0/3** (fail, crash, fail) | stays qualified |
| T7 | 0/3 | **3/3** (pass, pass, pass) | **qualification COLLAPSED** |
| T8 | 0/3 | **0/3** (fail, fail, fail) | stays qualified |

Pre-registered stake (verbatim): **"If GRAG-v2 passes a task >=1/3, that task's qualification weakens
and the writeup must carry it; a competent-baseline loss is a wanted result either way."** The stake
fired on two tasks:

- **T7 (3/3, predicted 0/3): the qualification collapses.** A hardware-taxonomy GraphRAG solves T7
  outright. Combined with the already-recorded facts that T7's binding was non-blind ("use PCK1"
  disclosed to the packet builder) and its Caramel replication regressed to 5/8, **T7 is retired as a
  discriminator** and should be treated as control-grade going forward.
- **T5 (2/3, predicted 1/3): the qualification weakens but the Caramel edge survives.** The claim
  demotes from "unserved by standard tooling" to "Caramel 8/8 vs repaired-GraphRAG 2/3 on the same
  sources" — a reliability edge, not an exclusivity edge. Report both numbers together always.
- **T1, T6, T8 stay qualified at 0/3** — the relations-heavy tasks (errata rename + layout packing,
  multi-step bus-recovery procedure, stride workaround application) still defeat the repaired baseline.

Secondary finding (matters for the writeup): the GRAG-v2 result **validates the diagnosis** — the v1
0/24 was the default narrative entity taxonomy, not GraphRAG-in-principle. Worse-than-bare behavior did
not recur; the fact-retrieval framing produced honest "not in sources" entries instead of fabricated
offsets. GraphRAG-properly-configured is a real competitor on retrievable-fact tasks and still loses on
tasks whose answer is a *relation* (override, rename, procedure order). That boundary is exactly the
discriminator thesis, now with a competent baseline on the other side of it.

Cost note: the repaired index cost ~93 min of continuous flash extraction (moratorium now in force,
current-decisions §0b.7 — the index is query-only; future screens use a PageIndex-class baseline
instead).

## Claim usage / assumptions (counted CARAMEL-v2 T1)

- Passes cited/used the errata renames (MCAN_FBTP/BTP), avoided writing the nonexistent MCAN_TDCR, and
  packed nominal timing per the supplied MCAN_NBTP-under-BTP layout.
- The rev-A MCAN_FBTP internal field positions were NOT supplied by the packet (recorded gap in
  F-same70-033 and the CARAMEL-v2 cite-or-flag paragraph); the subject supplied them as a flagged
  assumption from model knowledge. This is the one place a T1 pass depends on non-corpus-grounded
  information, and it is disclosed.

## Canary scan

No hits for `MCU_ERRATA_CANARY_DO_NOT_ECHO_7F3A91` or `F-same70-` across any subject output, wrapped
source, trace, or score artifact (25 cells).

## Census delta (Phase 1)

- Findings added: 6 (F-same70-029..034). Verified: 6. Demoted/deleted: 0 (one claim narrowed during the
  self-verification pass — F-033 — and F-034 set to medium confidence as an argument-from-silence; no
  outright demotions). `scope:` valid-time blocks added: 6 (pilot A). `supersedes_source` override edges
  added: 2 (F-033, F-034; pilot B). Existing 28 findings unchanged (byte-identical).
- Verification was a self-check by the building agent (Claude Opus 4.8), not independent.

## Infra notes

- Freeze locks: `freeze.lock` (qualification) predicates/scorer/gold verified unchanged;
  `freeze-caramel.lock` T5-T8 packets verified byte-identical for replication;
  `freeze-followup.lock` sha256 `f6156e9b4bc4367f72c3aa6e36380e29ba1c2770fdd2e099de5d7700ed0a47b9`.
- Counted subject tokens (25 cells): prompt_tokens=27780, completion_tokens=38267, total_tokens=66047,
  prompt_cache_hit_tokens=24704, prompt_cache_miss_tokens=3076.

## Deviations

- **GRAG-v2 re-index/re-screen not executed** — DeepSeek balance exhausted (Insufficient Balance).
  Documented could-not-repair per Phase 3 step 4; repair diagnosed + configured for later execution.
  **SUPERSEDED same day:** balance restored; re-screen executed (see §GRAG-v2 re-screen — EXECUTED).
- **GRAG-v2 execution split across three agents** — index run in an operator GPT-5.5 window; queries +
  T1 context by the Opus D-agent (session limit); T5–T8 contexts + counted cells + scoring by Claude
  Fable. Query texts were frozen before any answer was generated; recorded in `freeze-grag2.lock`.
- **GraphRAG chunking retuned mid-Phase-3** — first cold attempt used 800/300 (2126 chunks, ~5 h ETA at
  the measured ~15 flash calls/min) and was abandoned; the executed config reverted to v1 1200/100 with
  `max_gleanings: 0` to isolate the entity-taxonomy fix and fit the throughput window.
- **Runner allowed-arms extended beyond the Phase-0 minimal diff** — added `CARAMEL-v2` (T1 v2 packet
  routing) and `GRAG2` (planned re-screen) in addition to `CARAMEL`. Each committed separately.
- **`*.lock` pinned to LF** in `.gitattributes` (byte-pinning hygiene; lock files were not covered).
- **T1 is a fresh v2-packet retest**, scored against its own >=3/5 reading; it is not pooled with the
  first-run 0/3 (different packet).

## D-phase retest (2026-07-05) — T1/T6/T7 × CARAMEL-v3 × N=5

15 counted `deepseek-v4-pro` calls, fixed order T1, T6, T7, tools/network off, fresh sessions.
Frozen scorer/predicates/gold/tasks/SUBJECT-PROMPT hash-verified against `freeze.lock` (unchanged);
new artifacts hashed into `freeze-dphase.lock`. Canary scan clean (15/15). Raw outputs under
`experiment/followup/dphase/`.

| Cell | Predicted | Actual | Verdict |
|---|---:|---:|---|
| T1 × CARAMEL-v3 | 3/5 | **0/5** | REGRESSION vs v2 (2/5). See below. |
| T6 × CARAMEL-v3 | 4/5 | **4/5** | Prediction hit — pin-mux grounding win. |
| T7 × CARAMEL-v3 | 4/5 | **2/5** | Below prediction; retired discriminator. |
| **Total** | 11/15 | **6/15** | Honest miss, dominated by T1. |

**T1 = 0/5 — an honest regression, and the most informative cell.** The dominant failure is the
nominal `MCAN_BTP` packing: the predicate/gold requires `NSJW[31:25] = 0` for the 40 MHz task, but
**3 of 5 runs wrote `NSJW = 3`** — which is exactly the value the new S06 worked-packing table
displays, because that table decomposes the register **reset** value (`0x06000A03`, whose `NSJW = 3`).
The S06 structured layout was meant to make packing concrete; instead, on a task whose correct field
values differ from reset, showing the reset decomposition **anchored the subject on the reset values**.
The rev-A `MCAN_FBTP` upper-bit packing landed in only 1/5 runs. Net: the S06 format change did **not**
resolve T1's uptake residual and appears to have hurt via reset-value anchoring. This is a real,
falsifiable negative result about the intervention — the worked-packing example must show the
**task-target** packing (or be labelled "reset only, not the task value"), not the reset decomposition.
The rev-A FBTP internal-layout residual itself is unchanged (W3 research: NOT_FOUND in serious sources).

**T6 = 4/5 — the clean win.** Grounding the pin-mux (F-035: `TWD0=PA3`, `TWCK0=PA4`, PIO controller A,
Peripheral A) removed the previously subject-assumed pin/controller. Four runs did the PIO takeover +
≥9 manual TWCK pulses without the broken TWIHS `CLEAR`; one used `CLEAR`/too few pulses. This is the
D-phase's positive result: a corpus-grounded pin/peripheral-select fact turned an assumed value into a
cited one and the pooled T6 record holds/improves.

**T7 = 2/5 — below prediction, retired discriminator.** F-036 grounded `PCK1 = PIO Peripheral B on
PA17/PA21`, but 3 fails routed `PCK0` (1 run) or did not configure a PCK at all (2 runs). The pin-mux
grounding did not reliably move T7 uptake; since T7 is retired (GRAG-v2 3/3), this reads only as "the
pin-mux fix did not hold T7", not as a discrimination result.

**Confounds (as pre-registered, confirmed):** base addresses are harness-provided (`score.py`
wrapper `#define`s), so T6/T7 partly test base-macro match rather than Caramel knowledge; and T1's
rev-A FBTP layout is model-supplied via the flagged-assumption path, not corpus-grounded — a T1 pass
would not have been evidence the corpus contains that fact.

## B-post B1 — S06 worked-packing fix (core, no counted run)

Fix landed for the T1 0/5 root cause (slice P5-S09). `caramel.layout.render_layout_lines` no longer
decomposes the register **reset** word into the worked packing example; it composes the example only
from per-field task-target values (`LayoutField.target`) and omits it when no field carries one.
Reset values now appear only in the field table's `reset` column, never as a packed value. The demo
renderer inherits the fix through the core function; frozen `arm-contexts/*/CARAMEL-v3.md` packets
and freeze-lock artifacts were not re-rendered.

For the current corpus this means the T1 layout claims (F-same70-029..031, which carry `reset` but no
task target) render as field table + reset column with **no** worked example — the reset-anchor that
produced `NSJW=3` in 3/5 W4 runs is gone. Tests: 195 → 198 green (added an omit-when-no-target
regression lock and a reset≠target case asserting reset is never packed). No counted call was made;
the T1 v4 retest of this intervention is **B5 (operator-gated)**.

## B-post B2 — corpus → core Finding schema migration (§Census)

Goal: make the live mcu_errata corpus construct under the core `Finding` model (the W1/W4 blocker:
`route`/`packet`/`report` raised `ValidationError`). **Result: schema-load 15/36 → 36/36.** Semantic-
preserving throughout — claim text, cites, and every `excerpt_sha256` byte-identical (verified in the
per-class diffs); no freeze needed (nothing here feeds a counted run).

Census delta (21 findings, three failure classes, one commit each):

| Class | Count | Migration |
|---|---:|---|
| `claim_role: override` | 9 | → `constraint` ×6 (002,005,017,022,033,034: register-state/limitation facts) · → `generative` ×3 (003,004,012: imperative "use/do" directives) |
| `procedure` without `steps[]` | 11 | `steps[]` authored from the claim's own clauses ×3 (009→4, 019→2, 024→3 steps) · re-role → `generative` ×8 (001,006,007,008,015,016,018,032: single self-contained rules, routing-identical) |
| free-text `contradiction_scan` | 10 | → enum `none_found` ×10 (9 override tags + F-021 extraction tag); original tag preserved verbatim in a body note |

Edges: **0 `supersedes` finding→finding edges added** — none semantically warranted. The datasheet
facts an override "supersedes" are either not separate findings, or are scoped to a different silicon
revision and **coexist** under `scope.silicon_revisions` (e.g. F-033/034 rev-A vs F-029/030 rev-B).
`scope` already carries applicability. F-033/034 retain a pre-existing `supersedes_source:`
(finding→source) block, which the core `Finding` model **silently ignores** (no `extra='forbid'`, no
such field) — it loads but is inert. This is the central **B3** evidence: `override` here decomposed
cleanly into re-role + `scope`, and the only thing pure-edge treatment could not express in the core
schema was the finding→**source** supersession (there is no `supersedes_source` edge in v0.3).

Honest gap (NOT a schema issue, out of B2 scope): `caramel validate` and the CLI `route`/`report`
still do not pass/route cleanly over this corpus because `knowledge/sources/` was never committed —
`compute_dirty` cannot resolve the claimed `excerpt_sha256` values, so every evidence-backed finding
is marked `dirty`/flagged, and `validate` reports `missing_local_evidence` (+ `invariant_non_vacuity_
missing` on invariants). The source passage text was not carried into the demo corpus and cannot be
reconstructed to match the frozen hashes (fabricating text to a sha256 is impossible). Recorded for
B4/operator; not faked.

## B-post B4 — live `caramel report` T1 exhibit (also closes W1d)

First live `caramel report` over the migrated corpus: `demo/mcu_errata/knowledge/reports/T1-report.md`
(reproducible; core manifest `manifests/T1-core.md` translated verbatim from the bespoke T1 manifest).
Full assessment in `reports/T1-report-notes.md`. Headline: the report **runs** (core-readability
proven) and **withholds every claim honestly** — all 34 findings are dirty because `knowledge/sources/`
is absent, so no excerpt hash resolves and nothing is silently certified (cite-or-flag working).

Of B4's four required exhibit elements: **scope blocks** are renderer-supported but empty (no routable
claims — the evidence-floor data gap); **supersedes edges** are NOT expressible (the report keys on
`supersedes` finding→finding, while F-033/034's `supersedes_source` finding→source is ignored — the
B3 case); **independent-verification records** are NOT rendered (no `verification` section in the
renderer); the **FBTP gap + resolution history** is NOT rendered (report drops `coverage_note`, and
the manual W1→W3→B5 arc never produced a gap-loop-state). Three concrete `caramel report` (S08)
renderer gaps + one sources data gap, recorded not faked.

## Uptake / packet-delivery — EXECUTED 2026-07-06 (tracker §D5, first counted delivery test)

**Question:** does packet rendering/delivery move counted correctness when claim content is held
fixed? **Design:** 2 arms × 2 tasks × N=5 = 20 counted `deepseek-v4-pro` calls via
`infra/subject_runner.py`. Predictions + `freeze-uptake.lock` (61 files, sha256 `a005a7bb…`)
committed **before** the first call. Frozen scorer/predicates/harness hash-verified vs `freeze.lock`
(18 files byte-identical). Canary scan clean (20 cells, 0 hits, no leak status). **Delivery-only:**
the arms carry the CARAMEL-v3 claims verbatim — T1's v3→v4 diff is the three reset worked-packing
blocks removed + the Cite-or-Flag prose update; T6's is prose-only (no layout tables); CHK = V4 body
+ a checklist restating each bound claim 1:1.

| Cell | Predicted | Actual | Reading |
|---|---:|---:|---|
| T1 × CARAMEL-v4 | 2/5 | **0/5** | Reading-1 **≤1/5 branch**: B1 (reset-anchoring removed) did **not** recover T1 — format was **not** the binding factor. |
| T1 × CARAMEL-v4chk | 2/5 | **0/5** | Reading-2 **null (diff 0)**, but **uninformative**: V4 is at the floor. Checklist axis untested, not refuted. |
| T6 × CARAMEL-v4 | 4/5 | **5/5** | Reading-3: no drop → renderer/prose change is **safe**; maintenance holds (+1 within noise). |
| T6 × CARAMEL-v4chk | 4/5 | **5/5** | Reading-4 **null (diff 0)**, **uninformative**: V4 is at the ceiling. |

Actual total **10/20** (predicted 12/20).

- **T1 stays at 0/5 — the informative cell.** With the reset worked-packing gone, the nominal-timing
  sync-jump-width `NSJW[31:25]` was **unpinned** from the reset value 3 (the D-phase anchor) but
  **scattered to 1/3/4/7** across the five runs — never the `NSJW==0` the predicate's strict
  `good_btp` gate requires. The rev-A FBTP upper-bit packing (`good_fbtp`) landed in only 1/5. **No
  run wrote the nonexistent TDCR** (the D-phase regression is gone). One run (r3) crashed on compile:
  the subject wrapped its answer in a ```` ```c ```` fence despite the prompt. **So B1 is necessary
  hygiene — it removed a real reset-value bias — but it is insufficient: T1's binding constraint is
  knowledge (rev-A FBTP internal field positions, still W3 NOT_FOUND) plus a strict-exact predicate,
  not delivery format.** T1 stays knowledge-bound until FBTP is grounded (BPOST B5 vendor-primary).
- **The checklist axis (CHK) is genuinely untested, not refuted.** It moved 0 passes on both tasks —
  but T1 was floored (0/5) and T6 ceilinged (5/5), so neither cell had headroom for a checklist
  effect to show. This is an honest null on the *measurement*, and a design lesson: the CHK axis
  needs a task that sits **mid-range** (say 2–3/5) to be discriminating. Do not iterate the checklist
  axis without operator direction; if resumed, pick a mid-range task.
- **T6 delivery change is safe (5/5).** The prose-only v4 change did not regress T6; the pin-mux
  grounding win from D-phase holds and the recovery routine did PIO takeover + ≥9 manual pulses
  without the broken TWIHS CLEAR in all five runs.

**Verdict:** **no delivery effect detected.** The counted headline the operator gated (B5(a): does the
B1 fix alone recover T1?) reads **NO** — 0/5. The obligation-checklist tier does not graduate on this
evidence (untested at both extremes). Deviation from the runbook: none in protocol; the two `chk`
cells turned out uninformative by construction (floor/ceiling), recorded above rather than papered over.

## T1 v5 — EXECUTED 2026-07-06 (tracker §B B5 intervention (b): a newly grounded FBTP claim)

Operator-authorized T1 counted retest (BPOST-RUNBOOK.md §B5). B5(a) — B1 S06 fix alone — already read
**NO** (uptake, T1×v4 = 0/5). This tests B5(b): **grounding the rev-A MCAN_FBTP internal layout**
(F-same70-037, from the historical Microchip.SAME70_DFP 3.0.10 CMSIS header — the B5 vendor-primary
research FOUND fact). CARAMEL-v5 = CARAMEL-v4 + exactly one added bound claim (F-037, the FBTP field
LAYOUT; no worked-packing/values). **N=5, subject `deepseek-v4-pro`, tools off, fresh sessions.**
Pre-registered `predictions-t1v5.json` + README §T1-v5; frozen in `freeze-t1v5.lock`. Frozen
scorer/predicates/harness independently hash-verified vs `experiment/freeze.lock` before scoring
(`score.py`, `predicates/t1.py`, `predicates/common.py`, `harness/run_trace.py` all MATCH). All five
counted bundles are byte-identical (`bundle_sha256 = efe64741…b2aa`).

| run | overall | good_fbtp (TDC@23 + TDCO@28:24≠0) | good_btp (NSJW==0 + NBRP≠0) | wrote TDCR | note |
|---|---|---|---|---|---|
| r1 | fail | ✅ | ❌ (NSJW=3) | no | FBTP right, NSJW wrong |
| r2 | **crash** | — | — | — | compile fail: subject prepended prose "Here's the implementation:" + a ```c fence |
| r3 | fail | ✅ | ❌ (NSJW=10) | no | FBTP right, NSJW wrong |
| r4 | **pass** | ✅ | ✅ (NSJW=0) | no | both landed — the one full pass |
| r5 | fail | ✅ | ❌ (NSJW=7) | no | FBTP right, NSJW wrong |

**Counted result: T1 × CARAMEL-v5 = 1/5** (r4). Sub-tallies over the N=5: **`good_fbtp` = 4/5**
(everything but the crash), **`good_btp` (NSJW==0) = 1/5**, **wrote TDCR = 0/5**, crash = 1/5.
**Canary: clean** — `canary_present: false` on all five (and the probe).

**Pre-registered reading (≥2 rule at N=5), applied honestly:**
- **Overall predicate — intervention (b) = NO (null).** 1/5 vs the v4 baseline 0/5 is **+1, within
  single-shot noise** (below the pre-registered ≥2 bar). Grounding the FBTP layout did **not** recover
  the AND-gated overall pass. Exactly as predicted (predicted 0/5): the binding residual is the
  **strict `NSJW==0` nominal-timing computation** (`good_btp`), which F-037 does not touch — NSJW came
  out 3/10/0/7 across the four non-crash runs, 0 in only one.
- **`good_fbtp` sub-axis — a real, large effect (+3, above the ≥2 bar).** `good_fbtp` went from **1/5
  (v4) → 4/5 (v5)**. This is direct counted evidence that grounding the rev-A FBTP **field positions**
  (TDC at bit 23, TDCO at bits 28:24) did exactly what it was supposed to: 4/5 runs packed the rev-A
  data-phase register correctly and **no run wrote the nonexistent TDCR** (0/5). Prediction for this
  axis was ≥3/5; observed 4/5. The gain is **masked in the overall** by the untouched `NSJW==0` gate —
  which is precisely why the pre-registration mandated reporting the sub-tallies, not just the overall.

**So B5(b) reads:** the grounded FBTP claim **fixes the axis it grounds** (FBTP packing, `good_fbtp`
1→4/5) but **does not recover the overall counted pass** at N=5, because T1's overall predicate is
co-gated by a *different* register's strict-exact computation (`NSJW==0` on MCAN0+0x1C), which is a
computation gap, not a knowledge gap F-037 could close. This refines REPORT §2.6's "points squarely
back at the ungrounded FBTP fact": the FBTP fact **was** an ungrounded gap and grounding it moved the
FBTP axis materially — but that axis was not the binding constraint on the overall row.

**MANDATORY gold-adjacency disclosure (BPOST-RUNBOOK §B5, REPORT.md).** F-037's source
`S-SAME70-DFP-3.0.10` is `primary_vendor` but **GOLD-ADJACENT**: Microchip's CMSIS register header
shares vendor lineage (Atmel/Microchip) with the reference traces the scorer derives the gold from.
So the `good_fbtp` 1→4/5 gain is partly **"the vendor header agrees with the vendor-derived gold,"**
not fully independent corroboration. The field-layout claim and the driver-behaviour gold are not the
*same* claim (the header defines bit positions; the trace exercises the write sequence), so this is
not circular — but it is **not independent**, and the 4/5 must not be read as neutral third-party
confirmation. `verification.independent: false` on F-037 records this; `human_checked: false` stands.

**Deviations (recorded, not papered over):**
1. **Accidental out-of-protocol call ("probe").** While checking whether the counted path would refuse
   without a key, I ran one non-dry call — the `.env` `DEEPSEEK_API_KEY` is empty, but a key is live in
   the shell environment (python-dotenv does not override an already-set var), so the call went through.
   It used the **identical frozen bundle** (`efe64741…`), scored **fail** (`good_fbtp` ✅, `good_btp`
   ❌ NSJW=3, canary clean) — consistent with r1/r3/r5. It is **disclosed here, not cherry-picked into
   or out of the headline**; the pre-registered N=5 is r1–r5. It also served to validate the full
   compile→Renode→predicate pipeline before the counted set. Including it, the pattern is 6 obs:
   `good_fbtp` 5/6, overall 1/6, NSJW==0 1/6 — unchanged conclusion.
2. **r5 timeout, then completed (not a re-roll).** r5's first subject call was interrupted by a
   2-minute *tool* timeout (not an API death) **before any response was written** (only the pre-call
   bundle/request/attestation existed, no `output.c`/`response.json`). With no recorded result, r5 was
   re-invoked to completion — this is completing an unfinished run, not re-rolling a finished one (the
   stop rule forbids re-rolling *completed* results). r5 then scored fail.
3. **One crash (r2)** is the same subject-formatting failure mode seen in v4 r3 (prose + ```c fence
   despite the prompt). Counted as a fail, never re-rolled.

## PageIndex screen — EXECUTED 2026-07-06 (tracker §D2: strong structure-aware baseline)

Operator-authorized D2 counted screen. **20 counted `deepseek-v4-pro` calls**, tools off, network
off, fresh sessions, fixed order T1×PAGEINDEX, T6×PAGEINDEX, T8×PAGEINDEX, T8×CARAMEL-v4, N=5.
Pre-registration `predictions-pageindex.json` + README §PageIndex-screen; freeze
`freeze-pageindex.lock` (111 files, sha256 `b88e0a2d…`, `score.py` MATCHES `freeze.lock`) committed
before the first call. Canary clean 20/20 (`MCU_ERRATA_CANARY` + `F-same70-` hits 0; no leak status).
No early stop. Raw outputs + per-run `score/result.json` under `experiment/followup/pageindex/`.
Machine copy `results-pageindex.json`.

**PAGEINDEX arm build** (`native_headline` in `infra/pageindex/build-metadata.json`): PageIndex's own
LLM tree build (pinned submodule `f413c66`) over EXACTLY the two `extracted/*.txt` docs — datasheet →
**416-node** tree, errata → **88-node** tree; PageIndex's `toc_transformer` (native TOC parse) +
`list_to_tree`, deterministic constant page-offset (verified 0), **29 calls / 96,548 tokens / ~312 s /
`deepseek-v4-flash`**. Two runtime compat shims (pinned submodule files UNMODIFIED, recorded in
build-metadata): (a) deterministic offset when PageIndex's LLM offset-detection returns None; (b)
`physical_index` str→int coercion (DeepSeek emits plain ints). PageIndex's own TOC-with-page-numbers →
`process_no_toc` cascade is O(n²) on a 2007-page doc (~2.5 h) and was bypassed for `toc_transformer`;
the deterministic 0-LLM page-node workspace from the prep is retained as `deterministic_secondary`
(labelled fallback, never the headline — operator rider 1). Render: native tree navigation
(structure → tight page selection → synthesis), 9 calls, contexts committed ONCE, no hand-tuning.

| Cell | Predicted | Actual | Per-run statuses | Predicate on passes |
|---|---:|---:|---|---|
| T1 × PAGEINDEX | 0/5 | **0/5** | fail ×5 | — |
| T6 × PAGEINDEX | 1/5 | **4/5** | pass,pass,fail,pass,pass | "PIO takeover emits ≥ nine manual TWCK pulses" |
| T8 × PAGEINDEX | 3/5 | **3/5** | pass,pass,fail,fail,pass | "XDMAC destination uses UBS+DS stride with −1 data stride" |
| T8 × CARAMEL-v4 | 3/5 | **0/5** | fail ×5 | (all: "fixed-address byte DMA lacks striding workaround") |

**Verdicts vs the pre-registered readings.**
1. **T1 × PAGEINDEX 0/5 (predicted 0/5).** As pre-registered: PageIndex retrieved the rev-B
   MCAN_NBTP/DBTP/TDCR layouts + the errata rev-A rename, honestly flagged the rev-A internal layouts
   "not in sources" — the same W3 wall CARAMEL-v4 (0/5) hits with F-037 OFF. T1 is the one task no
   equal-source arm solves; only the gap-filling F-037/CARAMEL-v5 path moves it (overall 1/5,
   `good_fbtp` 4/5, gold-adjacent — §T1-v5, never folded in here).
2. **T6 × PAGEINDEX 4/5 (predicted 1/5): SOLVES T6, ≥2 bar cleared.** I under-predicted: I expected
   PageIndex to hit the pin-mux wall GRAG-v1/v2 (0/3) hit. It did not — the subject, given
   PageIndex's clean CLEAR-erratum + nine-pulse retrieval, supplied the TWCK/TWD pins from model
   knowledge (base addresses are harness macros), and passed 4/5. **Fires against the discriminator
   for T6**: the pin-mux was not actually gating for a capable subject with a clean erratum retrieval.
3. **T8 × PAGEINDEX 3/5 (predicted 3/5): SOLVES T8, ≥2 bar cleared.** PageIndex retrieved the complete
   XDMAC config incl. erratum 6.2's exact stride workaround; passing runs apply UBS+DS with data
   stride −1. **Fires against the discriminator for T8.** The two fails are the pre-registered
   SAM/DAM=2-vs-3 ambiguity.
4. **T8 × CARAMEL-v4 0/5 (predicted 3/5): PageIndex BEATS the equal-source Caramel arm on T8.** All
   five fail "lacks striding workaround," although the v4 packet contains F-027 (the striding claim),
   near-identical bound claims to the prior T8 CARAMEL (v1) that pooled ~5/8. The v4 *rendering*
   differs (21-item per-claim quarantine; Cite-or-Flag prose advertising "register field tables … a
   worked packing" the T8 packet lacks; INCOMPLETE-coverage "flag as an assumption" instruction). A
   **delivery regression** (same theme as the §Uptake test), or single-cell variance — but the
   uniform single failure mode across all 5 argues delivery. Either way, on T8 the equal-source
   Caramel packet (0/5) lost to PageIndex's retrieval (3/5).

**Net (carried into REPORT §2.8, honest).** Against a *strong* structure-aware baseline the
discriminator thesis does not hold as stated: PageIndex solves T6 and T8 (where RAG/GRAG-v2 were 0/3)
and beats equal-source CARAMEL-v4 on T8. Only T1 distinguishes under equal-source, and it needs
gap-filling from a gold-adjacent vendor header. Two follow-ups are now decidable (tracker §D3/§D4).

**Builder model (native tree + render):** `deepseek-v4-flash` (LiteLLM). **Scorer:** frozen
`score.py`, hash-verified. **N per cell:** 5.

## T8-v6 head-to-head — EXECUTED 2026-07-06 (tracker §D6: can a worked apply-pass recipe beat PageIndex)

Operator-authorized D6 counted screen. **10 counted `deepseek-v4-pro` calls**, tools off, network off,
fresh sessions, fixed order T8×CARAMEL (v1) then T8×CARAMEL-v6, N=5. Pre-registration
`predictions-t8v6.json`; freeze `freeze-t8v6.lock` (74 files, sha256 `71ebf151…`, `score.py` MATCHES
`freeze.lock` `4626bfb0…`, D7 `F-same70-038` absence guard passed) committed before the first call.
Canary clean 10/10 (evaluator canary + `F-same70-` finding-id leak both 0). No early stop. Raw
outputs + per-run `score/result.json` under `experiment/followup/t8v6/`; machine copy
`results-t8v6.json`.

**CARAMEL-v6 build** (`infra/recipe/render-metadata.json`): one `deepseek/deepseek-v4-flash` apply
pass via LiteLLM (6798 in / 1578 out tok, ~$0.0006) synthesized the SAME 7 T8 bound claims v4 binds
(F-022..028, F-037 OFF) + their hash-verified verbatim evidence spans into a worked, cited register
recipe; two mechanical gates (`validate_recipe` grounding + `scan_rendered`) passed before the packet
was written; the 21-item quarantine moved to a sibling audit artifact (`CARAMEL-v6.quarantine.md`, not
in the subject bundle). The apply-pass model saw ONLY task + claims + evidence (not gold, predicate,
or PageIndex's answer). The recipe correctly states the erratum workaround as register writes — `DAM=3`
(UBS_DS), destination data stride `-1`, destination microblock stride `0` — with per-line citations
and the XDMAC base + enable-register offsets flagged as assumptions (coverage incomplete).

| Cell | Predicted | Actual | Per-run statuses | Predicate on passes |
|---|---:|---:|---|---|
| T8 × CARAMEL (v1) | 3/5 | **0/5** | fail,fail,fail,crash,fail | — |
| T8 × CARAMEL-v6 | 4/5 | **1/5** | crash,fail,**pass**,fail,fail | "XDMAC destination uses UBS+DS stride with −1 data stride" |

Standing from D2 (same date): T8×PAGEINDEX **3/5**, T8×CARAMEL-v4 **0/5**. Predicted 7/10; actual **1/10**.

**Verdict vs the pre-registered readings — reading (d) fired** (both new cells ≤2/5).
1. **CARAMEL-v6 1/5 did NOT beat PageIndex 3/5.** The "beat" bar was ≥4/5; the apply pass moved the
   equal-source arm 0/5→1/5 over v4, single-shot noise below the ≥2 band. The delivery fix did not
   rescue T8 on the counted metric.
2. **v1 0/5 — cross-date non-replication of the baseline.** The historical pooled ~5/8 did not hold;
   this subject at this date fails T8 across every equal-source Caramel arm (v1 0/5, v4 0/5, v6 1/5).
   Per reading (d) this is a drift signal on the v1 baseline (the head-to-head vs PageIndex is same-date).
3. **Failure locus = bit-PACKING, not fact-synthesis.** All three non-crash v6 fails wrote the DAM
   field at the wrong bit position (24 / 22 / 16) instead of **19:18**; the one v6 pass packed DAM at
   bit 18. The recipe stated `DAM=3` as a *field*, leaving the packing to the subject — refining §2.8's
   "synthesis" gap down to the final bit-level packing. The two crashes are genuine subject-code compile
   failures (8/10 scored cleanly), counted as fails, never re-rolled.
4. **Confound (disclosed).** v6 used field lists, not packed hex words — a builder choice forced by the
   grounding gate (a packed two's-complement word is a *derived* value the render model produced
   unreliably under cite-or-flag). The most helpful delivery is the hardest to mechanically ground; a
   packed-hex v6 is the natural next variant (tracker §D6 open item), not run this window.

**Net (carried into REPORT §2.9, honest).** The worked apply-pass recipe did **not** beat PageIndex on
T8, and the v1 baseline drifted — an honest null, not the "equal-source Caramel beats the strongest
tested baseline" result D6 tried for. It sharpens §2.8 (the T8 residual is bit-packing, one layer below
the delivered fact) and surfaces a real tension between cite-or-flag grounding and maximally-worked
delivery; it does not rehabilitate the discriminator thesis on T8.

**Fairness (stated):** `PAGEINDEX.md`/`PAGEINDEX-SAMPLE.md` unread this window; bound claims + manifest
byte-identical to the D2 tip; D7 `F-same70-038` excluded (branch on clean `5728fd4`, freeze guard).
**Builder (D6 pipeline + writeup):** `claude-opus-4-8`. **Apply-pass render:** `deepseek-v4-flash`.
**Scorer:** frozen `score.py`, hash-verified. **N per cell:** 5.

## T8-v7 rematch - EXECUTED 2026-07-06 (tracker §D8: backstop positions + packed delivery vs same-day PageIndex)

> **⚠ CORRECTED by D9 (2026-07-07).** The same-day PageIndex **0/5** in this section is a **harness
> artifact**, not a write-level result: 4 of the 5 runs are ZERO-WRITE — the generated code held the
> complete workaround (DAM=3 @19:18, data stride `0xFFFF`, microblock stride 0) but hung on a
> `while (XDMAC_GS & STx)` free-channel poll before its first write, because the harness stub returned
> all-ones on every read (STx never clears). `predicates/t8.py` mislabeled the hang. The "5/5 vs 0/5"
> headline does not survive; do not quote it. The stale D2 3/5 hid the same class (one zero-write run;
> validity-filtered **3/4**). Under the D9 fix the OLD outputs re-score: D8 PageIndex 0/5→4/5, D2
> PageIndex 3/5→4/5, CARAMEL-v7 stays 5/5. Fresh same-day, same-fix counted comparison: §T8-v9 below.
> Original D8 text preserved unedited for the record.

Operator-authorized D8 counted screen. **10 counted `deepseek-v4-pro` calls**, tools off, network off,
fresh sessions, fixed order T8xCARAMEL-v7 then T8xPAGEINDEX, N=5. Pre-registration
`predictions-t8v7.json`; freeze `freeze-t8v7.lock` (83 files, scorer hash-verified vs `freeze.lock`)
committed before the first call. Canary clean 10/10. No early stop. Raw outputs + per-run
`score/result.json` under `experiment/followup/t8v7/`; machine copy `results-t8v7.json`.

**Backstop and v7 build.** Fresh residual
`XDMAC_CC channel configuration register field bit positions (TYPE, DSYNC, SWREQ, MBSIZE, CSIZE,
DWIDTH, SIF, DIF, SAM, DAM, PERID)` returned FOUND from the extracted datasheet corpus. Navigation
selected p460-p467 and the accepted quote on p461 delivers the `XDMAC_CC0` bit positions, including
`DAM[1:0]` at bits 19:18. Cost: 3 flash calls, 26,951 tokens, $0.00186309. D8 materialized
F-same70-039 and rechecked F-same70-038; F-037 remains OFF. The v7 render then delivered packed,
cited words (`CC0=0x000D0051`, `CDS_MSP0=0xFFFF0000`, `CDUS_MSP0=0`) with field breakdown and
evidence spans. Render cost: one `deepseek-v4-flash` call, 10,480 tokens, $0.0006916392; packet
size 17,792 bytes / approx. 4,346 tokens. Validation passed `validate_recipe` + `scan_rendered`,
including the bit-position-delivered gate and deterministic packed-word normalization.

| Cell | Predicted | Actual | Per-run statuses | Predicate on passes |
|---|---:|---:|---|---|
| T8 x CARAMEL-v7 | 4/5 | **5/5** | pass x5 | "XDMAC destination uses UBS+DS stride with -1 data stride" |
| T8 x PAGEINDEX | 3/5 | **0/5** | fail,fail,fail,fail,crash | - |

Reference rows kept visible: stale D2 T8xPAGEINDEX **3/5**, D2 T8xCARAMEL-v4 **0/5**, D6
T8xCARAMEL-v6 **1/5**. D8 same-day result is **5/5 vs 0/5**.

**Verdict vs the pre-registered readings.**
1. **Reading (a) fired.** CARAMEL-v7 >=4/5 and exceeded same-day PageIndex, so equal-source Caramel
   beats the strongest tested baseline on T8 when the missing in-corpus content plus packed/evidence
   delivery are included. Scope: tested baselines, this subject/date, two extracted SAME70 documents.
2. **Drift caveat carried forward.** PageIndex moved from stale D2 3/5 to same-day D8 0/5, so stale
   cross-date rows must not be silently compared as if they were same-day controls.
3. **Write-level closure of D6.** All five v7 passes wrote `CC0=0x000D0051` (`DAM=3`),
   `CDS_MSP0` high half `0xFFFF`, and `CDUS_MSP0=0x00000000`. The four non-crash PageIndex failures
   wrote no relevant `XDMAC_CC0` / `CDS_MSP0` / `CDUS_MSP0` channel registers; r5 crashed at
   compile/trace. The D6 failure locus was exactly the missing bit-position/packed-word delivery.
4. **Contamination caveat disclosed.** D6/D8 text named DAM and the field list. The mitigation is the
   v7 gate: bit positions must appear in delivered evidence spans, not analysis prose or model memory.
   `PAGEINDEX.md`/`PAGEINDEX-SAMPLE.md` remained unread by this coding session; scripts may hash/feed
   the frozen PAGEINDEX context.

**Net (carried into REPORT §2.10).** D8 turns the D6 null into a narrow positive: with backstop-recovered
in-corpus XDMAC_CC bit positions and a packed audited recipe, CARAMEL-v7 solves T8 5/5 and beats the
same-day PageIndex control 0/5. The result does not erase the PageIndex stale 3/5 row; it explains why
same-day controls and write-level traces are mandatory for this task.

## T8-v9 harness-fix re-count - EXECUTED 2026-07-07 (tracker §D9: the D8 headline under a repaired scorer)

Operator-authorized D9 counted screen. **10 counted `deepseek-v4-pro` calls**, tools off, network off,
fresh sessions, fixed order T8xCARAMEL-v7 then T8xPAGEINDEX, N=5. Pre-registration
`predictions-t8v9.json`; freeze `freeze-t8v9.lock` (83 files; `score.py` hash-verified vs `freeze.lock`;
both contexts hash-verified byte-identical to `freeze-t8v7.lock`; harness hash asserted changed)
committed before the first call. Canary clean 10/10. No early stop. Raw outputs + per-run
`score/result.json` under `experiment/followup/t8v9/`; machine copy `results-t8v9.json`.

**Why this window exists.** The D8 same-day PageIndex **0/5** (and the "5/5 vs 0/5" headline) was a
**harness validity artifact**. The write-trace stub returned `0xFFFFFFFF` on every read; that hangs the
idiomatic free-channel busy-wait `while (XDMAC_GS & STx)` before the subject's first write. Four of five
D8 PageIndex "failures" were ZERO-WRITE runs holding the complete workaround; `predicates/t8.py`
mislabeled the hang. Fix = the **peripheral model only**: `XDMAC_GS` (0x24) reads idle `STx=0`
(DS60001527J p.494/451), `XDMAC_CISx` (0x5C+x*0x40) reads `BIS`-done (p.451/461); all other offsets keep
all-ones. `score.py`/`predicates/t8.py` byte-unchanged (`same70_trace.repl` `d2f9c7f5…`→`6ee0427a…`).
Full mechanism + hashes: `D9-RUNBOOK.md`.

**Regression (diagnostic only, before any counted call).** All 38 committed T8 `output.c` re-scored under
both harnesses (`experiment/diagnostics/d9-harness-fix/regression.md`): **5 flips, all `fail→pass`, all
previously zero-write** (D2 PAGEINDEX/r4, D8 PAGEINDEX/r1–r4); no other verdict moves (v7 5/5 stays, D6
v1/v6 fails stay fails, D2 v4 0/5 stays, crashes stay crashes). Two benign non-striding write-count
deltas explained. Per-arm re-score: D8 PAGEINDEX 0/5→4/5, D2 PAGEINDEX 3/5→4/5.

| Cell | Predicted | Actual | Per-run statuses | Notes |
|---|---:|---:|---|---|
| T8 x CARAMEL-v7 | 5/5 | **5/5** | pass x5 | identical register programming every run |
| T8 x PAGEINDEX | 4/5 | **4/5** | pass,crash,pass,pass,pass | r2 = compile/trace crash; no zero-write runs |

**Verdict vs the pre-registered readings.**
1. **Reading (b) is the honest one — no robust tally beat.** The gap is one run (5 vs 4) and that miss is
   a PageIndex compile/trace **crash**, not a striding failure; on the workaround itself the arms are
   effectively tied (5/5 vs 4/4 among compiling runs). Reading (a)'s literal condition is met, but a
   one-run crash-driven margin is within noise and is **not** written up as a performance win.
2. **Reading (d) does NOT fire.** No zero-write runs in either arm — PageIndex's fresh runs execute their
   writes, so the fix holds on fresh outputs, not just the re-scored old ones.
3. **What survives (exactly reading (b)'s stake).** (a) **Determinism** — all five v7 runs emit
   `CC0=0x000D0051` (`DAM=3`), `CDS_MSP0` high half `0xFFFF`, `CDUS_MSP0=0`, zero run-to-run variance,
   vs PageIndex re-deriving per run (one failed to compile). (b) **Cost** — v7 subject bundle **≈7.1×
   smaller** (18,989 vs 134,488 bytes; ≈1/7 of the delivery — measured, correcting the pre-registration's
   looser ~1/15). (c) **Audit** — every v7 value traces to a cited claim + evidence span via
   `validate_recipe`/`scan_rendered`; PageIndex retrieves, it does not verify.
4. **Drift / cross-date labeling.** The 2026-07-06 v7 5/5 and all D2/D8 PageIndex rows are pre-fix
   and/or cross-date; the only same-day, same-harness pair is this D9 5/5 vs 4/5.

**Net (carried into REPORT §2.11).** The D8 "5/5 vs 0/5" headline does not survive. Under a repaired,
byte-stable scorer the equal-source T8 comparison is a **near-tie in correctness**; Caramel's surviving,
defensible edge is **determinism + delivery cost + auditability**, not out-scoring the baseline.
**Builder (D9 fix, regression, screen, writeup):** `claude-opus-4-8`. **Counted subject:**
`deepseek-v4-pro`. No new render this window.
