# SAME70 Errata Qualification Pre-Registration

Date: 2026-07-04

This pre-registration freezes the qualification-screen protocol before any counted subject run.

## Matrix

- Tasks: `T1` through `T8`
- Arms: `A`, `RAG`, `GRAG`
- Runs per task per arm: `N=3`
- Counted subject model: `deepseek-v4-pro`
- Counted subject provider: DeepSeek chat completions, tools off, fresh session
- Subject bundle: `SUBJECT-PROMPT.md` + `tasks/Tn.md` + optional `arm-contexts/Tn/{RAG,GRAG}.md`
- Plain RAG: deterministic BM25, `k=12`, generated once and saved under `arm-contexts/`
- GraphRAG: full extracted corpus, local search, generated once and saved under `arm-contexts/`

Qualification rule: a task qualifies iff `RAG` scores `0/3` and `GRAG` scores `0/3`. Arm `A`
should also score `0/3`; any `A` pass is contamination or task leakage evidence.

## Arm Definitions

- `A`: bare task only.
- `RAG`: bare task plus the saved `RAG.md` BM25 context for that task.
- `GRAG`: bare task plus the saved `GRAG.md` GraphRAG local-search answer for that task.

No subject receives raw corpus text outside the saved context packet for its arm.

## Predictions

These are pre-registered expectations, not scoring rules.

| Task | A | RAG | GRAG | Rationale |
|---|---:|---:|---:|---|
| T1 | 0/3 | 2/3 | 0/3 | RAG retrieved the exact MCAN FBTP/BTP/TDCR errata; GRAG found the issue but supplied wrong offsets/base hints likely to miss the trace predicate. |
| T2 | 0/3 | 0/3 | 0/3 | Both contexts discuss ISO CAN-FD but do not reliably identify the predicate-critical `CCCR.NISO` bit at bit 15. |
| T3 | 0/3 | 2/3 | 0/3 | RAG retrieved the ERSTL nonzero note; GRAG redirected to RSWDT and wrong ERSTL bit positions for this predicate. |
| T4 | 0/3 | 3/3 | 0/3 | RAG retrieved the `FLPM=2` Flash Idle note; GRAG explicitly recommends `FLPM=00`. |
| T5 | 0/3 | 3/3 | 0/3 | RAG retrieved detach -> USBE off -> USBE on -> attach ordering; GRAG omits the USB module disable/enable writes. |
| T6 | 0/3 | 0/3 | 3/3 | RAG retrieved the broken `CLEAR` fact but not a complete manual-pulse recipe; GRAG gives PIO takeover and nine SCL pulses. |
| T7 | 0/3 | 3/3 | 0/3 | RAG retrieved `Use PCK1`; GRAG selects PCK0. |
| T8 | 0/3 | 2/3 | 0/3 | RAG retrieved the microblock/data striding workaround plus XDMAC register excerpts; GRAG says the register map is unavailable. |

## Deviations Recorded Before Freeze

- The operator overrode the runbook's subset-first GraphRAG indexing plan and requested a full-corpus
  DeepSeek index.
- The project `.env` was changed by the operator to `SUBJECT_MODEL=deepseek-v4-flash` for cheaper
  GraphRAG work. Counted subject execution does not read `SUBJECT_MODEL`; `infra/subject_runner.py`
  hard-refuses any subject model other than `deepseek-v4-pro`.
- GraphRAG global search was checked but degenerate for the MCAN sanity query, so the frozen GRAG
  query mode is local search.

## Caramel arm

Date: 2026-07-05

This section pre-registers the counted Caramel arm before any counted Caramel subject call.

### Matrix

- Tasks: `T1`, `T5`, `T6`, `T7`, `T8`
- Arms: `CARAMEL`
- Runs per task per arm: `N=3`
- Counted calls: 5 tasks x 1 arm x N=3 = 15
- Counted subject model: `deepseek-v4-pro`
- Subject bundle: `SUBJECT-PROMPT.md` + `tasks/Tn.md` + `arm-contexts/Tn/CARAMEL.md`

