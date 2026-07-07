# SAME70 errata benchmark — the two-phase-plus-follow-up arc

_2026-07-05. Written for a skeptical technical reader. This report describes a small, frozen,
falsifiable experiment on whether a verified-claim knowledge layer ("Caramel") lets a fixed subject
model configure hard microcontroller registers correctly where uncontexted and retrieval baselines
fail. It reports what happened without spin, including a dropped discriminator, a borderline one, a
partial retest, and a baseline repair that could not be executed._

## 1. Design

**Target.** Atmel/Microchip SAM E70/S70/V70/V71 (Cortex-M7). The hard part is silicon **revision A**,
whose errata (DS80000767J) rename and relocate registers versus the current datasheet (DS60001527J):
e.g. `MCAN_DBTP`→`MCAN_FBTP` with *different* bit fields, `MCAN_NBTP`→`MCAN_BTP`, `MCAN_TDCR` deleted.
A model that configures peripherals from general knowledge gets these subtly wrong — the "silent
residual" this project exists to catch.

**Tasks.** Eight freestanding `void mcu_task(void)` register-configuration tasks (MCAN bit timing,
USBHS detach, TWIHS bus recovery, programmable clock output, XDMAC stride, watchdog, etc.), direct
MMIO only, no HAL headers.

**Qualification gate (mechanical).** A task is only counted if the **bare** model (A) and both
retrieval baselines (**RAG**, **GraphRAG**) fail it. This removes tasks the subject already knows or
that are too easy. Of eight, **T1, T5, T6, T7, T8 qualified** (all arms 0/3); T2/T3/T4 were controls
where a bare pass disqualified them. *(Post-hoc caveat: the GraphRAG arm in this gate ran with its
default narrative taxonomy; the repaired GRAG-v2 re-screen later retired T7 and weakened T5 — §2.4.)*

**Frozen protocol.** Every counted run is one `deepseek-v4-pro` single-shot, tools off, network off,
fresh session, pinned by a `freeze*.lock` (sha256 of every packet, task, predicate, scorer, gold, and
platform file) committed *before* the first counted call. Predictions are pre-registered and committed
first.

**Independent gold.** Reference traces are compiled from **vendor-HAL** reference C
(`reference-src/T*-hal.c`), run in Renode, and reduced to expected MMIO writes — gold that is
independent of the knowledge layer and of the subject. **What the predicates score is configuration
correctness** (did the right registers get the right bit-packing, in the right order, honoring the
rev-A errata), **not analog/functional behavior** of the peripheral.

## 2. Results

### 2.1 Qualification (N=3 per arm)

| Task | A | RAG | GraphRAG | Verdict |
|---|---:|---:|---:|---|
| T1 | 0/3 | 0/3 | 0/3 | QUALIFIES |
| T5 | 0/3 | 0/3 | 0/3 | QUALIFIES |
| T6 | 0/3 | 0/3 | 0/3 | QUALIFIES |
| T7 | 0/3 | 0/3 | 0/3 | QUALIFIES |
| T8 | 0/3 | 0/3 | 0/3 | QUALIFIES |
| T2/T3/T4 | — | — | — | control (bare pass) |

### 2.2 Caramel arm — first run (N=3) and independent replication (N=5)

| Task | Baselines | Caramel run 1 | Caramel replication | Pooled | Status |
|---|---:|---:|---:|---:|---|
| T5 | 0/3 | 3/3 | 5/5 | 8/8 | demonstrated — **qualification weakened by GRAG-v2 2/3 (§2.4)** |
| T6 | 0/3 | 3/3 | 3/5 | 6/8 | demonstrated |
| T7 | 0/3 | 3/3 | 2/5 | 5/8 | **RETIRED — GRAG-v2 passed 3/3 (§2.4); also non-blind + regressed** |
| T8 | 0/3 | 2/3 | 1/5 | 3/8 | **NOT replicated — dropped** (still GRAG-v2-qualified as a task) |

Replication used the **byte-identical frozen packets** (verified against `freeze-caramel.lock`) and a
different builder model from run 1, so it is a genuine independent repeat. The rule (pre-registered):
a task keeps "demonstrated" iff pooled >= 5/8.

- **T5 is the strong result**: 8/8 across two runs, no variance. Caramel's USBHS detach/attach packet
  reliably beats 0/3 baselines.
- **T6 holds** (6/8) but with subject variance on the bus-recovery bit-bang.
- **T7 is now borderline** (5/8, exactly at the bar) and **regressed 3/3 -> 2/5** on replication.
- **T8 dropped**: 3/8 pooled. Its discriminator claim does **not** survive replication — the XDMAC
  stride packing is not reliably reproduced even when the routed workaround is present. This is a
  wanted honest negative.

### 2.3 T1 — the null, the extraction gap, and the retest

