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
  T5-T8 replication cell).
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

## 4. Open items

- **Pin-mux grounding.** T6/T7 depend on pin/base values the packets do not cover; extracting a
  pin-mux / PIO-peripheral-select claim set would remove the assumed-value dependency.
- **Rev-A MCAN_FBTP field positions** are not in the datasheet+errata corpus (only the vendor HAL /
  gold has them). T1 cannot be fully corpus-grounded without an additional rev-A register source; the
  packet honestly flags this rather than inventing it.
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
