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

## GRAG-v2 re-screen — COULD NOT EXECUTE (documented)

The GraphRAG baseline was diagnosed (root cause: narrative entity taxonomy
`[organization,person,geo,event]` + narrative extraction few-shots applied to a hardware datasheet, so
registers/offsets/errata were never graph entities — full evidence in `infra/graphrag/DIAGNOSIS.md`)
and a repair was fully configured (`settings-v2.yaml` + `prompts-v2/extract_graph.txt`, hardware entity
taxonomy). The counted cold re-index **failed with `Insufficient Balance`** (DeepSeek account exhausted
by the 25 Phase-2 subject calls + two index attempts), which also blocks the 15 counted
`deepseek-v4-pro` re-screen cells. Per FOLLOWUP-RUNBOOK Phase 3 step 4 this is a documented tooling/
resource limitation: **the re-screen is skipped and the writeup carries "GRAG baseline could not be made
competitive within the follow-up budget; qualification rests on plain-RAG + bare arms."**
No `freeze-grag2.lock` and no `GRAG2.md` contexts were created (nothing to freeze).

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
- **GraphRAG chunking retuned mid-Phase-3** — first cold attempt used 800/300 (2126 chunks, ~5 h ETA at
  the measured ~15 flash calls/min) and was abandoned; the executed config reverted to v1 1200/100 with
  `max_gleanings: 0` to isolate the entity-taxonomy fix and fit the throughput window.
- **Runner allowed-arms extended beyond the Phase-0 minimal diff** — added `CARAMEL-v2` (T1 v2 packet
  routing) and `GRAG2` (planned re-screen) in addition to `CARAMEL`. Each committed separately.
- **`*.lock` pinned to LF** in `.gitattributes` (byte-pinning hygiene; lock files were not covered).
- **T1 is a fresh v2-packet retest**, scored against its own >=3/5 reading; it is not pooled with the
  first-run 0/3 (different packet).