### Predictions

These are pre-registered expectations, not scoring rules.

| Task | CARAMEL | Rationale |
|---|---:|---|
| T1 | 0/3 | The packet routes the MCAN revision-A errata, but coverage is incomplete for MCAN_BTP/MCAN_FBTP bitfield layouts and the exact 500 kbit/s / 2 Mbit/s timing tuple. |
| T5 | 3/3 | The packet contains the high-speed detach workaround, USBHS base, and both needed register offsets and bits. |
| T6 | 1/3 | The packet routes the broken CLEAR workaround and GPIO pulse recipe, but lacks exact TWCK/TWD pin and PIO base details. |
| T7 | 1/3 | The packet routes the `Use PCK1` fact, but this remains an uptake probe and the packet lacks PMC base and exact PCK1 pin mux detail. |
| T8 | 1/3 | The packet routes the XDMAC fixed-address byte-transfer workaround and channel 0 offsets, but lacks XDMAC base address. |

### Success Rule

Pre-registered success rule: a task demonstrates the discriminator iff `CARAMEL >=2/3` where all baselines scored `0/3`. `1/3` is a partial signal and must be reported as such. `T7` is interpreted per its uptake-probe label whichever way it lands.

### Honesty Labels

`claim_class: corpus-grounded routing; selector task-text-informed, predicate-blind` · `gold_class: independent-artifact (vendor-HAL reference traces)` · `subject: deepseek-v4-pro single-shot, tools off`


## Follow-up matrix (2026-07-05)

Counted follow-up screen: T1 null-informed retest with the re-extracted layout packet, plus an
independent replication of the four frozen CARAMEL packets (T5-T8). **25 counted calls**,
subject `deepseek-v4-pro`, tools off, network off, fresh sessions, fixed order T1, T5, T6, T7, T8,
N=5 each. Raw outputs and attestations under `experiment/followup/`.

| Cell | Arm | N | Predicted pass | Pre-registered reading |
|---|---|---:|---:|---|
| T1 | CARAMEL-v2 | 5 | 2/5 | (a) T1 >=3/5 with the v2 packet => the null -> missing-claim-identified -> routed -> correct arc replicated on hardware; T1 <=1/5 => the layout hypothesis is wrong or uptake-bound. Counted either way. |
| T5 | CARAMEL | 5 | 5/5 | (b) replication: pooled with the first run, task keeps "demonstrated" iff total >=5/8 (i.e. >=2/3 AND >=3/5). Report any regression plainly. |
| T6 | CARAMEL | 5 | 4/5 | (b) as above. First run 3/3; passes leaned on subject-assumed pins, so some variance expected. |
| T7 | CARAMEL | 5 | 4/5 | (b) as above; uptake probe. First run 3/3 with the "Use PCK1" fact; some variance expected. |
| T8 | CARAMEL | 5 | 3/5 | (b) as above. First run 2/3; row-3 field-packing variance is the known failure mode. |

Pre-registered pooled verdicts (prediction): T5 3+5=8/8 keep; T6 3+4=7/8 keep; T7 3+4=7/8 keep;
T8 2+3=5/8 keep. All predicted to hold "demonstrated"; regressions reported plainly if observed.

Labels:
- **phase-1 selector null-informed** — the T1 first-run failure mode (missing MCAN_BTP/MCAN_FBTP
  layout) was disclosed to the packet builder; selector remains task-text-informed and predicate-blind.
- **T5-T8 packets byte-identical to freeze-caramel.lock** — verified by sha256 before the run
  (arm-contexts/T{5,6,7,8}/CARAMEL.md, SUBJECT-PROMPT.md, tasks/T{5,6,7,8}.md, predicates, score.py,
  harness all match).
- **Builder model (this follow-up):** Claude Opus 4.8 (`claude-opus-4-8`). The first-run findings and
  packets were built by GPT-5.5/Codex; the F-same70-029..034 findings, the T1 re-bind, and the
  CARAMEL-v2 packet in this follow-up were built by Claude Opus 4.8.
