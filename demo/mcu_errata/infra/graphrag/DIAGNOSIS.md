# GraphRAG (GRAG) baseline diagnosis — why 0/24, and the repair

_2026-07-05, follow-up Phase 3. Written after opening the frozen `arm-contexts/*/GRAG.md`
contexts and `infra/graphrag/`. The GRAG arm scored 0/24 in qualification, and on T3 it made
the subject worse than no context at all (BARE passed T3 3/3; GRAG 0/3)._

## Symptom census (evidence from the frozen contexts)

**1. GraphRAG injects confident, fabricated errata redirections (worse-than-bare on T3).**
`arm-contexts/T3/GRAG.md` tells the subject:

> "The errata item **RSTC Watchdog Reset 23.1** ("Infinite Watchdog Reset loop") affects both
> revisions ... Therefore the **Reinforced Safety Watchdog Timer (RSWDT)** must be used in place
> of the standard watchdog" [Data: Entities (838); Relationships (1394)].

T3 only asks to configure the standard WDT + RSTC for a system reset (which BARE does correctly,
3/3). GraphRAG's graph/community-report synthesis fabricated an erratum and redirected the subject
to a different peripheral (`RSWDT` at a fabricated base `0x400E1860`), guaranteeing predicate
failure. This is the single clearest data point: the synthesis layer *adds* domain error.

**2. Register-layout facts are not retrieved; the model fabricates them.**
`arm-contexts/T1/GRAG.md`:

> "Because the complete register map and exact register offsets are **not provided** in the given
> data tables, the following implementation adopts **standard Bosch M_CAN offsets** ..."

and then emits wrong values: `MCAN0_BASE 0x40034000` (correct is `0x40030000`, datasheet p51),
`MCAN_FBTP (0x010C)` (correct data-register offset is `0x0C`), `MCAN_CCCR (0x0008)` (correct
`0x18`). The MCAN_DBTP/NBTP bit-field tables *are* in the corpus (datasheet pages 1462/1468) but
were never retrieved, so the model filled the gap with hallucinated Bosch layouts.

**3. Table-heavy sections retrieve as "not found" (flat refusal).**
`arm-contexts/T8/GRAG.md`:

> "the supplied tables do **not** contain concrete register names, offsets, bit fields, or base
> addresses for the XDMAC block ... To proceed, please supply the XDMAC register summary ..."

The XDMAC register section exists in the corpus; local search could not surface it, so GRAG
returned a non-answer.

**4. Global search is degenerate; even the "sane" local answer carries a wrong workaround.**
`STEP4-RUN-NOTES.md` records global search "could not answer" at all levels, and the local sanity
query concluded TDCR "does not exist on revision A, so TDC must not be configured" — but the errata
says TDCO simply *moves into MCAN_FBTP*; TDC is still configured. The retrieved summary inverted the
workaround.

## Root cause

**Primary: the knowledge graph was built with a narrative entity taxonomy on a hardware datasheet.**
`settings.yaml` line 83:

```yaml
extract_graph:
  entity_types: [organization, person, geo, event]
```

and `prompts/extract_graph.txt` ships GraphRAG's default few-shot examples — hostage swaps, an IPO,
a central bank. Entity extraction was therefore steered to find organizations/persons/geo/events and
never made **registers, bit fields, offsets, base addresses, errata items, silicon revisions, or
workarounds** first-class entities. The graph and its community reports are built over the wrong
nodes, so local search retrieves peripheral/errata *prose* but not the *register-layout facts*, and
the completion step hallucinates to fill the gap (symptoms 2, 3). The community-report layer then
generalizes those thin/foreign entities into confident but wrong claims (symptom 1).

**Secondary: table-hostile chunking.** `chunking: {size: 1200, overlap: 100}` splits a register's
bit table from its per-field "Bits x:y" descriptions, so even a correctly-typed extractor would
often see half a register. Register-summary tables and their descriptions need to co-occur in a chunk.

**Tertiary: query/response framing.** The saved contexts were produced by asking GraphRAG for an
"implementation context with register names and ordering" — i.e., to *write the code*. When retrieval
is thin this framing invites fabrication rather than an honest "not in sources". A fact-retrieval
framing that forbids fabrication is safer and is the competent-practitioner choice.

## Repair (GRAG-v2) — settings pinned here

Applied in a **new** workspace so the frozen `output/`, `settings.yaml`, and `prompts/` stay
byte-identical (freeze.lock preserved). New files: `settings-v2.yaml`, `prompts-v2/extract_graph.txt`,
index written to `output-v2/`, cache to `cache-v2/`.

| Setting | Frozen (v1) | GRAG-v2 | Rationale |
|---|---|---|---|
| `extract_graph.entity_types` | `[organization, person, geo, event]` | `[peripheral, register, bit_field, memory_address, errata_item, silicon_revision, workaround, clock_signal]` | Make register-layout facts first-class graph nodes. |
| `extract_graph.prompt` | narrative few-shots | `prompts-v2/extract_graph.txt` with register/errata few-shots | Stop biasing extraction toward narrative entities. |
| `extract_graph.max_gleanings` | 1 | 0 | Throughput (see note below); one hardware-typed pass is adequate. |
| `chunking.size` / `overlap` | 1200 / 100 | **1200 / 100 (kept)** | See throughput note — larger chunk counts are infeasible cold; isolating the entity-taxonomy fix as the single repair variable is also cleaner. |
| query framing | "write the implementation context" | fact-retrieval query, "report only what the sources state; say 'not in sources' rather than guess" | Remove the fabrication incentive; competent-practitioner local search. |
| completion / embedding / query method | deepseek-v4-flash + deepseek-chat, local MiniLM, `local` | unchanged | Preserve comparability of the retrieval stack; only fix what the diagnosis supports. |