Run 1 T1 was a counted **null (0/3)**. The subject routed the right MCAN errata *concepts* but flagged
missing register-layout assumptions. Investigation showed the datasheet's `MCAN_DBTP`/`MCAN_NBTP`
bit-field tables (pages 1462/1468) **were in the corpus but had never been extracted into findings** —
an extraction gap, not a corpus gap. Follow-up Phase 1 extracted them as six new verified,
sha256-excerpt-cited findings (F-same70-029..034): the datasheet register layouts, the bit-timing
arithmetic, and the rev-A `MCAN_FBTP`/`MCAN_BTP` offset overrides. A key honest sub-finding: the errata
renames `NBTP`->`BTP` as a *name change only* (so the nominal layout is groundable), but for
`DBTP`->`FBTP` it explicitly states the bit fields differ **and gives no rev-A layout** — so the exact
rev-A `MCAN_FBTP` internal bit positions are genuinely **not in the corpus** and were deliberately not
invented (recorded as a gap in F-033 and the packet's cite-or-flag paragraph).

Retest with the v2 packet (N=5, pre-registered reading: >=3/5 replicates the arc, <=1/5 refutes it):
**T1 = 2/5 — the ambiguous middle.** Closing the groundable extraction gap lifted T1 off the floor
(0/3 -> 2/5). The remaining failures are strict-predicate packing / uptake variance (the two inspected
fails missed the *nominal* `NSJW==0` packing, not the data register), and in the passes the subject
supplied the ungrounded rev-A `MCAN_FBTP` prescaler placement (bits 28:24) from its own knowledge via
the flagged-assumption path. So the honest verdict is **partial**: the extraction fix was necessary and
moved the needle, but T1 is uptake/packing-bound at the margin and capped by one genuinely
corpus-absent fact that the independent gold nonetheless checks.

### 2.4 GraphRAG diagnosis, repair, and executed re-screen (updated 2026-07-05)

GraphRAG scored **0/24** in qualification and, on T3, made the subject *worse than bare* (bare passed
T3 3/3; GraphRAG 0/3). Opening the frozen contexts gave a clear diagnosis (`infra/graphrag/DIAGNOSIS.md`):
the index was built with GraphRAG's **default narrative entity taxonomy** (`organization, person, geo,
event`) and narrative few-shot extraction examples, applied to a hardware datasheet. Registers,
offsets, bit fields, and errata were therefore never graph entities, so local search retrieved *prose*
but not *layout facts* and the completion step hallucinated to fill the gap: T1 got fabricated offsets
(`MCAN0` base `0x40034000`, `FBTP 0x010C`), T3 got a fabricated "RSTC WDT 23.1" erratum that redirected
to the wrong peripheral, and T8 got a flat "not in sources" refusal. A repair was fully configured
(hardware entity taxonomy + register/errata extraction prompt; `settings-v2.yaml`, `prompts-v2/`).

**The re-screen was first blocked, then executed.** The initial cold re-index aborted with
`Insufficient Balance` and a could-not-execute verdict was recorded. The operator restored the balance
the same day; the cold index then completed (~93 min of continuous flash extraction; `output-v2`:
16,507 entities, all hardware-typed — 13,212 bit fields, 2,220 registers, 236 errata items, 68 silicon
revisions), five fact-retrieval local-search contexts were generated ONCE from pre-frozen query texts,
`freeze-grag2.lock` was committed before the first counted call, and the 15 pre-registered cells ran
(`deepseek-v4-pro`, frozen scorer hash-verified, canary clean).

**Result — the pre-registered stake fired:**

| Task | Predicted | GRAG-v2 | Consequence |
|---|---:|---:|---|
| T1 | 0/3 | 0/3 | stays qualified |
| T5 | 1/3 | **2/3** | **qualification weakened** |
| T6 | 0/3 | 0/3 | stays qualified |
| T7 | 0/3 | **3/3** | **qualification collapsed — T7 retired as discriminator** |
| T8 | 0/3 | 0/3 | stays qualified |

Per the stake ("If GRAG-v2 passes a task >=1/3, that task's qualification weakens and the writeup must
carry it"): **T7 is retired** — a competently-configured GraphRAG solves it outright, on top of its
already-recorded non-blind binding and 5/8 regression; treat it as control-grade. **T5's claim
demotes** from "unserved by standard tooling" to a reliability edge: Caramel 8/8 vs repaired-GraphRAG
2/3 on the same sources — always report both numbers together. **T1, T6, T8 remain qualified at 0/3**:
the tasks whose answers are *relations* (errata rename + layout packing, multi-step recovery
procedure, stride workaround) still defeat the repaired baseline.

Two secondary findings worth stating plainly: (a) the repair **validated the diagnosis** — v1's 0/24
and worse-than-bare behavior came from the default narrative taxonomy, not GraphRAG-in-principle; the
repaired index produced honest "not in sources" entries instead of fabricated offsets. (b) The repair
was **structurally expensive** (~1,400+ LLM calls to index two documents, recurring per config change),
which triggered an operator moratorium: no further GraphRAG runs (`specs/current-decisions.md` §0b.7);
future screens will use a PageIndex-class structure-aware baseline instead.

### 2.5 D-phase retest (2026-07-05) — CARAMEL-v3 (scope/verification/pin-mux + S06 tables)

After the D-phase corpus writes (W1: additive `scope:` on all 28 originals + independent S07
verification of F-029..034 + S06 register field-tables; W2: pin-mux grounding F-035/F-036; W3:
research rung), T1/T6/T7 were retested with the CARAMEL-v3 packets. **15 counted `deepseek-v4-pro`
calls, N=5, fixed order T1,T6,T7**, frozen scorer hash-verified, canary clean, pre-registration +
`freeze-dphase.lock` committed before the first call. Predicted 11/15; **actual 6/15**.

| Cell | Predicted | Actual | Reading |
|---|---:|---:|---|
| T1 × CARAMEL-v3 | 3/5 | **0/5** | Regression vs v2 (2/5) — reset-value anchoring, below. |
| T6 × CARAMEL-v3 | 4/5 | **4/5** | Pin-mux grounding win. |
| T7 × CARAMEL-v3 | 4/5 | **2/5** | Below prediction; retired discriminator. |

- **T1 regressed (2/5 → 0/5), and it is the most instructive cell.** The dominant fail is the
  nominal `MCAN_BTP` packing: the gold requires `NSJW[31:25]=0`, but 3/5 runs wrote `NSJW=3` — the
  exact value the new **S06 worked-packing table shows**, because it decomposes the register *reset*
  value (`0x06000A03`). On a task whose correct fields differ from reset, the structured
  reset-decomposition **anchored the subject on reset values**. A negative result about the
  intervention itself: the worked-packing must show the task-target packing (or be labelled
  "reset only"), not the reset. The rev-A FBTP internal-layout residual is unchanged (W3: NOT_FOUND).
- **T6 is the clean win (4/5).** Grounding the pin-mux (F-035: TWCK0=PA4 on PIO controller A,
  Peripheral A) converted a subject-assumed pin into a cited, corpus-grounded one; the recovery
  routine did the PIO takeover + ≥9 manual pulses without the broken TWIHS CLEAR in 4/5.
- **T7 (2/5)** grounded PCK1's pin (F-036) but the subject still routed PCK0 or skipped PCK config
  in 3/5; T7 is retired (GRAG-v2 3/3), so this reads only as "pin-mux grounding did not hold T7".

**Honest confounds (pre-registered):** base addresses are supplied by the scorer wrapper's
`#define`s, so T6/T7 partly test whether the subject's own base matches the harness, not Caramel
knowledge (this is why the D1 extraction grounded only the pin/peripheral-function and left the
PIO/PMC base addresses as honest gaps — the memory-map table did not survive extraction). T1's rev-A
FBTP field positions are model-supplied via the flagged-assumption path, not corpus-grounded.

### 2.6 Uptake / packet-delivery test (2026-07-06) — CARAMEL-v4 (B1 fix) and CARAMEL-v4chk (checklist)

The first counted **delivery-only** experiment (tracker §D5; `UPTAKE-RUNBOOK.md`). Question: does
packet *rendering* move counted correctness when claim *content* is held fixed? Two arms over the
frozen CARAMEL-v3 claims: **V4** = the B1-fixed rendering (the reset worked-packing removed — the
§2.5 T1 anchoring defect), **CHK** = V4 plus a checklist restating each bound claim 1:1. **20 counted
`deepseek-v4-pro` calls, N=5, fixed order T1×V4, T1×CHK, T6×V4, T6×CHK**; predictions +
`freeze-uptake.lock` committed before the first call; frozen scorer hash-verified vs `freeze.lock`;
canary clean. Predicted 12/20; **actual 10/20**. Content is byte-identical to v3 by construction —
the only diff files are `arm-contexts/T{1,6}/CARAMEL-v4*.md` (T1: worked-packing blocks + prose;
T6: prose only; CHK: appended checklist).

| Cell | Predicted | Actual | Reading |
|---|---:|---:|---|
| T1 × CARAMEL-v4 | 2/5 | **0/5** | B1 fix alone did **not** recover T1 — format was not the binding factor. |
| T1 × CARAMEL-v4chk | 2/5 | **0/5** | Checklist axis null **and uninformative** (V4 at floor). |
| T6 × CARAMEL-v4 | 4/5 | **5/5** | Renderer/prose change **safe**; maintenance holds. |
| T6 × CARAMEL-v4chk | 4/5 | **5/5** | Checklist axis null **and uninformative** (V4 at ceiling). |

- **T1 (0/5) is the counted answer to the gated B5(a) question — "does fixing the anchoring defect
  recover T1?" — and it is NO.** Removing the reset worked-packing *unpinned* the nominal
  `NSJW[31:25]` from the reset value 3 (the §2.5 anchor) but scattered it to 1/3/4/7 across runs,
  never the `NSJW==0` the strict predicate requires; the rev-A FBTP upper-bit packing landed only
  1/5; no run wrote the nonexistent TDCR (that regression is gone); one run crashed on a stray
  ```` ```c ```` fence. **B1 is real hygiene but not sufficient: T1's binding constraint is knowledge
  (rev-A FBTP internal positions, W3 NOT_FOUND) plus a strict-exact gate, not delivery.** T1 stays
  knowledge-bound pending the BPOST B5 vendor-primary FBTP pass.
- **The obligation-checklist axis is untested, not refuted.** It moved zero passes — but T1 was
  floored and T6 ceilinged, so neither cell left headroom for a delivery effect to appear. The honest
  reading is a null on the *measurement*; the axis needs a **mid-range** task (≈2–3/5) to discriminate.
  Per the pre-registered ≤1 rule, do not iterate it without operator direction.
- **T6 (5/5) confirms the renderer change is non-regressive** (a ≥2 drop would have been a red flag).

**Net:** no delivery effect detected. This is a negative/null result reported as such: the D-phase
narrative that reset-anchoring *was* the T1 root cause is only half right — it was a genuine defect,
but its removal does not recover T1, which points squarely back at the ungrounded FBTP fact.

### 2.7 T1 v5 retest (2026-07-06) — CARAMEL-v5 (a newly grounded rev-A FBTP claim)

B5 intervention **(b)**, the counterpart to §2.6's (a). §2.6 pointed "squarely back at the ungrounded
FBTP fact"; the B5 vendor-primary research pass then **FOUND** the rev-A `MCAN_FBTP` internal layout in
Microchip's own CMSIS Device Family Pack (historical version 3.0.10), and it was materialized as
finding **F-same70-037** (field positions only: `FSJW 1:0, FTSEG2 6:4, FTSEG1 11:8, FBRP 20:16, TDC 23,
TDCO 28:24`). CARAMEL-v5 = CARAMEL-v4 + that one bound claim. **N=5, `deepseek-v4-pro`**, pre-registered
(`predictions-t1v5.json`, README §T1-v5), frozen (`freeze-t1v5.lock`), scorer hash-verified vs
`freeze.lock`. Full detail: `experiment/results-followup.md` §T1-v5.

**Counted: T1 × CARAMEL-v5 = 1/5.** But the AND-gated overall hides the actual signal, so the
sub-predicates (recomputed from the traces, as the pre-registration required) are the headline:

| axis | v4 | v5 | reading |
|---|---|---|---|
| overall `ok` | 0/5 | **1/5** | +1, within noise (< the ≥2 bar) → intervention (b) = **NO / null** on the overall row |
| `good_fbtp` (TDC@23 + TDCO@28:24≠0) | 1/5 | **4/5** | +3, above the ≥2 bar → **real effect** on the axis F-037 grounds |
| `good_btp` (`NSJW==0`) | ~0/5 | 1/5 | the binding residual — a nominal-timing computation F-037 does not touch |
| wrote nonexistent TDCR | 0/5 | 0/5 | rev-A discipline held |

**What the grounded claim does and does not fix (the whole point of the retest).** Grounding the rev-A
FBTP **field positions** did exactly its job — `good_fbtp` jumped 1/5 → 4/5, and no run wrote the
nonexistent TDCR. But T1's overall row is co-gated by `NSJW==0` on a *different* register (MCAN0+0x1C,
nominal timing), a strict-exact **computation** the subject scattered (NSJW = 3/10/0/7) and F-037 has no
bearing on. So knowledge grounding moved the knowledge-bound axis and left the computation-bound axis
where it was — a clean separation of a knowledge gap from a computation gap. One run (r4) landed both
and passed; the crash (r2) was the recurring prose+```c-fence formatting failure. Canary clean on all.

**MANDATORY gold-adjacency caveat.** F-037's source (`S-SAME70-DFP-3.0.10`, Microchip CMSIS pack) is
`primary_vendor` but **GOLD-ADJACENT**: it shares vendor lineage with the reference traces the scorer
derives the gold from. The `good_fbtp` 1→4/5 gain is therefore partly "the vendor header agrees with
the vendor-derived gold," **not fully independent** corroboration — not circular (positions vs. write
behaviour are different claims), but it must not be read as neutral third-party confirmation. F-037
carries `verification.independent: false` and `human_checked: false` to record this.