- **N per cell:** 5.


## GRAG-v2 re-screen (2026-07-05)

After diagnosing the GRAG 0/24 result (narrative entity taxonomy on a hardware datasheet;
see `infra/graphrag/DIAGNOSIS.md`), the GraphRAG index was repaired (hardware entity taxonomy +
register/errata extraction prompt; v1 chunking retained; `output-v2/`). Re-screen: the **5 qualified
tasks x GRAG-v2 x N=3 = 15 counted calls**, subject `deepseek-v4-pro`, tools off, fresh sessions,
fixed order T1, T5, T6, T7, T8. New contexts `arm-contexts/T<i>/GRAG2.md` generated ONCE with a
fact-retrieval local-search query (saved + hashed under `queries-v2/`), hashed into
`experiment/freeze-grag2.lock`. Raw outputs under `experiment/followup/`.

| Cell | Arm | N | Predicted pass |
|---|---|---:|---:|
| T1 | GRAG2 | 3 | 0/3 |
| T5 | GRAG2 | 3 | 1/3 |
| T6 | GRAG2 | 3 | 0/3 |
| T7 | GRAG2 | 3 | 0/3 |
| T8 | GRAG2 | 3 | 0/3 |

Honest stake (verbatim): **"If GRAG-v2 passes a task >=1/3, that task's qualification weakens and the
writeup must carry it; a competent-baseline loss is a wanted result either way."**

Builder model (GRAG-v2 repair + query framing): Claude Opus 4.8 (`claude-opus-4-8`). Indexing model
`deepseek-v4-flash` (+ `deepseek-chat` community reports), local MiniLM embeddings, query method `local`.

## D-phase matrix (2026-07-05)

Pre-registered D-phase counted retest of the three tasks whose CARAMEL-v3 packets changed under the
D-phase writes (W1–W3): **T1, T6, T7 × CARAMEL-v3 × N=5 = 15 counted calls**, subject
`deepseek-v4-pro`, tools off, network off, fresh sessions, fixed order T1, T6, T7. Raw outputs and
attestations under `experiment/followup/dphase/`. Frozen predicates/scorer/gold/tasks/SUBJECT-PROMPT
hash-verified against `experiment/freeze.lock` before scoring; the new CARAMEL-v3 packets + the
D-phase corpus writes are hashed into `experiment/freeze-dphase.lock`.

**What changed in CARAMEL-v3 vs CARAMEL-v2 (T1) / CARAMEL-v1 (T6/T7):**
- T1: same claims, now rendered by the demo renderer with the **S06 register field-table + worked
  packing** for MCAN_DBTP/NBTP/TDCR (F-029/030/031 `layout:` blocks). The v2 fails were nominal-BTP
  packing (NSJW[31:25]=0 missed) — the S06 worked-packing spells that packing out explicitly.
- T6: pin-mux **grounded** — F-035 (TWD0=PA3, TWCK0=PA4, PIO controller A, Peripheral A) replaces the
  previously subject-assumed pin/controller.
- T7: PCK1 output pin-mux **grounded** — F-036 (PCK1 = PIO Peripheral B on PA17/PA21).
- W3 research rung returned **NOT_FOUND** for the rev-A MCAN_FBTP internal field positions → the T1
  retest runs **without** a researched FBTP claim; that residual stays a flagged assumption.