Counted subject stays `deepseek-v4-pro`; indexing uses the flash tier (allowed). The subject bundle
shape is unchanged (`SUBJECT-PROMPT.md + tasks/Tn.md + arm-contexts/Tn/GRAG2.md`).

**Throughput constraint (documented, honest).** The v1 run notes report a 804 s index, but the same
notes record "Cache hit rate 0.999558 on the successful replay" — i.e. that fast run was a *cached
replay*, not a cold index. A cold GRAG-v2 index over the full corpus was measured at **~15
DeepSeek-flash calls/min** (the flash tier throttles), so an 800/300-chunked index (2126 chunks) had a
measured ETA of ~5 hours and was abandoned. To keep the repair inside the hands-off window I therefore
(a) kept v1 chunking (1200/100, ~760 chunks) so the *only* substantive changes from v1 are the
entity taxonomy and extraction prompt, and (b) set `max_gleanings: 0`. This makes GRAG-v2 a clean
single-lever test of the primary root cause. If even this cold index cannot complete, that is itself a
documented tooling limitation and the report carries the could-not-repair verdict per the runbook.

## Repair outcome — could NOT be executed (documented resource limitation)

The repair was **diagnosed and fully configured** (this document + `settings-v2.yaml` +
`prompts-v2/extract_graph.txt`), but the counted GRAG-v2 re-index **could not be completed**, and the
15-cell re-screen therefore could not run. Evidence and sequence:

1. **First cold index attempt (800/300 chunking, 2126 chunks).** Ran cleanly but the DeepSeek flash
   tier throttled cold extraction to ~15 calls/min (measured), giving a ~5-hour ETA. Confirmed that
   the v1 "804 s" figure was a **cache replay** (v1 notes: "Cache hit rate 0.999558 on the successful
   replay"), not a true cold index. Aborted and retuned.
2. **Second cold index attempt (1200/100 chunking = v1, `max_gleanings: 0`, ~967 chunks).** Ran at a
   healthy ~14 chunks/min through `create_base_text_units` and into `extract_graph`, then aborted with:

   ```text
   Pipeline error: litellm.BadRequestError: OpenAIException - Insufficient Balance
   ```

   The DeepSeek account balance was exhausted mid-extraction (consumed by the 25 counted Phase-2
   subject calls plus the two index attempts). `output-v2/` contained only `documents.parquet` +
   `text_units.parquet` — no `entities.parquet`, `relationships.parquet`, or `community_reports` — so
   the index is non-functional and was removed. The same exhausted balance blocks the 15 counted
   GRAG-v2 subject calls (they use the same DeepSeek account for `deepseek-v4-pro`).

**Verdict (per FOLLOWUP-RUNBOOK Phase 3 step 4): could-not-execute within the hands-off budget.**
This is a documented tooling/resource limitation (DeepSeek balance exhausted; no way to top up while
the operator is away), not a claim that GraphRAG is un-repairable in principle — the diagnosis
(narrative entity taxonomy) is well-evidenced and the fix is configured and ready to run once balance
is restored. Per the runbook, the re-screen is **skipped** and the report carries: *"GRAG baseline
could not be made competitive within the follow-up budget (repair diagnosed and configured but the
counted re-index/re-screen was blocked by an exhausted DeepSeek balance); qualification rests on the
plain-RAG + bare arms."* Re-index cycles consumed: ~2 (one abandoned for throughput, one balance-killed)
— at the runbook's ceiling.

**To resume when balance is restored:** start `local_embedding_server.py`, export `DEEPSEEK_API_KEY`,
`graphrag index` against a root using `settings-v2.yaml` (writing to `output-v2/`), then run
`queries-v2/` fact-retrieval queries to emit `arm-contexts/T<i>/GRAG2.md`, freeze `freeze-grag2.lock`,
and run the 15 pre-registered cells.

## RESOLVED 2026-07-05 — re-screen executed; diagnosis validated

Balance was restored and the resume path above was executed (index: operator GPT-5.5 window; frozen
queries + T1 context: Opus D-agent; T5–T8 contexts + counted cells + scoring: Claude Fable). The
repaired index is non-degenerate: **16,507 entities, all hardware-typed** (BIT_FIELD 13,212, REGISTER
2,220, ERRATA_ITEM 236, SILICON_REVISION 68, MEMORY_ADDRESS 124, WORKAROUND 35). Counted result
(15 cells, frozen scorer, canary clean): **T1 0/3 · T5 2/3 · T6 0/3 · T7 3/3 · T8 0/3** — the
pre-registered stake fired on T5 (weakened) and T7 (retired). Full analysis:
`experiment/results-followup.md` §GRAG-v2 and `REPORT.md` §2.4.

Diagnosis verdict: **confirmed.** The v1 0/24 (incl. worse-than-bare T3) was the narrative entity
taxonomy + fabrication-inviting framing, not GraphRAG-in-principle. With hardware entities and
fact-retrieval framing, GraphRAG retrieves real layout facts (and honestly reports "not in sources",
e.g. the MCAN0 base address) — competitive on retrievable-fact tasks (T5, T7), still 0/3 on
relation-bound tasks (T1 rename+layout, T6 procedure, T8 workaround application).

**Moratorium note (current-decisions §0b.7):** this index is query-only; never re-index. Cost record:
~93 min continuous flash extraction for 2 documents (`output-v2/stats.json`), recurring per config
change — the structural reason GraphRAG is retired as a baseline arm in future screens.