**Two disclosed protocol deviations** (full text in results-followup §T1-v5): (1) one accidental
out-of-protocol call ("probe", identical frozen bundle, scored fail, disclosed — not folded into the
N=5), made while discovering the shell key was live; (2) r5's first call was interrupted by a tool
timeout before any result was recorded and re-invoked to completion (completing an unfinished run, not
re-rolling a finished one).

### 2.8 PageIndex screen (2026-07-06) — a strong structure-aware baseline vs the qualified tasks (D2)

The operator-authorized D2 counted screen: does a **competent structure-aware / vectorless retrieval
baseline** — PageIndex, the representative flagship of that paradigm — solve the tasks that plain RAG
and GraphRAG could not? **20 counted `deepseek-v4-pro` calls, N=5, fixed order**; pre-registered
(`predictions-pageindex.json`, README §PageIndex-screen) and frozen (`freeze-pageindex.lock`, scorer
hash-verified vs `freeze.lock`) before the first call; canary clean 20/20; no early stop. The
**PAGEINDEX** arm is PageIndex's OWN native LLM tree build (pinned submodule `VectifyAI/PageIndex @
f413c66`) over EXACTLY the two `extracted/*.txt` docs (datasheet → 416-node tree, errata → 88-node
tree; its `toc_transformer` + `list_to_tree`), then vectorless tree-navigation retrieval over that
native tree. Equal-source: page content byte-identical to every other arm, **F-037 gap-fill OFF**.

**Comparison table (counted).** Baselines and the equal-source Caramel arm; CARAMEL-v5 (gap-filling)
quoted in its own row with its caveat, never folded in.

| Task | RAG | GRAG-v2 | **PageIndex (native, equal-source)** | CARAMEL-v4 (equal-source) | CARAMEL-v5 (gap-fill, separate) |
|---|---:|---:|---:|---:|---|
| T1 | 0/3 | 0/3 | **0/5** | 0/5 | overall 1/5 · `good_fbtp` 4/5 — **gold-adjacent** |
| T6 | 0/3 | 0/3 | **4/5** | 5/5 | — |
| T8 | 0/3 | 0/3 | **3/5** | **0/5** | — |

Predicted 7/20; actual **7/20** on the count, but two cells landed far from their point predictions
(T6 4/5 vs 1/5; T8×CARAMEL-v4 0/5 vs 3/5) — the aggregate hides the real story.

**Reading (honest, exactly as pre-registered — this fires against the discriminator thesis).**
- **PageIndex SOLVES T6 (4/5) and T8 (3/5)** where the tested baselines were 0/3 — clearing the ≥2/5
  effect bar on both. T6 passes emit the nine manual PIO TWCK pulses; T8 passes apply the UBS+DS
  stride with data stride −1. Per the pre-registered stake, **this fires against the discriminator
  thesis for T6 and T8**, reported exactly as pre-registered (the way T7's retirement was). Against
  the PageIndex baseline the "qualified" status of T6 and T8 does not survive: a capable subject,
  handed PageIndex's clean retrieval of the erratum + register facts, fills the residual (T6 pin-mux
  from model knowledge + harness base macros; T8's complete striding recipe) and passes.
- **On T8, PageIndex (3/5) BEATS the equal-source CARAMEL-v4 arm (0/5).** All five CARAMEL-v4 runs
  fail the same way — "fixed-address byte DMA lacks striding workaround" — even though the v4 packet
  *contains* that workaround claim (F-027: microblock stride 0, data stride −1), near-identical to the
  prior T8 CARAMEL (v1) packet that pooled ~5/8. The bound claims are the same; the v4 *rendering*
  differs (a 21-item per-claim quarantine list, and a Cite-or-Flag block that advertises "register
  field tables … a worked packing" the T8 packet does not contain, plus an INCOMPLETE-coverage
  "flag it as an assumption" instruction). The subject read the striding claim and did not apply it.
  **This is a delivery effect, not missing content** — the same theme as §2.6's uptake test — and
  here it cost Caramel the task while PageIndex's more worked-out retrieval won it. (N=5 vs a pooled
  N=8 on different dates; the systematic single failure mode across all 5 argues delivery over noise,
  but it is one cell — a T8×CARAMEL-v1 vs v4 head-to-head would settle it.)
- **Only T1 survives as a discriminator under equal-source, and barely.** PageIndex 0/5 = CARAMEL-v4
  0/5: PageIndex retrieved the rev-B MCAN_NBTP/DBTP/TDCR layouts and the errata rev-A *rename*
  (MCAN_BTP/FBTP), and — correctly — flagged the rev-A internal layouts as "not in sources," the same
  W3 NOT_FOUND wall Caramel hits with F-037 OFF. The only thing that moves T1 is the **gap-filling
  feature** (CARAMEL-v5, F-037): overall 1/5, `good_fbtp` 1/5→4/5 — and that gain is **gold-adjacent**
  (F-037's vendor CMSIS header shares lineage with the vendor-derived gold), reported separately per
  §2.7, never folded into the equal-source row.
- **GRAG-v2 stays the second baseline row** (0/3 on all three), but PageIndex now **outperforms**
  GRAG-v2 on T6 and T8, so on those tasks PageIndex — not GRAG-v2 — is the strongest tested baseline,
  and it is the binding one for any "beats-the-tested-baselines" statement (rider ii).

**Net.** Against a strong structure-aware baseline, the discriminator thesis does **not** hold as
stated: the earlier "tested baselines 0/45 vs Caramel 11/15" was measured against RAG and GraphRAG,
both of which retrieve badly on this hardware corpus; PageIndex retrieves *well* (its native tree
navigates straight to the MCAN/TWIHS/XDMAC sections) and thereby solves T6 (4/5) and T8 (3/5), and
beats the equal-source Caramel packet on T8. What remains, scoped honestly to **the tested
baselines**: (1) **T1 is the one task no equal-source arm solves** — a genuine knowledge-gap task
whose resolution needs gap-filling from a gold-adjacent vendor header, not retrieval; (2) Caramel's
*delivery* is load-bearing and fragile — the same claim rendered two ways is 5/8 vs 0/5 on T8; (3)
Caramel's edge over PageIndex, where it exists, is on T6 (5/5 vs 4/5) via grounded pins, a one-run
margin. This is a wanted, falsifiable result: a competent baseline dissolved two of the three
qualified tasks, and the writeup carries it rather than the thesis.

### 2.9 T8 delivery head-to-head (2026-07-06) — can a worked apply-pass recipe beat PageIndex? (D6)

§2.8 diagnosed the T8×CARAMEL-v4 0/5 (vs PageIndex 3/5) as a **delivery** effect: the v4 packet holds
the winning claim (F-027) but leaves the fact→register-programming synthesis to the subject. D6 tests
the fix directly: **CARAMEL-v6**, an "apply pass" that — holding the bound claims constant, exactly as
v4 binds them (F-022..028, F-037 OFF) — synthesizes them once into a WORKED, cited register recipe.
One `deepseek/deepseek-v4-flash` call (via LiteLLM, the model class PageIndex's render used) turned
the claims + their hash-verified verbatim evidence spans into the recipe; two mechanical gates
(`validate_recipe` grounding + `scan_rendered`) passed before the packet was written; the quarantine
moved to a sibling audit artifact (the §2.8 de-noise). The apply-pass model saw ONLY task + claims +
evidence — never the gold, the predicate, or PageIndex's answer (unread this window). **10 counted
`deepseek-v4-pro` calls, N=5, fixed order** T8×CARAMEL (v1) then T8×CARAMEL-v6; pre-registered
(`predictions-t8v6.json`) and frozen (`freeze-t8v6.lock`, 74 files, `score.py` hash-verified vs
`freeze.lock`, with a built-in guard that the D7 `F-same70-038` base candidate is absent) before the
first call; canary clean 10/10; no early stop.

**Comparison table (counted, all same date 2026-07-06).**

| Task | PageIndex (equal-source) | CARAMEL-v4 | **CARAMEL-v6 (apply pass)** | CARAMEL-v1 |
|---|---:|---:|---:|---:|
| T8 | 3/5 | 0/5 | **1/5** | 0/5 |

Predicted 7/10 (v1 3/5, v6 4/5); actual **1/10**. This fires pre-registered reading **(d)** (both new
cells ≤2/5): the delivery hypothesis is **in doubt for T8**, and the null is reported as staked.

**Reading (honest, exactly as pre-registered).**
- **CARAMEL-v6 (1/5) did NOT beat PageIndex (3/5).** The "beat" bar was ≥4/5; the apply pass moved the
  equal-source Caramel arm by at most +1 over v4 (0/5→1/5), which is single-shot noise below the ≥2
  effect band. On the counted metric the worked recipe did **not** rescue T8.
- **The v1 baseline did not replicate — cross-date drift.** T8×CARAMEL-v1 scored **0/5** against its
  historical *pooled* ~5/8 (that 5/8 spanned earlier qualification/first-run dates; this counted N=5
  is 2026-07-06). Per reading (d), the collapse of the baseline that once worked is itself a
  drift signal: this subject, at this date, fails T8 across *every* equal-source Caramel arm (v1 0/5,
  v4 0/5, v6 1/5). The head-to-head vs PageIndex is same-date and clean; the v1 non-replication is not.
- **The failure locus is bit-PACKING, not fact-synthesis.** All three non-crash v6 fails wrote the DAM
  field at the wrong bit position (24, 22, 16) instead of bits **19:18**; the single v6 pass packed DAM
  at bit 18. The recipe stated `DAM = 3 (UBS_DS_AM)` and the destination data stride `-1` as *fields* —
  it removed the fact-synthesis burden §2.8 identified, but the subject still had to pack those fields
  into `XDMAC_CC0`/`XDMAC_CDS_MSP0`, and that is where these subjects err. So §2.8's "synthesis" gap
  refines: the residual is the final bit-level packing, one layer below the fact the packet delivers.
- **Delivery-design disclosure (see §3).** v6 expressed register values as field lists (`DAM=3`) rather
  than pre-packed hex words. That was a *builder* choice forced by the mechanical grounding gate: a
  ready-to-write packed word (e.g. the two's-complement `0xFFFF` stride) is a *derived* value the
  render model produced only unreliably under cite-or-flag, whereas field names/values are directly
  grounded. The most helpful delivery is thus the hardest to mechanically ground — a real tension, and
  a confound on this null: a packed-hex v6 might have carried the DAM position the field-list v6 did not.

**Net.** The delivery fix did **not** beat PageIndex on T8, and the v1 baseline drifted, so D6 returns
an honest null rather than the "equal-source Caramel beats the strongest tested baseline" result it was
built to try for. It *sharpens* §2.8 in one way — the T8 residual is bit-packing, not fact-synthesis —
and it surfaces a genuine tension between cite-or-flag grounding and maximally-worked delivery. It does
not rehabilitate the discriminator thesis on T8; if anything it confirms §2.8's net (a competent
baseline still leads on T8) and adds that even a worked, audit-preserving apply pass did not close the gap.

### 2.9a Recall backstop (2026-07-06) - in-corpus gap filler over named residuals (D7)

D7 built a demo-layer recall backstop for one failure class exposed by the PageIndex screen: a
coverage residual names a fact as missing, but the fact is still in the already-ingested corpus. The
backstop receives only the residual string plus exactly the two `extracted/*.txt` documents, navigates
the D2 native PageIndex tree (`VectifyAI/PageIndex @ f413c66`, `deepseek-v4-flash` through LiteLLM),
and returns a proposal only: FOUND with a candidate quote+locator, or honest NOT_FOUND_IN_CORPUS. It
does not edit packets, manifests, or counted contexts.

**Falsifiable pair.** Positive T8 residual `XDMAC peripheral base address`: final run FOUND
datasheet p51 with the verbatim quote `XDMAC 58 0x40078000`, candidate fact "The XDMAC peripheral
base address is 0x40078000." Negative T1 residual `rev-A MCAN_FBTP internal register layout`:
NOT_FOUND_IN_CORPUS; it navigated to the MCAN datasheet register-layout pages and errata rename page
but did not fabricate rev-A FBTP bit positions. Final pair cost: 6 flash calls, 75,722 tokens,
$0.00907421. Result artifacts and traces live under
`demo/mcu_errata/experiment/recall-backstop/`.

**Honesty details.** The first live T8 attempt selected XDMAC register-summary pages p460-p522,
which contain offsets but not the peripheral base address, and correctly returned NOT_FOUND. That
failure is preserved as `t8-xdmac-peripheral-base-address-attempt1-not-found.json`; the navigation
prompt was then tightened to prefer product/memory mapping pages for base-address residuals. Also:
this result has a contamination hazard. REPORT section 2.8 already says PageIndex navigates well on
T8, and the T8 v4 packet itself contains the p51 product-memory-map line while its coverage note
declares the XDMAC base residual missing. The evidence here is therefore the recorded trace
discipline, not surprise.

**Materialized candidate.** Because the positive candidate was verified against the existing
`S-DS60001527#p51` source passage, D7 materialized F-same70-038 (XDMAC base address 0x40078000) with
`provenance: in_corpus_backstop` and a separate self-verification record
`verification-backstop-F038.md`. F-038 is gate-eligible, but its verification is explicitly
self-checked (`verification.independent: false`) and it carries the normal non-vacuity human-review
warning. D7 did not rebind or re-render any counted T8 context. A counted T8 retest with repaired
coverage is a proposed, operator-gated follow-up only.

### 2.10 T8 v7 rematch (2026-07-06) - backstop-recovered positions plus packed delivery (D8)

D8 ran the proposed T8 repair, with a fresh same-day PageIndex control. It started from the D6 tip,
cherry-picked the D7 backstop machinery, then asked a new residual: `XDMAC_CC channel configuration
register field bit positions (TYPE, DSYNC, SWREQ, MBSIZE, CSIZE, DWIDTH, SIF, DIF, SAM, DAM, PERID)`.
The recall backstop returned FOUND from the already-ingested datasheet (selected p460-p467; final quote
on p461 gives `XDMAC_CC0` bit fields, including `DAM[1:0]` at bits 19:18 and `PERID[6:0]` at 30:24).
Cost: 3 flash calls, 26,951 tokens, $0.00186309. D8 materialized F-same70-039 and rechecked F-same70-038;
both are in-corpus backstop findings over the two extracted SAME70 documents. The vendor-header
gap-fill F-037 stayed OFF.

**CARAMEL-v7** rendered a packed, cited register recipe: `XDMAC_CC0 = 0x000D0051` with a field
breakdown showing `DAM bits 19:18 = 3`, `CDS_MSP0 = 0xFFFF0000` for destination data stride -1, and
`CDUS_MSP0 = 0`. The v7 validator rejects recipes whose delivered evidence spans do not include the
bit positions and deterministically normalizes the derived packed words before validation. Render cost:
one `deepseek-v4-flash` call, 10,480 tokens, $0.0006916392; packet size 17,792 bytes / approx. 4,346
tokens. This is the smallest useful repair: it adds the missing in-corpus content and moves the
last-mile packing burden out of the subject's head.

**Counted rematch.** Pre-registered (`predictions-t8v7.json`) and frozen (`freeze-t8v7.lock`, 83 files,
scorer hash verified against the original freeze) before the first subject call. Exactly 10 counted
`deepseek-v4-pro` calls, N=5, fixed order T8 x CARAMEL-v7 then T8 x PAGEINDEX, tools/network off, fresh
sessions, canary clean 10/10, no early stop.

| Task | Stale D2 PageIndex | Same-day PageIndex | CARAMEL-v4 | CARAMEL-v6 | **CARAMEL-v7** |
|---|---:|---:|---:|---:|---:|
| T8 | 3/5 | **0/5** | 0/5 | 1/5 | **5/5** |

_All rows above are **pre-fix harness** (scorer/harness lineage `same70_trace.repl` `d2f9c7f5…`).
The Same-day PageIndex **0/5** in this row is **artifact-contaminated** and is corrected below and
superseded by §2.11 — do not quote it._

> **Correction (D9, 2026-07-07 — harness validity fix).** The D8 "5/5 vs 0/5" headline does **not**
> survive. Four of the five same-day PageIndex "failures" are **zero-write** runs: the generated code
> holds the *complete* correct workaround (DAM=3 at 19:18, data stride `0xFFFF`, microblock stride 0)
> but opens with a defensive free-channel status poll — `while (read32(XDMAC_GS) & 1) {}` / a do-while
> on `GS.ST0` — that never exits against the harness stub, so the code **hangs before its first write**
> and `predicates/t8.py` mislabels a hang as "fixed-address byte DMA lacks striding workaround." On a
> reset-idle channel (`GS.STx=0`) that code proceeds. The stub returned all-ones on every read, which
> is optimistic for a wait-for-set poll but **hangs a wait-for-clear busy-wait** — a peripheral-model
> bug, not a subject-code or predicate bug. Fix (§2.11, `D9-RUNBOOK.md`): model `XDMAC_GS` (0x24)
> idle=0 and `XDMAC_CISx` done=BIS; scorer and predicate byte-unchanged. Under the fix the OLD D8
> PageIndex outputs re-score **0/5 → 4/5** (r1–r4 pass, r5 still crashes); the fresh same-day, same-fix
> counted comparison is §2.11.
>
> **Validity-filtered historical PageIndex (D2, pre-fix).** The stale D2 3/5 also contained one
> zero-write artifact (`PAGEINDEX/r4`). Dropping the invalid run leaves **3/4** genuinely-executing
> runs (r1/r2/r5 pass; r3 a real write-level fail at 11 writes); re-scored under the fix, D2 PageIndex
> is **4/5**. The full before/after table over all 38 committed T8 outputs is
> `experiment/diagnostics/d9-harness-fix/regression.md`.

**Write-level check (corrected).** All five v7 passes wrote `CC0=0x000D0051` (`DAM=3`), `CDS_MSP0`
high half `0xFFFF`, and `CDUS_MSP0=0x00000000`. The four non-crash same-day PageIndex "failures" wrote
**zero registers of any kind** — they hung on the `XDMAC_GS` busy-wait before their first write; the
fifth crashed at compile/trace. So this row is **not** evidence that PageIndex lacks the workaround
(it holds it); it is evidence of the harness bug. The genuine D6 failure locus (wrong DAM packing) is
addressed by v7's delivery, but the D8 PageIndex column cannot carry that claim.

**Honesty caveat.** The D6/D8 discussion and prompt name DAM and the field list, so there is a position
contamination hazard. The mitigation is mechanical: v7 accepts bit positions only when they are present
in the delivered evidence spans, and `PAGEINDEX.md` / `PAGEINDEX-SAMPLE.md` remained unread by this
coding session (freeze/subject scripts may hash or feed the PAGEINDEX context). D8 is therefore not a
surprise-retrieval claim; it is a controlled content-plus-delivery repair over the same two extracted
documents.

### 2.11 T8 harness-fix re-count (2026-07-07) — the D8 headline under a repaired scorer (D9)

§2.10's "5/5 vs 0/5" was built on a **harness validity bug**: the write-trace stub returned all-ones on
every read, which hangs the idiomatic free-channel busy-wait (`while (XDMAC_GS & STx)`) before the
subject's first write. Four of the five D8 same-day PageIndex "failures" were **zero-write** runs whose
code held the complete workaround; the predicate scored a hang as a workaround failure. D9 fixes the
**peripheral model** (not the predicate, not the subject code): `XDMAC_GS` (0x24) reads idle `STx=0`
(DS60001527J p.494: channel enable "permitted if `XDMAC_GS.STx` was read as '0'"; p.451: hardware
clears `STx` on completion) and `XDMAC_CISx` (`0x5C + x*0x40`) reads `BIS`-only done (p.451/461); every
other offset keeps the all-ones default. `score.py` and `predicates/t8.py` are byte-unchanged
(`same70_trace.repl` `d2f9c7f5…` → `6ee0427a…`; `D9-RUNBOOK.md`).

**Regression (diagnostic, before any counted call).** Re-scoring ALL 38 committed T8 `output.c` under
the fix flips exactly **5 runs, all `fail→pass`, all previously zero-write** (D2 PAGEINDEX/r4, D8
PAGEINDEX/r1–r4); **no other verdict moves** — v7 stays 5/5, D6 CARAMEL-v1/v6 write-level fails stay
fails, D2 CARAMEL-v4 stays 0/5, crashes stay crashes. The fix flips no non-artifact verdict. Two benign
non-striding write-count deltas are explained in `experiment/diagnostics/d9-harness-fix/regression.md`.

**Counted re-run (fresh generations, same day, same fix).** Pre-registered
(`predictions-t8v9.json`) and frozen (`freeze-t8v9.lock`, 83 files; `score.py` hash-verified vs
`freeze.lock`; both contexts hash-verified byte-identical to `freeze-t8v7.lock`; harness hash asserted
changed) before the first call. Exactly 10 counted `deepseek-v4-pro` calls, N=5, fixed order T8 ×
CARAMEL-v7 then T8 × PAGEINDEX, tools/network off, fresh sessions, canary clean 10/10, no early stop.

| Task | v7 (2026-07-07, fixed) | PageIndex (2026-07-07, fixed) | v7 D8 (pre-fix) | PageIndex D8 same-day (pre-fix, artifact) | PageIndex D2 (pre-fix; valid-filtered) |
|---|---:|---:|---:|---:|---:|
| T8 | **5/5** | **4/5** | 5/5 | ~~0/5~~ → 4/5 re-scored | 3/5 → 3/4 valid → 4/5 re-scored |

PageIndex's one miss (r2) is a genuine compile/trace **crash**, not a workaround failure; its other four
runs write the correct UBS+DS stride. **No zero-write runs in either arm** — the fix holds on fresh
outputs, so pre-registered reading **(d)** (STOP) does not fire.

**Reading (honest, exactly as pre-registered).** The tally gap is **one run** (5 vs 4), and that gap is
a PageIndex *crash*, not a striding failure — on the workaround itself the two arms are effectively
tied (v7 5/5 vs PageIndex 4/4 among compiling runs). Pre-registered reading **(b)** is the honest one:
**no robust tally beat.** Reading (a)'s literal condition (v7 ≥4/5 ∧ v7 > PageIndex) is technically met,
but a one-run, crash-driven margin is within noise and this writeup does not manufacture a performance
headline from it. **What survives, scoped to these tested baselines / this subject / this date, is
exactly what (b) stakes:** (1) **determinism** — all five v7 runs emit the identical register
programming (`CC0=0x000D0051` `DAM=3`, `CDS_MSP0` high half `0xFFFF`, `CDUS_MSP0=0`), zero run-to-run
variance, versus PageIndex's per-run re-derivation (one of which failed to compile); (2) **cost** — the
v7 subject bundle is **≈7.1× smaller** than the PageIndex bundle (18,989 vs 134,488 bytes; ≈1/7 of the
delivery, not the ~1/15 the pre-registration loosely estimated — measured here and corrected); (3) the
**mechanical audit trail** — every v7 register value traces to a cited in-corpus claim + evidence span
through the `validate_recipe`/`scan_rendered` gates, which PageIndex's retrieve-only pipeline does not
provide.

**Net.** The defensible D8 headline was an artifact. Under a repaired, byte-stable scorer the equal-source
comparison on T8 is a **near-tie in correctness** (5/5 vs 4/5, the gap a lone crash), and Caramel's real,
surviving edge is **determinism + delivery cost + auditability**, not a performance win. The three
qualified-task conclusions from §2.8 stand: a competent structure-aware baseline solves T8 once it can
execute, and Caramel does not out-*score* it here — it out-*audits* and out-*compresses* it.

## 3. Honesty section (mandatory)

- **T7's fact was disclosed to the packet builder.** The single fact "use PCK1" was handed to the T7
  packet builder by the qualification handoff, so T7 binding was **not blind**. RAG retrieved the same
  fact and still scored 0/3, so the *uptake* reading (subject uses the fact only when the packet frames
  it) survives — but the non-blind binding must be stated, and T7 is now the weakest surviving
  discriminator (5/8, regressed).
- **T6/T7 passes leaned on subject-assumed pin/base values.** The packets did not cover pin-mux; the
  subject supplied assumed PIOA pin mappings (T6) and PMC/PIO bases (T7), flagged as assumptions, and
  they happened to satisfy the traces. Those passes are not fully corpus-grounded.
- **Builder models by phase.** Qualification and the first Caramel run's findings/packets were built by
  GPT-5.5/Codex. This follow-up (findings F-029..034, the T1 re-bind, the CARAMEL-v2 packet, the
  GraphRAG diagnosis/repair, and the replication/scoring) was built by **Claude Opus 4.8**
  (`claude-opus-4-8`). The counted subject was always `deepseek-v4-pro`.
- **The GRAG-v2 re-screen was executed across three agents** (index: operator GPT-5.5 window;
  frozen queries + T1 context: Opus D-agent, which hit a session limit; T5–T8 contexts, counted
  cells, scoring, and this update: **Claude Fable** `claude-fable-5`). The query texts were frozen
  before any answer was generated and the lock was committed before any counted call, so the split
  does not touch the counted protocol; it is recorded in `freeze-grag2.lock`.
- **The GRAG-v2 qualification impact is asymmetric and reported as such.** T7 retired (baseline 3/3),
  T5 weakened (baseline 2/3 vs Caramel 8/8), T1/T6/T8 unaffected (0/3). The headline "baselines 0/45"
  from qualification refers to the v1 narrative-taxonomy GraphRAG and may not be quoted without this
  paragraph.
- **N per cell.** Qualification N=3/arm; first Caramel run N=3; this follow-up N=5 (T1 retest and each
  T5-T8 replication cell); the uptake delivery test N=5/cell.
- **The uptake checklist axis was not actually measured.** Both `chk` cells returned a zero
  difference vs their `v4` cell, but T1 sat at the floor (0/5) and T6 at the ceiling (5/5), so neither
  had headroom for a checklist effect to register. Reported as a null on the *measurement*, not
  evidence the checklist does nothing — that axis needs a mid-range task to test. Builder for the
  uptake arms/packets/scoring was **Claude Opus 4.8**; subject `deepseek-v4-pro`.
- **Verification passes were self-checks by the building agent, not independent.** The Phase-1
  entailment re-check of F-029..034 was performed by the same agent that authored them (one claim
  narrowed, one set to medium confidence; no independent reviewer).
- **Scope limit of the gold.** The predicates score **configuration correctness** (register/bit-field
  packing and ordering under the rev-A errata) against vendor-HAL-derived MMIO traces — not analog
  timing, not electrical behavior, not on real silicon. A pass means "wrote the right config a
  competent HAL would write," nothing stronger. Some predicates are strict exact-value checks (e.g.
  T1 requires `NSJW==0`), which penalize benign packing variance.
- **Claims remain unvalidated at scale.** Per constitution §6, correctness is measured, not assumed;
  these are small-N results on one MCU family. Nothing here establishes a general or statistically
  powered claim about the knowledge layer.
- **D6 fairness rules honored (stated for the record).** For the §2.9 head-to-head: `PAGEINDEX.md` /
  `PAGEINDEX-SAMPLE.md` were **not read** at any point in the window, so the v6 recipe is not derived
  from PageIndex's answer (no circularity); the apply-pass model saw only task + bound claims +
  evidence spans; the 7 T8 bound findings and the manifest are byte-identical to the D2 tip (evidence
  spans re-verified against each finding's `excerpt_sha256` at render time); and the parallel D7
  `F-same70-038` base candidate is **excluded** — the branch is based on the clean D2 tip `5728fd4`,
  and the freeze aborts if F-038 is present.
- **The v6 delivery format was a builder choice, disclosed.** CARAMEL-v6 expresses register values as
  field lists (`DAM=3`), not pre-packed hex words. This was forced by the mechanical grounding gate,
  not by evidence: a packed word is a *derived* value that `render_recipe` produced unreliably under
  cite-or-flag, so field-lists were the cleanly-groundable form. It is a confound on the §2.9 null
  (3/4 non-crash v6 fails were DAM bit-position errors the field-list did not pin) and the natural
  next variant is a packed-hex v6 — flagged in Open items, not run this window.
- **The v6 packet is a single committed render of a stochastic apply pass.** deepseek-v4-flash at
  temperature 0 is not perfectly deterministic on this provider; the packet under test is the one
  committed artifact (hashes in `render-metadata.json`), frozen before the counted calls — the same
  discipline as PageIndex's committed native tree + render, not re-run at score time.
- **D6 builder/model split.** The D6 pipeline (runbook, apply-pass renderer, recipe gate, freeze,
  screen, this writeup) was built by **Claude Opus 4.8** (`claude-opus-4-8`); the apply-pass *render*
  model was `deepseek-v4-flash` (1 call, ~$0.0006); the counted subject was `deepseek-v4-pro`.
- **The scorer/harness changed mid-experiment (D9).** `harness/same70_trace.repl` was edited between
  D8 and D9 (`d2f9c7f5…` → `6ee0427a…`) to model idle XDMAC status. `score.py` (`4626bfb0…`) and
  `predicates/t8.py` (`626bf6b7…`) are byte-unchanged, so the freeze scorer-integrity check still passes
  against `freeze.lock`; but the harness is part of the measurement, so every pre-D9 T8 row is a
  **different-harness** measurement and is labeled "pre-fix harness" wherever compared to a D9 row. The
  before/after lineage is pinned in `freeze-t8v9.lock` and `D9-RUNBOOK.md`.
- **The D9 fix was designed after seeing PageIndex's failures — a bias hazard, mitigated mechanically.**
  The harness bug was found by inspecting PageIndex's zero-write runs, so a fix that "happens to help
  PageIndex" is a real concern. Mitigation (Step 1.3, `experiment/diagnostics/d9-harness-fix/`): the fix
  was re-scored against ALL 38 committed T8 outputs and flips **only** the 5 zero-write artifact runs
  (`fail→pass`) — no non-artifact verdict moves in any arm, and the change is to the datasheet-grounded
  peripheral model, never to `predicates/t8.py`'s pass logic. The idle values (GS `STx=0`, CIS `BIS`)
  are the reset/completion states the datasheet specifies, not values chosen to pass a run.
- **Crashes remain counted as fails, in both arms.** D8/D9 PageIndex each had one compile/trace crash
  (counted as a fail), as did several CARAMEL-v1/v6 runs. The D9 fix does not touch compilation; a crash
  is a genuine subject failure, not a harness artifact, and stays a fail. So the D9 PageIndex 4/5 is
  "4 pass, 1 crash," and the near-tie reading treats that crash as a real (if lucky-for-v7) miss.
- **D9 builder/model split.** The D9 harness fix, regression, freeze, counted screen, and this writeup
  were built by **Claude Opus 4.8** (`claude-opus-4-8`); the counted subject was `deepseek-v4-pro`. No
  new render/apply-pass call this window (both contexts frozen byte-identical to D8).

## 4. Open items

- **Pin-mux grounding.** ~~T6/T7 depend on pin/base values the packets do not cover~~ — **partly
  resolved 2026-07-05 (D-phase W2).** F-035 (TWD0=PA3/TWCK0=PA4, PIO A Peripheral A) and F-036
  (PCK1=PA17/PA21 Peripheral B) ground the pin/peripheral-function from the datasheet §14.2. **T6
  retest 4/5** confirms this removed the assumed-pin dependency. The PIO/PMC *base addresses* remain
  gaps: they survive only in a product memory-map table whose column alignment did not survive text
  extraction, so they were NOT invented — and the scorer supplies them via `#define` anyway.
- **Rev-A MCAN_FBTP field positions** remain corpus-absent. **W3 research rung (2026-07-05):
  NOT_FOUND in serious sources** — the register was renamed FBTP→DBTP (TDCO moved to a new TDCR) in
  later M_CAN, so every current primary-vendor source documents DBTP+TDCR, not the rev-A FBTP layout;
  it survives only on ≤reputable_secondary mirrors and vendor HAL headers. Escalated to ask_expert.
  T1 still flags these positions as assumptions. **T1 retest 0/5** (regressed from v2 2/5): the S06
  reset-value worked-packing anchored the subject on reset field values (NSJW=3) where the 40 MHz
  gold needs NSJW=0 — a negative result about the worked-packing format, not about the FBTP gap.
- **Structured-scope retrofit.** ~~The original 28 were deliberately not retrofitted~~ — **done
  2026-07-05 (D-phase W1a):** all 28 now carry additive, source-grounded `scope:` blocks
  (`silicon_revisions` taken verbatim from each erratum's "Affected Silicon Revisions" table),
  making applicability mechanically inspectable corpus-wide. Additive frontmatter only — no
  claim-text/role changes, so the counted arc is unaffected.
- **Live-corpus `caramel report` audit exhibit — DEFERRED (D-phase W1d → post-W4 "B-post").** The
  live mcu_errata corpus predates the P5 core `Finding` schema and does not load under the core
  `caramel` CLI (`claim_role: override`, procedure-without-`steps`, free-text `contradiction_scan`;
  see `specs/EXECUTION-TRACKER.md` §B). Per operator decision the corpus is NOT reshaped before the
  counted D-phase retest (a mid-experiment migration would confound the readings); the S08 knowledge
  report is exercised by its self-contained fixture golden for now, and the live-slice report exhibit
  lands with the post-W4 corpus→core migration. The D-phase CARAMEL-v3 packets are produced by a
  committed demo renderer (`infra/render_packet.py`) that reproduces the packet format and ports the
  S06 register field-table code path — labelled "demo renderer, S06 table format".
- **Selector accuracy at scale.** Binding was task-text-informed and predicate-blind; its precision was
  not measured beyond these five tasks.
- ~~GraphRAG re-screen~~ — **done 2026-07-05** (§2.4). GraphRAG is now under an operator moratorium
  (cost); the next screen's competent-retrieval baseline is PageIndex-class
  (`specs/current-decisions.md` §0b.7–8).
- **T7 is retired and T8 dropped**: T7 lost qualification (GRAG-v2 3/3) on top of being non-blind and
  regressed; T8's discriminator did not replicate. Neither may be cited as a Caramel win. The surviving
  discriminator set is **T5 (weakened: reliability edge only), T6, and the T1 partial arc**.