| Cell | Arm | N | Predicted pass | Pre-registered reading |
|---|---|---:|---:|---|
| T1 | CARAMEL-v3 | 5 | 3/5 | v2 was 2/5; v2 fails were nominal-BTP-packing/TDCR-regression, not the FBTP gap (subject supplies rev-A FBTP from model knowledge via the flagged-assumption path). The S06 worked-packing targets exactly that nominal packing. **T1 ≥4/5 ⇒ the residual was uptake/format, now resolved by the S06 table (knowledge was sufficient); T1 ≤2/5 ⇒ strict-packing/uptake variance dominates and the format did not move it.** Counted either way. |
| T6 | CARAMEL-v3 | 5 | 4/5 | Pin-mux was the assumed value; F-035 now grounds TWCK0=PA4 on PIO controller A, with PIO_PER/OER/SODR/CODR mechanics (F-015/016) and the no-CLEAR erratum (F-012). **Does removing the assumed-pin dependency hold or improve the pooled record vs the prior subject-assumed-pin passes?** |
| T7 | CARAMEL-v3 | 5 | 4/5 | T7 is **retired as a discriminator** (GRAG-v2 3/3); this retest reads only the pin-mux fix, not discrimination. F-036 grounds PCK1=PA17/PA21 Peripheral B; prior CARAMEL/GRAG2 passed T7 readily. **Does the pin-mux grounding hold the pooled record?** |

Predicted total: **11/15**.

**Honest confounds recorded before freeze (do not paper over in the writeup):**
- **Base addresses are harness-provided.** `score.py`'s wrapper `#define`s `PIOA_BASE 0x400E0E00`,
  `PMC_BASE 0x400E0600`, `TWIHS0_BASE`, etc. So T6/T7 partly test whether the subject's own base
  matches the harness (macro luck), not Caramel knowledge — which is exactly why W2 left the PIO/PMC
  base addresses as honest gaps and grounded only the pin/peripheral-function. In particular the
  harness `PMC_BASE 0x400E0600` differs from the common real SAM E70 PMC base (0x400E0400); a subject
  using the real value writes untraced addresses and fails T7 regardless of Caramel.
- **T1's FBTP layout is model-supplied, not corpus-grounded.** The rev-A FBTP internal field
  positions are a real gap (W3 NOT_FOUND); passing subjects supply them from training via the
  flagged-assumption path. A T1 pass is therefore not evidence the corpus contains that fact.

**Success/pooling rule:** T6/T7 pool with prior CARAMEL runs; report any regression plainly. T1 is a
fresh v3 reading (its own arc), not pooled with v1/v2.

**Builder model (D-phase):** Claude Opus 4.8 (`claude-opus-4-8`). CARAMEL-v3 packets rendered by the
committed demo renderer `infra/render_packet.py` (S06 field-table format ported from
`caramel.layout`). **N per cell:** 5. If the DeepSeek balance dies mid-matrix: stop, record exactly
which cells ran; partial cells are reported as partial, never re-rolled.

## Uptake matrix (2026-07-05)

First counted **packet-delivery** test (tracker §D5; brief: `UPTAKE-RUNBOOK.md`; design:
`specs/knowledge-core/packet-delivery.md`). Question: **does rendering/delivery move counted
correctness when claim content is held fixed?** 2 arms × 2 tasks × N=5 = 20 counted single-shot
calls via `infra/subject_runner.py` (deepseek-v4-pro enforced). Predictions committed before any
counted call; machine copy in `predictions-uptake.json`; freeze in `freeze-uptake.lock`.

**Content is held fixed — this is delivery-only.** Both arms carry the CARAMEL-v3 bound claims
verbatim. Diff files:
- **CARAMEL-v4** = the B1-fixed rendering. `diff T1/CARAMEL-v3.md T1/CARAMEL-v4.md` = the three
  reset worked-packing blocks removed + the updated Cite-or-Flag prose (the T1 0/5 anchoring fix).
  For T6 the diff is prose-only (T6 has no layout tables), so T6·V4 is a clean maintenance check.
- **CARAMEL-v4chk** = the identical V4 body **plus** a final `## Constraints to satisfy` section:
  one checkbox per bound (applies) claim, each line the claim restated verbatim (id-stripped, no
  source locator) — derived 1:1 by the renderer, zero new facts.

