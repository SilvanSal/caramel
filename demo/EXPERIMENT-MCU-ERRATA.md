# MCU-errata benchmark — candidate hunt results & design constraints

_2026-07-04 · operator decisions: flagship domain = hardware register-config with errata;
qualification gate = task must defeat BOTH plain RAG and Graph-RAG (pre-registered, per task).
Rationale + related roadmap notes: `specs/knowledge-core/gap-filling.md` §Benchmark
qualification gate. Status: candidates hunted and verified below; baseline infra NOT built yet._

## Why this domain (recap)

What defeats chunk+query is relations between facts, not corpus size: **overrides** (errata
corrects manual — retrieval returns the confident wrong version), **precedence**, **ordered
composition** (clock tree → prescaler → peripheral), **temporal validity** (silicon revision).
MCU documentation has all four, is public, and is graded mechanically.

## Candidate shortlist (verified 2026-07-04)

### 1. Microchip SAM E70/S70/V70/V71 — PRIMARY

- **Errata:** DS80000767J, 42 pages, ~49 documented workarounds across ~25 modules — MCAN
  (11 items incl. register-access sequence constraints), USBHS (host low-speed broken, DMA
  endpoint 7 missing, detach-fail), TWIHS "I2C Hold Timing Incompatibility", PMC "Wait Mode
  Exit Fail from Flash", XDMAC request overflow, SUPC watchdog reset, TCM access constraints.
  Many workarounds are exactly init-code/register-sequence changes — the observable kind.
  https://ww1.microchip.com/downloads/en/DeviceDoc/SAM-E70-S70-V70-V71-Family-Errata-DS80000767J.pdf
- **Manual:** SAM E70/S70/V70/V71 datasheet is ~2000 pages; plus board schematic (SAM E70
  Xplained) — big + heterogeneous.
- **Emulator gold:** SAM E70 Xplained is a Renode-supported board (official list). Renode can
  execute subject init code and expose register-write traces / peripheral state.
- **Independent gold option:** vendor HAL (ASF/Harmony) implements the errata workarounds —
  its behavior under the same scenario in Renode is an independent reference artifact
  (SciCode-h5 pattern, no oracle authored by us).
- **Contamination:** moderate vendor prominence, but per-erratum detail unlikely memorized —
  measured by the bare-task probe arm, never assumed.

### 2. Renesas RA6M5 / RA8M1 — SECOND

- Renode-supported (`renesas-ck_ra6m5`, `renesas-ek_ra2e1`, `renesas-ek_ra8m1`). Hardware
  manuals are huge; Renesas publishes silicon errata as "Technical Update" documents (the
  RA6M5 Group Handbook indexes them). RA8M1 (Cortex-M85, 2024) = very low training presence.
- **To verify before use:** richness of the MCU-silicon Technical Updates (the easily found
  "errata" PDFs are for the eval *boards*, not the silicon) and Renode peripheral coverage
  depth for the affected modules.

### 3. GD32VF103 (GigaDevice, RISC-V) — DEMOTED, noted for later

- No official Renode platform (checked: not in the supported-boards list; community SVD only).
- Worth remembering anyway: GD32 parts are near-clones of STM32 — the model's abundant STM32
  training knowledge is *almost right*, a natural near-miss trap. Usable later if we score by
  register-write trace without full-board emulation. GigaDevice errata sheets checked so far
  are thin (GD32L233: 2 items) — would need a richer series.

Construction contracts (override-rich hard variant only) remain the business-facing second
target — unchanged, blocked on documents.

## Design constraints discovered in the hunt

1. **Emulator-observability constraint:** Renode does not model analog effects. Gold tasks
   must be chosen so the workaround manifests in register writes / sequences / behavioral
   output (timing config, access-sequence constraints, mode restrictions) — not in analog
   behavior (noise, drive strength). The SAME70 MCAN/TWIHS/PMC errata largely satisfy this;
   AFEC noise items do not.
2. **Gold independence:** prefer the vendor-HAL-behavior-in-Renode reference over any
   expert-authored checklist; if a checklist is unavoidable, label oracle-informed as in
   gaalas_21_v3.
3. **Baseline infra must exist before probes count** (operator, 2026-07-04): (a) plain-RAG
   arm — standard chunking + hybrid retrieval (BM25 + embeddings) over the same frozen docs,
   top-k into the same single-shot attested subject; (b) Graph-RAG arm — standard open
   tooling (e.g. Microsoft GraphRAG), indexed with the same build model (BYOK, experiment
   layer, pinned versions per tech-stack rules). A task qualifies for the corpus only if both
   baseline arms fail it; tasks either baseline solves demote to control rows.

## Next steps (in order)

1. Pull the SAME70 datasheet + errata + Xplained schematic; freeze as the raw corpus.
2. Verify Renode peripheral coverage for the shortlisted errata (MCAN, TWIHS, PMC, USBHS).
3. Build the two baseline arms (subject runner already generic: single-shot attested API).
4. Author 5–10 candidate tasks around init-code-visible errata; pre-register; run the
   qualification screen (bare probe + RAG + Graph-RAG); keep only tasks both baselines fail.
5. Then and only then: knowledge extraction → findings → bindings → the counted Caramel arms.