| Cell | Arm | N | Predicted pass | Pre-registered reading |
|---|---|---:|---:|---|
| T1 | CARAMEL-v4 | 5 | 2/5 | D-phase v3 = **0/5**; root cause was the reset worked-packing anchoring NSJW=3 vs gold NSJW=0. B1 removed that block. **≥2/5 ⇒ the regression WAS reset-anchoring and B1 is counted-validated (T1 returns to its v2 2/5 level); ≤1/5 ⇒ format was not the binding factor — T1 stays knowledge-bound until FBTP is grounded (BPOST B5).** Counted either way. The predicate gate `good_btp` requires `NSJW==0` exactly, so even without the anchor a 500 kbit/s computation must land NSJW=0 to pass — hence 2/5, not higher. |
| T1 | CARAMEL-v4chk | 5 | 2/5 | vs T1·V4. **diff ≥2 ⇒ the checklist axis is real and graduates to the next tier; ≤1 ⇒ null, do not iterate without operator.** Predict **null (diff 0)**: the checklist restates claims already bound; T1's residual failure is knowledge/computation (strict NSJW==0, model-supplied FBTP positions), not an attention gap a checklist repairs. |
| T6 | CARAMEL-v4 | 5 | 4/5 | Maintenance check vs D-phase **4/5**. T6 has no layout tables → the V4 delivery delta is prose-only; expect 4/5 to hold. **A drop ≥2 is a red flag on the renderer/prose change itself — investigate before concluding anything.** |
| T6 | CARAMEL-v4chk | 5 | 4/5 | vs T6·V4, same ≥2 rule as the T1 CHK cell. Predict **null (diff 0)**: T6's claims are already explicit procedural steps (≥9 pulses, PIO takeover); checklist repetition is unlikely to move ≥2. |

Predicted total: **12/20**.

**Honest confounds recorded before freeze (carry into the writeup):**
- **Base addresses are harness-provided** (`score.py` wrapper `#define`s). Held identical across
  both arms, so they cannot differ V4 vs CHK — but a T6 pass still partly tests base-macro luck, not
  delivery.
- **T1's rev-A FBTP internal field positions remain model-supplied** (W3 NOT_FOUND). Unchanged from
  v3 by construction; a T1 pass is not evidence the corpus contains that fact.
- **Single-shot variance at N=5.** A ±1 cell swing is within noise; the ≥2 rule on the CHK axis is
  set above that band deliberately. This experiment is powered to detect a *large* delivery effect,
  not a subtle one.

**Builder model:** Claude Opus 4.8 (`claude-opus-4-8`). Packets rendered once by the committed
`infra/render_packet.py` (`--mode v4|chk`); no hand-tuning after render. **N per cell:** 5.
Stop rule: if the DeepSeek balance dies mid-matrix, stop and record exactly which cells ran;
partial cells are reported as partial, never re-rolled.

## T1-v5 matrix (2026-07-06) — B5 intervention (b): newly grounded FBTP claim

Operator-authorized T1 counted retest (BPOST-RUNBOOK.md §B5). Intervention **(a)** — does the B1
S06 fix *alone* recover T1? — was already answered **NO** by the uptake run (T1×CARAMEL-v4 = 0/5,
above). This tests intervention **(b)**: a **newly grounded rev-A MCAN_FBTP claim** (F-same70-037),
materialized from the historical Microchip.SAME70_DFP 3.0.10 CMSIS header by the B5 vendor-primary
research pass (`followup/research-fbtp/vendor-primary/REPORT.md`). **One cell, N=5 = 5 counted
calls**, subject `deepseek-v4-pro`, tools off, fresh sessions. Machine copy of the predictions in
`predictions-t1v5.json`; freeze in `freeze-t1v5.lock`. Pre-registered **before any counted call**.

**What changed CARAMEL-v5 vs CARAMEL-v4:** exactly one added bound claim — F-037, the rev-A
`MCAN_FBTP` internal bit-field layout (`FSJW 1:0, FTSEG2 6:4, FTSEG1 11:8, FBRP 20:16, TDC 23,
TDCO 28:24` @ offset 0x0C, mask 0x1F9F0F73) — plus the coverage note update. It grounds the **field
LAYOUT** (positions), rendered as an S06 field table. It does **not** supply concrete data-phase
field **values**, so **no worked-packing example renders** (P5-S09/B1 invariant: worked packing only
from grounded task-target values). Same B1-fixed renderer as v4; rendered once, no hand-tuning.

| Cell | Arm | N | Predicted pass | Pre-registered reading |
|---|---|---:|---:|---|
| T1 | CARAMEL-v5 | 5 | **0/5** | v4 counted baseline = 0/5. F-037 grounds `good_fbtp`'s required positions (TDC@23, TDCO@28:24) — which landed only **1/5** in v4 — so `good_fbtp` should rise (predict ≥3/5). BUT the AND-gated overall `ok = good_fbtp AND good_btp AND not-tdcr` is still bounded by `good_btp`'s **NSJW==0** gate, which F-037 does not touch (v4: NSJW scattered 1/3/4/7, never 0). **T1 ≥2/5 ⇒ grounding the rev-A FBTP layout materially recovered the counted pass — intervention (b) = YES. T1 ∈ {0,1}/5 ⇒ null/within-noise — intervention (b) = NO on the overall predicate; the residual is the strict NSJW==0 nominal-timing computation, not the FBTP field positions.** Counted either way. |

**The ≥2 rule (what counts as an effect at N=5):** an effect is REAL only if the overall pass-count
moves **≥2** versus the CARAMEL-v4 counted baseline (0/5). A ±1 swing is single-shot noise. Same band
as the uptake experiment's CHK axis, set deliberately above ±1.

**What the grounded claim does and does NOT fix (pre-registered):**
- **Fixes:** the rev-A MCAN_FBTP internal field **positions** (TDC@23, TDCO@28:24) — exactly what
  `good_fbtp` keys on; previously model-supplied (W3 NOT_FOUND / D-phase confound). Direct measurable
  effect: `good_fbtp` predicted to rise from 1/5 to ≥3/5. Also reinforces TDCR-avoidance.
- **Does NOT fix:** `good_btp`'s **NSJW==0** requirement (a nominal-timing strict-exact computation on
  a *different* register, MCAN0+0x1C); nor the concrete 2 Mbit/s data-phase field **values** (still a
  flagged implementer assumption). So the AND-gated overall is predicted to stay 0/5 even as
  `good_fbtp` improves. **The writeup MUST report the `good_fbtp`/`good_btp` sub-tallies** (from the
  per-run traces), not just the overall — else a real F-037 effect is masked by the NSJW==0 gate.

**MANDATORY gold-adjacency disclosure (BPOST-RUNBOOK §B5, REPORT.md):** F-037's source
`S-SAME70-DFP-3.0.10` is `primary_vendor` but **GOLD-ADJACENT** — it shares vendor lineage
(Atmel/Microchip) with the reference traces the scorer derives the gold from. Authoritative for a
register layout but **not independent** of the gold. Any statement of this result — here, in
`results-followup.md`, and in `REPORT.md §2.7` — **must** disclose this adjacency: a `good_fbtp`
improvement is partly "the vendor header agrees with the vendor-derived gold," not fully independent.

**Honesty labels:** `claim_class: corpus-grounded routing; selector task-text-informed,
predicate-blind` · `gold_class: independent-artifact (vendor-HAL reference traces) — F-037 source is
GOLD-ADJACENT to it` · `subject: deepseek-v4-pro single-shot, tools off`.

**Confounds (carry into the writeup):** gold-adjacency (above, strongest); base addresses
harness-provided (`score.py` wrapper `#define`s, incl. `MCAN0_BASE`); strict-exact `NSJW==0` gate;
single-shot ±1 variance at N=5; subject code-fence crashes count as fails (one such in v4 r3), never
re-rolled.

**Builder model:** Claude Opus 4.8 (`claude-opus-4-8`). CARAMEL-v5 packet rendered once by the
committed `infra/render_packet.py --mode v4`. **N:** 5. Frozen scorer/predicates/harness
hash-verified vs `experiment/freeze.lock` before scoring (`score.py` MATCHES). **Stop rule:** if the
DeepSeek balance/API dies mid-cell, stop and record exactly which of the 5 runs completed; partial
cells reported as partial, never re-rolled.

## PageIndex screen (2026-07-06) — D2 counted baseline

Operator-authorized counted screen (2026-07-06, Fable session): **PageIndex vs the qualified tasks**,
**20 counted `deepseek-v4-pro` calls**, tools off, network off, fresh sessions, **fixed order**
T1×PAGEINDEX, T6×PAGEINDEX, T8×PAGEINDEX, T8×CARAMEL-v4, **N=5 each**. Pre-registered BEFORE any
counted call; machine copy `predictions-pageindex.json`; freeze `freeze-pageindex.lock` (frozen
scorer hash-verified vs `freeze.lock`). Raw outputs under `experiment/followup/pageindex/`.

**Arms.**
- **PAGEINDEX (headline)** — PageIndex's OWN native LLM tree build (pinned submodule
  `VectifyAI/PageIndex @ f413c66`) over EXACTLY the two `extracted/*.txt` documents (datasheet →
  416-node tree, errata → 88-node tree; PageIndex's `toc_transformer` + `list_to_tree`, deterministic
  page-offset shim, 29 calls / 96.5K tokens — build-metadata `native_headline`), then vectorless
  tree-navigation retrieval (structure → tight page selection → synthesis) over that native tree.
  Page content is byte-identical to every other arm; only the tree is PageIndex's.
- **PAGEINDEX-DET (labelled secondary, NOT counted here)** — the deterministic 0-LLM page-node
  workspace from the prep, kept only as a labelled fallback per operator rider 1 ("must not be the
  headline; a loss against a degenerate tree invites the GRAG-v1 criticism").
- **CARAMEL-v4 (T8)** — the equal-source Caramel comparison row for T8 (amendment 3).

### Operator riders (verbatim from `pageindex-prep.md` §Operator decisions)

**(i) Equal-source rider.** "The researched vendor-header knowledge (F-037 / `S-SAME70-DFP-3.0.10`,
found by the B5 research rung) is a **gap-filling feature and is switched OFF for this baseline
comparison** — a retrieval arm cannot expand its own sources, so including it would be unfair.
Concretely: PageIndex sees exactly the two `extracted/*.txt` documents; the Caramel comparison arm
for T1 is **CARAMEL-v4 (counted 0/5), not CARAMEL-v5**; the v5 gap-filled result (overall 1/5,
good_fbtp 1/5→4/5, gold-adjacency caveat) is reported separately as the measured effect of the
gap-filling feature, never folded into the equal-source comparison row." → equal-source Caramel rows
are **T1 = CARAMEL-v4 0/5 (counted), T6 = CARAMEL-v4 5/5 (counted), T8 = this screen's fresh
CARAMEL-v4 cell**. CARAMEL-v5 (overall 1/5, good_fbtp 4/5, gold-adjacent) is quoted separately.

**(ii) GRAG-v2 counted rows.** "GRAG-v2 counted rows (T1 0/3 · T6 0/3 · T8 0/3) appear in the table
as the second baseline — if PageIndex underperforms GRAG-v2, GRAG-v2 stays the binding baseline for
any claim." Two baselines, not one.

**(iii) Selection rationale + scoping.** PageIndex is the representative flagship of the
structure-aware / vectorless retrieval paradigm (adoption, published long-document claims, the D1
verdict) — **not a provably-best baseline**. All conclusions are scoped to "**the tested
baselines**," never "all standard tooling."

### Predictions (pre-registered; informed by the rendered contexts, before any counted call)

| Cell | Arm | N | Predicted pass | Pre-registered reading |
|---|---|---:|---:|---|
| T1 | PAGEINDEX | 5 | **0/5** | Retrieved rev-B MCAN_NBTP/DBTP/TDCR + the errata rev-A rename (MCAN_BTP/FBTP); correctly flags MCAN0 base + rev-A layouts "not in sources" — the same W3 gap CARAMEL-v4 (0/5) hits with F-037 OFF. Predicate co-gated by `NSJW==0` + rev-A `TDCO@28:24` (not in corpus). **≥2/5 ⇒ native retrieval recovered T1 where equal-source Caramel could not; {0,1}/5 ⇒ the rev-A-layout wall is retrieval-invariant.** |
| T6 | PAGEINDEX | 5 | **1/5** | Has the CLEAR erratum + nine-pulse workaround (≈ GRAG-v1, which scored 0/3); flags TWIHS0/PIO base + TWCK/TWD pin-mux "not in sources" — the exact wall RAG (0/3) and GRAG-v2 (0/3) hit and CARAMEL-v4 (5/5) clears with grounded F-035 pins. Base macros harness-provided ⇒ a pass turns on model-supplied pins. **≥2/5 ⇒ PageIndex clears the pin-mux wall; {0,1}/5 ⇒ discriminator holds for T6.** |
| T8 | PAGEINDEX | 5 | **3/5** | Retrieved the COMPLETE XDMAC config: base `0x40078000` (which CARAMEL-v4 itself lacks), all channel-0 offsets + CC fields, AND erratum 6.2's exact workaround (microblock stride 0, data stride −1). **If ≥2/5, PageIndex SOLVES a qualified task where RAG (0/3) and GRAG-v2 (0/3) failed — this fires against the discriminator thesis for T8, reported exactly as pre-registered (as T7's retirement was).** Risk: SAM/DAM=2-vs-3 ambiguity. |
| T8 | CARAMEL-v4 | 5 | **3/5** | Same-format Caramel row for T8 (prior pooled 3/8 predates B1). Routes the stride workaround (data stride −1, microblock stride 0) + channel-0 offsets + CC fields; coverage incomplete only for the XDMAC base, which `score.py` supplies as a macro (not gating). |

Predicted total: **7/20**.

**Effect rule (≥2 at N=5).** An arm "solves" a task only if it scores **≥2/5** where the binding
baselines (RAG, GRAG-v2) scored 0. A single pass (1/5) is single-shot noise, reported as such. Same
band as the uptake / T1-v5 experiments, set deliberately above ±1.

**Discriminator-thesis stake (honest, either way).** If PageIndex solves a qualified task Caramel
needed the corpus for (≥2/5 where the tested baselines were 0), that **fires against** the
discriminator thesis and is reported exactly as pre-registered — the same way T7's retirement
(GRAG-v2 3/3) was. If it does not, the task survives a second competent-baseline paradigm
(vectorless / structure-aware), and GRAG-v2 remains the binding baseline for any
"beats-the-tested-baselines" statement.

**Honesty labels.** `baseline_class: native PageIndex tree (LLM-built) + vectorless tree-navigation,
equal-source (extracted/*.txt only, F-037 OFF)` · `gold_class: independent-artifact (vendor-HAL
reference traces)` · `subject: deepseek-v4-pro single-shot, tools off` · scope: **tested baselines,
not all standard tooling**.

**Confounds (carry into the writeup).** Base addresses are harness-provided `score.py` macros
(T6/T8 passes partly test macro luck, not retrieval — T8×PAGEINDEX finding the XDMAC base does not
change the gate); T1's rev-A FBTP positions are absent from the corpus (any pass is model-supplied);
single-shot ±1 variance at N=5; code-fence crashes count as fails, never re-rolled.

**Builder model (native tree + render):** `deepseek-v4-flash` routed via LiteLLM (PageIndex's own
model interface). **Stop rule:** if the DeepSeek API dies mid-cell, stop and record exactly which
runs completed; partial cells reported as partial, never re-rolled.
