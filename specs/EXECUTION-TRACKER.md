# EXECUTION TRACKER — all open work, cross-window

_Single source of truth for what is open/in-progress/done across parallel agent windows.
**Any agent starting or finishing an item updates this file (status + owner + date) and
commits it.** Detail lives in the linked canonical docs; this file is status only.
Created 2026-07-05 at operator request._

Legend: `[ ]` open · `[~]` in progress · `[x]` done · `[B]` blocked · owner = session/agent last holding it.

## A. mcu_errata — GRAG-v2 re-screen tail (canonical: FOLLOWUP-RUNBOOK Phase 3 + experiment/README.md §GRAG-v2)

Cold index DONE (output-v2/, 16.5k hardware-typed entities). GraphRAG moratorium in force
(current-decisions §0b.7): query-only, NEVER re-index.

**§A COMPLETE 2026-07-05 (Claude Fable session).** Result: T1 0/3 · T5 **2/3** · T6 0/3 · T7 **3/3** ·
T8 0/3 → stake fired: **T7 retired as discriminator, T5 weakened (Caramel 8/8 vs 2/3 reliability
edge)**; T1/T6/T8 stay qualified. Diagnosis validated. See REPORT.md §2.4.

- [x] A1 — 5 fact-retrieval queries authored + saved — Opus D-agent, 07-05
- [x] A2 — 5 contexts rendered (T1 Opus; T5–T8 Fable from frozen queries) — 07-05
- [x] A3 — v2 index + queries + contexts committed (`c742ec6`) — 07-05
- [x] A4 — freeze-grag2.lock committed BEFORE counted calls (`c742ec6`) — 07-05
- [x] A5 — 15 counted cells ran, zero failures/partials — 07-05
- [x] A6 — frozen-scorer hash-verify OK; canary clean — 07-05
- [x] A7 — results-followup.* + REPORT.md §2.4 + DIAGNOSIS.md updated — 07-05

## B. mcu_errata + core — D-phase brief (W0–W4; canonical: **demo/mcu_errata/DPHASE-RUNBOOK.md**)

**UNBLOCKED (A complete).** Hand `demo/mcu_errata/DPHASE-RUNBOOK.md` to any capable agent in any
window. Note for W4 predictions: T7 is retired (GRAG-v2 3/3) — the D-phase T7 retest still runs but
its reading is now about the assumed-pin fix, not discrimination.

- [x] W0 — gaploop `stalled` termination reason (operator-approved; core-only) — Opus D-agent, 07-05 (195 tests green)
- [x] W1a — `scope:` retrofit of original 28 SAME70 findings (additive, source-grounded) — Opus D-agent, 07-05
- [x] W1b — independent verification (S07) of F-same70-029..034 (support ×6, log committed) — Opus D-agent, 07-05
- [x] W1c — T1 CARAMEL-v3 via committed demo renderer (infra/render_packet.py, S06 table format ported) — Opus D-agent, 07-05
- [x] W1d — `caramel report` live-slice exhibit DELIVERED via B-post B4 (reports/T1-report.md over the
  B2-migrated corpus); honest gaps recorded. Was deferred post-W4; closed 07-05 — Opus

**W1/W2/W4 BLOCKER (Opus D-agent, 07-05):** the live mcu_errata corpus does NOT load under the
current core `caramel` CLI. 21/34 findings fail the core `Finding` schema: `claim_role: override`
(×9, not in core enum {generative,invariant,constraint,procedure}), `claim_role: procedure` with
no `steps[]` (×11, core requires steps), and free-text `contradiction_scan:` values (×8, core enum
= {none_found,draft,confirmed}). `caramel route/packet/report` all raise ValidationError. The
committed CARAMEL/CARAMEL-v2 packets were rendered by a **bespoke/hand** demo renderer (no script
in repo produces the `# CARAMEL Context` / `## Bound Claims` format; the v2 commit `1cf04db` added
only the .md). So W1c "re-render under the S06 renderer" and W1d "caramel report (S08)" rest on a
false premise — the core S06/S08 renderers cannot read this corpus. W0 is done & committed regardless.

**RESOLUTION (operator via Fable session, 07-05): Option 3 now, migration after W4.**
1. **No core-schema relaxation** (option 2 rejected — core invariants do not bend to a pre-core
   demo corpus) and **no corpus reshaping before the counted W4 retest** (option 1 deferred —
   semantic migration mid-experiment confounds the pre-registered readings).
2. **W1c (unblocked):** write a small committed demo renderer script (demo layer, e.g.
   demo/mcu_errata/infra/render_packet.py) that reproduces the CARAMEL-v2 packet format AND ports
   the S06 field-table format for register-layout claims (S06's snapshot tests are the format
   spec). Render CARAMEL-v3 with it. Label packets honestly: "demo renderer, S06 table format" —
   the W4 uptake hypothesis is about the format, not the code path.
3. **W1a (unblocked):** `scope:` retrofit is ADDITIVE frontmatter only (no claim-text changes, no
   role/enum changes); the demo tooling doesn't parse it and the core doesn't load this corpus yet,
   so it cannot confound W4.
4. **W1d (rescoped):** `caramel report` live-corpus exhibit is DEFERRED to the post-W4 migration;
   the S08 fixture-corpus golden (already green in P5) stands in. Note the deferral in the REPORT
   open items.
5. **NEW ITEM B-post (after W4 banks):** migrate the mcu_errata corpus to the core Finding schema
   as its own reviewed work item (override→supersedes/scope edges, procedures get steps[] or
   re-role, contradiction_scan→enum+note), making it the first fully core-readable corpus; then
   render the live `caramel report` exhibit. Also record for FINDINGS-SPEC v0.3: does the core
   need an `override` claim_role, or is override purely edge semantics (supersedes + scope)? The
   errata corpus is the motivating case — decide there, not mid-experiment.
- [x] W2 — D1: pin-mux extraction (F-035 TWD0/TWCK0=PA3/PA4 PerA; F-036 PCK1=PA17/PA21 PerB) + T6/T7 re-bind + CARAMEL-v3 packets. PIO/PMC base addrs left as HONEST GAPS (memory-map extraction column-scramble; not invented). — Opus D-agent, 07-05
- [x] W3 — D2: research rung for rev-A MCAN_FBTP layout → honest NOT_FOUND in serious sources (Bosch official uses renamed DBTP+TDCR; FBTP layout only on ≤reputable_secondary mirrors, not quotable). Escalated to ask_expert. Rejected-log + raw snapshots under experiment/followup/research-fbtp/. — Opus D-agent, 07-05
- [x] W4 — 15 counted calls ran (0 API failures, canary clean). Predicted 11/15, **actual 6/15**:
  T1 **0/5** (regressed from v2 2/5 — S06 reset-value worked-packing anchored NSJW=3 vs gold NSJW=0),
  T6 **4/5** (pin-mux grounding win, prediction hit), T7 **2/5** (retired discriminator). Results in
  results-followup.* + REPORT §2.5/§4. freeze-dphase.lock sha256 b048f380. — Opus D-agent, 07-05

**§B D-PHASE COMPLETE (Opus D-agent, 07-05).** W0–W4 done (W1d deferred to B-post). Honest headline:
the one corpus-grounding win (T6 pin-mux 4/5) landed; the S06 worked-packing format REGRESSED T1
(reset-value anchoring) — a real negative result now driving the B-post format fix. Do NOT push
(operator reviews).

- [x] B-post — B1–B4 DONE (Opus, 07-05); B5 research half FOUND (07-06) + **retest half EXECUTED
  07-06 (T1 × CARAMEL-v5 = 1/5; good_fbtp 1/5→4/5; intervention (b) NO on overall, real effect on
  the grounded axis — see the B5 detail below and REPORT §2.7)**; **reviewed, merged to master
  (`8620b37`), and pushed by Fable session 07-05** (198/198 green pre- and post-merge).
  Canonical brief: **demo/mcu_errata/BPOST-RUNBOOK.md**. Corpus schema-load 15/36→36/36.
  - [x] B1 — S06 worked-packing fix + regression test (slice P5-S09). `render_layout_lines` renders
    the worked example only from task-target values, omits it when none, never packs reset — T1 0/5
    root cause. Ported to demo renderer. Tests 195→198 green; reviews PASS. — Opus, 07-05
  - [x] B2 — corpus→core migration. Schema-load 15/36 → **36/36** (override×9 re-roled, procedure×11
    given steps[] or re-roled, contradiction_scan×10 → none_found enum). Semantic-preserving (claims/
    cites/hashes byte-identical); census + review in results-followup §Census + experiment/B2-migration-
    review.md. HONEST GAP: `caramel validate`/CLI route still flag `dirty` — `knowledge/sources/` never
    committed, so excerpt hashes can't resolve (evidence provisioning, not schema; unfixable w/o sources). — Opus, 07-05
  - [x] B3 — FINDINGS-SPEC v0.3 draft written: current-decisions §10 (PROPOSED). Recommendation: do
    NOT add `override` claim_role (all 9 migrated to role+scope, 0 supersedes edges needed); the one
    real gap is a first-class finding→source `supersedes_source` edge (033/034's block is inert today).
    Core enum unchanged. Operator ratifies. — Opus, 07-05
  - [x] B4 — live `caramel report` T1 exhibit committed → demo/mcu_errata/knowledge/reports/T1-report.md
    (+ T1-core.md core manifest, T1-report-notes.md). Also closes W1d. Report RUNS (core-readable) and
    withholds all 34 findings honestly (missing sources). Recorded 3 S08 renderer gaps (supersedes_source
    not rendered [B3 case]; verification records not rendered; coverage_note/FBTP-history not rendered) +
    1 sources data gap. Not faked. — Opus, 07-05
  - [x] B5 (research half) — **FOUND, 2026-07-06 (research pass, this session).** Vendor-primary
    research authorized by operator 07-06 (RUNBOOK §B5); the counted retest half stays
    OPERATOR-GATED and was NOT run (no subject-API calls made). Verdict: the rev-A `MCAN_FBTP`
    (offset 0x0C) bit-field layout (`FSJW`:0-1, `FTSEG2`:4-6, `FTSEG1`:8-11, `FBRP`:16-20,
    `TDC`:23, `TDCO`:24-28) is quotable from Microchip's own CMSIS pack
    `Microchip.SAME70_DFP` v3.0.10, fetched directly from `packs.download.microchip.com`
    (`same70a/include/component/mcan.h`) — a first-party download, stronger than the
    GitHub-hosted Harmony/ASF sources the runbook also authorized. The local `asf3-sam-mirror`
    (`github.com/avrxml/asf`) has the identical layout verbatim but is confirmed a community
    mirror, not an official Microchip/Atmel org — capped at `reputable_secondary`, same rule W3
    already applied. **MANDATORY gold-adjacency caveat carried forward** (source shares vendor
    lineage with the reference traces). Full writeup, raw vendor files + sha256, and rejected-
    source log: `experiment/followup/research-fbtp/vendor-primary/REPORT.md`. This unblocks but
    does not itself run — B5(b) "newly grounded FBTP claim" retest still needs operator
    authorization + fresh pre-registration/freeze-t1v4.lock, per RUNBOOK §B5. **B5(a) "S06 fix
    alone" was already ANSWERED by the Uptake experiment (§D5, arm V4 = CARAMEL-v4): T1 0/5 — the
    B1 fix alone does NOT recover T1 (2026-07-06).** So the reset-anchoring was a real defect but
    not T1's binding constraint; T1 is knowledge-bound, and this research pass supplies the
    grounding the retest would need.
  - [x] **B5 (retest half) — EXECUTED 2026-07-06 (Opus, this session; branch `slice/t1-v5-retest`,
    NOT pushed — Fable session reviews).** Operator-authorized counted T1 retest of intervention
    **(b)** (newly grounded FBTP claim). Materialized **F-same70-037** (rev-A `MCAN_FBTP` layout:
    FSJW 1:0, FTSEG2 6:4, FTSEG1 11:8, FBRP 20:16, TDC 23, TDCO 28:24) from CMSIS pack 3.0.10 as
    source `S-SAME70-DFP-3.0.10` (S05, `primary_vendor`, **gold-adjacent**, `human_checked: false`,
    `independent: false`); `caramel validate` PASS, evidence-floor **0/37**. Re-bound to the bespoke
    T1 manifest; rendered **CARAMEL-v5** (FBTP claim now an S06 field table; no worked-packing —
    layout grounded, concrete values not). Pre-registered `predictions-t1v5.json` + README §T1-v5
    (≥2 rule at N=5); added CARAMEL-v5 to `ALLOWED_ARMS` (separate commit); froze `freeze-t1v5.lock`
    (62 files); frozen scorer/predicates/harness hash-verified vs `freeze.lock`. **Counted N=5
    (`deepseek-v4-pro`): T1 × CARAMEL-v5 = 1/5.** Per the ≥2 rule, +1 vs v4's 0/5 = within noise →
    **intervention (b) = NO on the overall predicate** (binding residual is the strict `NSJW==0`
    nominal-timing computation, which F-037 does not touch). BUT the axis F-037 grounds moved for
    real: **`good_fbtp` 1/5 → 4/5** (+3, above the bar), `good_btp` 1/5, wrote-TDCR 0/5, canary
    clean — grounding the FBTP field positions fixed the FBTP-packing axis while the overall stays
    gated by a different register's computation (clean knowledge-gap vs computation-gap split).
    **Gold-adjacency disclosed everywhere** the result is stated (source shares vendor lineage with
    the gold; the `good_fbtp` gain is not fully independent). Deviations: one disclosed accidental
    "probe" call (identical frozen bundle, scored fail, NOT folded into the N=5); r5's first call was
    tool-timeout-interrupted before any result and re-invoked to completion (not a re-roll).
    Writeups: `experiment/results-followup.md` §T1-v5, `REPORT.md` §2.7. (Lock named `freeze-t1v5.lock`,
    not the anticipated `-t1v4-`: v4 was the uptake *delivery* arm, this FBTP-grounded arm is v5. The
    core `T1-core.md`/`T1-report.md` audit exhibit was deliberately NOT re-bound — P5-S10-adjacent;
    F-037's `supersedes_source` edge is inert until then.)
- [x] B-src — DONE (Opus, 07-06; branch `slice/B-src-source-provisioning`, NOT pushed — operator
  reviews). Authored `demo/mcu_errata/knowledge/sources/S-DS60001527.md` (datasheet) +
  `S-DS80000767J.md` (errata) with 24 S05 passage blocks (verbatim from `extracted/`); migrated all
  41 `supported_by` cites to the two source ids and rehashed over the authored passages (frozen
  hashes were not `extracted/` preimages — replaced; one, p1431, recomputed byte-identical, proving
  the method faithful). Evidence-floor dirty **36/36 → 3/36**. T1 `route` now routes the applies
  findings; `report` renders **11 bound claims** with primary_vendor evidence (was: withheld all 34)
  — **gap 1 CLOSED**. Evidence-floor dirty **0/36**. Census: `experiment/B-src-census.md`. 202/202
  tests green; no `src/` changes.
  - **3 locator errors FOUND then CORRECTED (operator-approved 07-06):** F-015 (p338-p339→**p326**,
    §32.5.2), F-016 (p338-p339→**p327**, §32.5.4), F-021 (p40-p41→**p21-p23**, Signal Description
    List) — cited page didn't contain the evidence; corrected to the page that does, passages
    authored + rehashed. All `adjacent` in T1 (moved Withheld→Adjacent; exhibit unchanged).
  - **Unblocks P5-S10** (supersedes_source + verification + coverage_note rendering): the 3 S08
    renderer gaps re-confirmed to still reproduce against the now claim-bearing T1 report — testable.
    `supersedes_source` targets (p1462/p1468) now exist as passages, so the ratified §10 edge is
    resolvable once schematized (its ids still point at old cite-ids — P5-S10 migrates them).

## OPERATOR DECISION QUEUE (needs Silvan; everything else is dispatchable)

_All three resolved by operator 2026-07-06 (Fable session):_
1. ~~Ratify §10~~ — **RATIFIED**: no `override` claim_role; `supersedes_source` becomes a
   first-class rendered edge (candidate slice P5-S10). current-decisions §10 updated.
2. ~~BPOST B5 authorization~~ — **AUTHORIZED**: vendor-primary FBTP research pass (Microchip
   CMSIS/ASF/Harmony headers, gold-adjacency caveat mandatory); counted T1 retest only if a
   quotable vendor-primary source is found.
3. ~~D1 research agent dispatch~~ — **AUTHORIZED** (token budget OK); prompt prepared 07-06,
   operator runs it in a separate window.

_New (B-src, 2026-07-06):_
4. ~~B-src locator corrections (3 findings)~~ — **APPROVED + DONE (operator, 07-06).**
   F-015/F-016/F-021 locators corrected to p326 / p327 / p21-p23, passages authored + rehashed;
   evidence-floor dirty now **0/36**. See `experiment/B-src-census.md` §1.

_New (ship mode, 2026-07-07):_
5. **ACC pilot framing (independent-with-partner vs thesis/IDP)** — deliberately OPEN until after
   the first chair conversation. The F1 one-pager must carry everything needed to decide either
   way on the spot (esp. TUM IP implications of thesis framing — thesis can encumber the code;
   independent framing keeps Caramel as operator IP with the chair as pilot partner).

## C. Core hygiene

- [~] C1 — ruff/mypy dev tooling + lint P5 code (separate worktree session, task chip started 07-05)
- [ ] C2 — merge C1's worktree branch back to master when done
- [x] C3 — P5-S10 ratified `supersedes_source` edge + S08 report renderer gaps
  (source overrides, verification, coverage/coverage_note) — Codex, 07-06

## D. Competitive positioning (canonical: current-decisions §0b.7–8)

- [x] D1 — **COMPLETE 2026-07-06 (Claude Sonnet 5 session).** Rewrote
  `specs/strategy/competitor-landscape.md` to the brief's structure (per-tool verdict columns a–e,
  threat assessment, ranked closest-three, who-would-pay section); supersedes the 2026-06-16 moat-
  framing version (kept in git history). Headline: nothing found combines all five verdict axes.
  Closest three: **PaperQA2+ContraCrow** (verification+contradiction, but human-QA not codegen,
  not persisted) · **Tessl** (durable gated artifact, but gates quality/security not evidence) ·
  **Code Metal/AUI class** (mechanical gate at gen-time, but closed-world oracle not open-world
  source verification). SVD+errata coupling niche: honest nothing-found. Industrial-buyer
  hypothesis: certification-evidence hook is plausible but unvalidated against a named buyer —
  Jama/Polarion/BTC/Parasoft hold the adjacent budget line, none touch codegen. **Arctory verdict:
  unrelated-adjacent, not a competitor** — public evidence shows manufacturing *ops/business* app
  generation (UI/DB/workflow/ERP-MES integration), not PLC/machine-control code as the brief's
  framing implied; no verification layer found; candidate future customer/partner if their scope
  hits domain-consequential logic. Team/funding not publicly found (evidence gap, flagged).
  Committed `specs/strategy/competitor-landscape.md` + this tracker update together (not pushed).
- [x] D2 — **PREP DONE 2026-07-06 (Codex, branch `slice/D2-pageindex-baseline`, not pushed).**
  PageIndex installed only in the mcu_errata experiment layer as a pinned submodule
  (`VectifyAI/PageIndex` @ `f413c66fee0bfbb7291c389333f9cc1adac68d57`, MIT); deterministic
  PageIndex-compatible workspace built over exactly the two `extracted/*.txt` files. Tree-build cost:
  **0 LLM calls / 0 tokens**; the 3.4 MB datasheet was not sent to a model. SAMPLE contexts rendered
  for qualified tasks T1/T6/T8 from frozen GRAG-v2 queries using operator-configured
  `DEEPSEEK_API_KEY` + `deepseek-v4-flash` (3 sample calls, 67,300 total tokens), labelled SAMPLE and
  not counted. Design note: `demo/mcu_errata/experiment/pageindex-prep.md`; infra:
  `demo/mcu_errata/infra/pageindex_baseline.py` + `infra/pageindex/`.
  **OPERATOR DECISIONS (07-06, Fable session): counted screen AUTHORIZED with two riders.**
  1. **Native tree build APPROVED** — run PageIndex's own LLM tree build (operator-configured key,
     record cost) before counting; the deterministic page-node workspace stays as a fallback/
     secondary arm, never the headline baseline (avoids the GRAG-v1 degenerate-baseline attack).
  2. **Equal-source rule pre-registered:** the researched DFP header (F-037 /
     `S-SAME70-DFP-3.0.10`) is a **gap-filling feature, switched OFF for the baseline
     comparison** — it would be unfair to a retrieval arm that cannot expand its sources. The
     Caramel comparison arm for T1 is **CARAMEL-v4 (0/5), NOT v5**; the v5 result (overall 1/5,
     good_fbtp 4/5) is quoted separately, as the gap-filling feature's own measured effect.
     PageIndex sees exactly the two `extracted/*.txt` docs.
  3. **Amendments (operator, 07-06):** +5 counted CARAMEL-v4 T8 calls for format symmetry
     (**20 counted total**); GRAG-v2 counted rows included in the comparison table (two baselines);
     PageIndex selection rationale + "tested baselines, not all tooling" scoping pre-registered.
     Full riders verbatim in `pageindex-prep.md` §Operator decisions.
  **COUNTED SCREEN EXECUTED 2026-07-06 (branch `slice/d2-pageindex-counted`, NOT pushed — Fable
  reviews).** **→ MERGED TO MASTER 2026-07-07 (merge commit `d326383`).** Native tree built (PageIndex's own `toc_transformer`+`list_to_tree`, pinned submodule):
  datasheet → **416-node** tree, errata → **88-node** tree, 29 calls / 96.5K tokens (`deepseek-v4-flash`),
  submodule UNMODIFIED (2 runtime compat shims recorded). 20 counted `deepseek-v4-pro` calls, canary
  clean 20/20, frozen scorer hash-verified vs `freeze.lock`, `freeze-pageindex.lock` (111 files)
  committed before the first call. **Result (fires against the discriminator thesis, exactly as
  pre-registered):**
  | Task | RAG | GRAG-v2 | PageIndex | CARAMEL-v4 (equal-src) |
  |---|---|---|---|---|
  | T1 | 0/3 | 0/3 | **0/5** | 0/5 |
  | T6 | 0/3 | 0/3 | **4/5** | 5/5 |
  | T8 | 0/3 | 0/3 | **3/5** | **0/5** |
  **PageIndex SOLVES T6 (4/5) and T8 (3/5)** where RAG/GRAG-v2 were 0/3, and **beats equal-source
  CARAMEL-v4 on T8 (3/5 vs 0/5)** — the v4 packet held the striding claim but its rendering did not
  elicit it (a delivery effect; §2.8). Only **T1** distinguishes under equal-source (both 0/5), and
  only the gap-filling F-037/CARAMEL-v5 path moves it (overall 1/5, `good_fbtp` 4/5, gold-adjacent,
  quoted separately). CARAMEL-v5 is NEVER folded into the equal-source row. Detail: REPORT §2.8 +
  results-followup §PageIndex-screen (+ `results-pageindex.json`, `predictions-pageindex.json`).
- [x] D7 — **RECALL BACKSTOP BUILT + TEST PAIR DONE 2026-07-06 (Codex, branch
  `slice/d7-recall-backstop`, not pushed).** **→ MERGED TO MASTER 2026-07-07 (merge commit
  `d326383`; the six D7 commits were cherry-picked into the merged d9 chain, source branch
  force-deleted since its tip also carried two stray D6 duplicates never merged).** Design note:
  `demo/mcu_errata/experiment/recall-backstop.md`; infra:
  `demo/mcu_errata/infra/recall_backstop.py`; result traces:
  `demo/mcu_errata/experiment/recall-backstop/`. Backstop uses the D2 native PageIndex tree
  (`VectifyAI/PageIndex @ f413c66`, `deepseek-v4-flash` through LiteLLM) over exactly the two
  `extracted/*.txt` docs and proposes only; it never writes packets/manifests/contexts. Positive
  T8 residual `XDMAC peripheral base address`: FOUND datasheet p51, quote `XDMAC 58 0x40078000`,
  candidate fact materialized as F-same70-038 with `provenance: in_corpus_backstop` and separate
  self-verification record `verification-backstop-F038.md`. Negative T1 residual
  `rev-A MCAN_FBTP internal register layout`: NOT_FOUND_IN_CORPUS, no candidate; the control did
  not hallucinate F-037/vendor-header bit positions into the equal-source corpus. Final pair cost:
  6 flash calls / 75,722 tokens / $0.00907421. Honest wrinkle: first T8 attempt selected XDMAC
  register-summary pages and correctly returned NOT_FOUND; trace preserved, prompt tightened to
  route base-address residuals to product/memory maps. F-038 validates and gates eligible with
  visible warnings (self-checked verification, non-vacuity human-review warning). **Proposed next
  step, NOT executed:** operator-gated counted T8 retest with repaired coverage; do not rebind or
  re-render counted T8 contexts without explicit authorization.
- [x] D3 — external-benchmark decision — **CLOSED: SKIP (operator, 2026-07-07, Fable session).**
  No FinanceBench-style symmetric run. The D2→D9 arc answered the load-bearing question (a strong
  retrieval baseline solves T8 once the harness is fair; the durable edge is determinism + 7.1×
  delivery cost + audit trail, REPORT §2.11). Further benchmark screens burn the drift window;
  real-world pilots are the eval from here (§0.3 real-world-first). No new counted benchmark
  screens without explicit operator authorization.
- [x] D4 — open-source decision (§0b.8) — **RESOLVED: OPEN-CORE SPLIT (operator, 2026-07-07,
  Fable session).** The Jacquard v1 pipeline shell (separate repo, already Apache-2.0) stays/goes
  open for adoption + credibility. Caramel — knowledge core, verification, apply-pass/validator
  machinery, and every per-domain verified corpus — stays closed as the moat (the corpus, not the
  algorithm, is the durable asset; competitor-landscape verdict stands). Recorded in
  current-decisions §0.5.
- [~] D5 — packet delivery & uptake — **FIRST COUNTED EXPERIMENT DONE 2026-07-06 (Opus session);
  line stays open for follow-up tiers.** Design note: specs/knowledge-core/packet-delivery.md.
  Runbook **demo/mcu_errata/UPTAKE-RUNBOOK.md** executed top-to-bottom: 2 arms × 2 tasks × N=5 = 20
  counted deepseek-v4-pro calls, 0 API failures, canary clean, frozen scorer hash-verified vs
  freeze.lock, freeze-uptake.lock (sha256 `a005a7bb…`, 61 files) committed BEFORE the first call.
  **Predicted 12/20; actual 10/20:** T1·V4 **0/5**, T1·CHK **0/5**, T6·V4 **5/5**, T6·CHK **5/5**.
  Verdicts vs the 4 pre-registered readings:
    1. **T1·V4 0/5 (≤1/5 branch): NO delivery recovery.** Removing the reset worked-packing (B1)
       unpinned NSJW from 3 but scattered it (1/3/4/7, never gold 0); rev-A FBTP packing 1/5; no
       TDCR misuse; 1 compile crash (```c fence). B1 = necessary hygiene, **not** the binding
       factor → T1 stays knowledge-bound (FBTP still W3 NOT_FOUND).
    2. **T1·CHK vs V4 = diff 0: NULL, but UNINFORMATIVE** (V4 at floor). Checklist axis untested,
       not refuted; needs a mid-range task. Do NOT iterate without operator (per ≤1 rule).
    3. **T6·V4 5/5 vs 4/5: no drop → renderer/prose change SAFE** (maintenance holds).
    4. **T6·CHK vs V4 = diff 0: NULL, UNINFORMATIVE** (V4 at ceiling).
  Net: **no delivery effect detected.** Detail: REPORT §2.6 + §3, results-followup §Uptake (+ .json).
  Commits b596ca6 (renderer+tests) · 7e7f919 (packets) · f986c5e (ALLOWED_ARMS) · fb225f1 (freeze) ·
  c6348d1 (results). **Reviewed + pushed by Fable session 07-06:** freeze-lock 61/61 hashes verify,
  scorer hash-matches original freeze.lock, raw result.json tallies = reported 10/20, canary clean
  20/20, v3→v4 diff = worked-packing+prose only, CHK = V4 body + 1:1 checklist, 202/202 tests green.
  Next tier (if operator resumes): pick a mid-range task to actually measure the checklist axis.
- FBTP grounding note: ask_expert rung CLOSED (operator not a domain expert, 07-05); vendor-primary
  pass **FOUND, 2026-07-06** (Microchip.SAME70_DFP CMSIS pack v3.0.10, official
  packs.download.microchip.com download) — gold-adjacency caveat mandatory, carried into any
  materialized claim. See BPOST-RUNBOOK B5 and
  `experiment/followup/research-fbtp/vendor-primary/REPORT.md`. Counted T1 v4 retest with this
  grounding still needs separate operator authorization.
- [x] D6 — T8 delivery head-to-head — **COUNTED SCREEN EXECUTED 2026-07-06 (Claude Opus 4.8 session,
  branch `slice/d6-t8-recipe-head-to-head` off the clean D2 tip `5728fd4`, NOT pushed — Fable reviews).**
  **→ MERGED TO MASTER 2026-07-07 (merge commit `d326383`).**
  Tests §2.8's delivery diagnosis directly: **CARAMEL-v6**, an apply pass that holds the bound claims
  constant (same as v4, F-037 OFF) and synthesizes them once — via one `deepseek-v4-flash` LiteLLM call
  (~$0.0006), gated by a mechanical cite-or-flag validator (`infra/validate_recipe.py`) + `scan_rendered`,
  quarantine moved to a sibling audit artifact — into a worked, cited register recipe (`DAM=3`, dest data
  stride −1, dest microblock stride 0). Apply-pass model saw ONLY task + claims + evidence (PageIndex
  answer UNREAD; D7 `F-same70-038` excluded via the clean base + a freeze guard). 10 counted
  `deepseek-v4-pro` calls, N=5, fixed order, canary clean 10/10, `freeze-t8v6.lock` (74 files, scorer
  hash-verified vs `freeze.lock`) before the first call. **Result (predicted 7/10; fires pre-registered
  reading (d)):**
  | Task | PageIndex | CARAMEL-v4 | CARAMEL-v6 | CARAMEL-v1 |
  |---|---|---|---|---|
  | T8 | **3/5** | 0/5 | **1/5** | **0/5** |
  **CARAMEL-v6 (1/5) did NOT beat PageIndex (3/5).** The apply pass moved v4 by at most +1 (noise); the
  worked recipe did not rescue T8. Two honest causes: (1) **drift** — v1's historical pooled 5/8 collapsed
  to 0/5 (this subject/date fails T8 across all equal-source Caramel arms); (2) the failure locus is
  **bit-packing, not fact-synthesis** — all 3 non-crash v6 fails wrote DAM at the wrong bit (24/22/16 vs
  19:18); the one pass packed DAM at 18. Confound (disclosed): v6 used field lists not packed hex, a
  builder choice forced by the grounding gate. **Net:** honest null; sharpens §2.8 (T8 residual = final
  bit-packing) and surfaces a cite-or-flag-vs-worked-delivery tension; does not rehabilitate the
  discriminator thesis on T8. Detail: REPORT §2.9 + results-followup §T8-v6 (+ `results-t8v6.json`,
  `predictions-t8v6.json`). **Open item:** a packed-hex v6 variant (deliver the ready CC0 word, not just
  fields) is the natural next test of whether bit-packing delivery closes the gap — needs operator go.
- [x] D8 - T8 v7 rematch - **COUNTED SCREEN EXECUTED 2026-07-06 (branch
  `slice/d8-t8-v7-rematch` off D6 tip `3538ff1`, D7 cherry-picked, NOT pushed).** **→ MERGED TO MASTER
  2026-07-07 (merge commit `d326383`).** Fresh residual
  backstop for `XDMAC_CC` field bit positions returned FOUND in the extracted datasheet corpus
  (selected p460-p467; accepted p461 quote delivers `DAM[1:0]` at bits 19:18 and the other channel
  configuration fields). Cost: 3 flash calls / 26,951 tokens / $0.00186309. Materialized
  F-same70-039 and rechecked F-same70-038; F-037 vendor-header gap-fill remains OFF. CARAMEL-v7
  delivered packed register words plus field breakdown and evidence spans (`CC0=0x000D0051`,
  `CDS_MSP0=0xFFFF0000`, `CDUS_MSP0=0`); render cost one flash call / 10,480 tokens / $0.0006916392,
  packet approx. 4,346 tokens / 17,792 bytes. Freeze `freeze-t8v7.lock` (83 files, scorer hash-verified),
  pre-registration `predictions-t8v7.json`, exactly 10 counted `deepseek-v4-pro` calls, N=5, fixed order
  T8xCARAMEL-v7 then T8xPAGEINDEX, canary clean 10/10, no early stop. **Result:**
  | Task | stale D2 PageIndex | same-day PageIndex | CARAMEL-v6 | CARAMEL-v7 |
  |---|---|---|---|---|
  | T8 | **3/5** | **0/5** | 1/5 | **5/5** |
  **⚠ CORRECTED by D9 (2026-07-07) — pre-fix harness; do not quote "5/5 vs 0/5".** The same-day
  PageIndex **0/5** is artifact-contaminated: 4 of 5 runs are ZERO-WRITE — the code held the complete
  workaround (DAM=3 @19:18, data stride `0xFFFF`, microblock stride 0) but hung on a free-channel
  `while (XDMAC_GS & STx)` poll before its first write (the all-ones stub read never clears STx), and
  the predicate mislabeled the hang. The stale D2 3/5 likewise hid one zero-write run (validity-filtered
  **3/4**). Original reading text kept for the record below; superseded by §D9. Under the D9 harness fix
  the OLD outputs re-score: D8 PageIndex 0/5→4/5, D2 PageIndex 3/5→4/5, CARAMEL-v7 stays 5/5.
  _(Original D8 reading, pre-fix:)_ Reading (a) fired: v7 >=4/5 and beat the same-day PageIndex control,
  scoped to tested baselines and this subject/date. Drift caveat also mandatory: PageIndex moved from
  stale 3/5 to same-day 0/5, so stale rows stay visible. Write-level check: all five v7 passes wrote
  `CC0=0x000D0051` (`DAM=3`), `CDS_MSP0` high half `0xFFFF`, and `CDUS_MSP0=0`; non-crash PageIndex
  failures wrote no relevant channel registers. Contamination hazard disclosed (D6/D8 text named
  DAM/field list); v7 mitigates by requiring bit positions in delivered evidence spans. Detail: REPORT
  §2.10 (+ D9 correction) + results-followup §T8-v7 (+ `results-t8v7.json`, `predictions-t8v7.json`).
- [x] D9 - harness validity fix + clean T8 re-count - **EXECUTED 2026-07-07 (branch
  `slice/d9-harness-fix-recount` off D8 tip `b5b088c`, NOT pushed — Fable reviews).** **→ MERGED TO
  MASTER 2026-07-07 (merge commit `d326383`); this branch was the merge head — d9 ⊃ d8 ⊃ d6 + d7.**
  The D8 same-day
  PageIndex 0/5 was a HARNESS ARTIFACT: the write-trace stub read all-ones, hanging a free-channel
  `while (XDMAC_GS & STx)` busy-wait before the first write; 4/5 PageIndex "fails" were ZERO-WRITE runs
  holding the complete workaround, mislabeled by the predicate. Fix = peripheral model ONLY
  (`same70_trace.repl` `d2f9c7f5…`→`6ee0427a…`): `XDMAC_GS` (0x24) idle `STx=0` (DS60001527J p.494/451),
  `XDMAC_CISx` (0x5C+x*0x40) `BIS`-done (p.451/461); all else all-ones. `score.py`/`predicates/t8.py`
  byte-unchanged (scorer integrity vs `freeze.lock` intact). **Regression** over all 38 committed T8
  outputs: 5 `fail→pass` flips, all previously zero-write (D2 PAGEINDEX/r4, D8 PAGEINDEX/r1–r4); no other
  verdict moves; fix flips no non-artifact verdict (`experiment/diagnostics/d9-harness-fix/`). Pre-reg
  `predictions-t8v9.json`, freeze `freeze-t8v9.lock` (83 files; contexts byte-identical to
  `freeze-t8v7.lock`; harness change asserted), 10 counted `deepseek-v4-pro` calls, N=5, fixed order,
  canary clean 10/10, no early stop. **Result (same-day, same fixed harness):**
  | Task | CARAMEL-v7 | PAGEINDEX |
  |---|---|---|
  | T8 | **5/5** | **4/5** (r2 compile/trace crash; no zero-write runs) |
  Pre-registered reading **(b)** — NO robust tally beat: the gap is one run and it is a PageIndex crash,
  not a striding failure (5/5 vs 4/4 among compiling runs). Reading (d) does NOT fire (no zero-write runs
  post-fix). Surviving equal-source claims, scoped to tested baselines/subject/date: **determinism**
  (5/5 identical register programming), **cost** (v7 bundle ≈7.1× smaller, 18,989 vs 134,488 bytes),
  **audit trail** (validate_recipe/scan_rendered grounding). The D8 "5/5 vs 0/5" headline is retired as
  artifact-contaminated. Honesty: scorer/harness changed mid-experiment (hashes recorded); the fix was
  designed after seeing PageIndex's failures (mitigated by the no-non-artifact-flip regression); crashes
  stay counted as fails. Builder `claude-opus-4-8`; subject `deepseek-v4-pro`. Detail: REPORT §2.11 (+
  §2.10 correction) + results-followup §T8-v9 (+ `results-t8v9.json`, `predictions-t8v9.json`,
  `D9-RUNBOOK.md`).

**D3 note:** FinanceBench-style QA benchmarks measure the layer PageIndex optimizes (find the
passage, answer). Caramel's claim is a different layer (verified claims → gated codegen → audit
trail). Running Caramel on FinanceBench mainly tests our retrieval, not our value; running
PageIndex on OUR qualification screen tests whether standard tooling solves our tasks — cheaper
and directly load-bearing for the discriminator thesis. Do D2 before considering D3.

## F. Ship mode — real-world pilot acquisition (operator priority since 2026-07-07)

_Two tracks in parallel (operator decision 07-07). Goal: Caramel running on someone's real
problem within 4–6 weeks. Access is the bottleneck, not fit. No new benchmark screens (D3)._

**Track 1 — ACC/IFC compliance pilot (primary; warm TUM network):**
- [ ] F1 — Pilot one-pager for the chair conversation. Self-contained: what Caramel is (verified
  claim layer → cited compliance rules → mechanical audit trail; MCU-errata evidence: REPORT
  §2.11 determinism/cost/audit result), proposed pilot shape (ONE bounded normative package —
  candidates: DIN 18040 accessibility, fire-egress rules, or one Eurocode section + German
  national annex; deliverable = verified claim base + generated IFC checking rules
  (ifcopenshell-class) with clause citations + edit-time guard demo for the local-dimensional
  subset), what we need from the partner (real corpus + a named domain reviewer + building
  models with known violations), and BOTH framing options with IP notes (independent-with-
  partner vs thesis/IDP — decision queue #5, decided after the conversation, not before).
- [ ] F2 — Chair/contact outreach (OPERATOR does the human contact; F1 is the leave-behind).
- [ ] F3 — Pilot slice 0 (only after a partner + corpus exist): claim extraction + verification
  on the chosen package, first generated rule with citation chain, run through the Jacquard
  shell with the minimal splice (see G3). Scope per payoff test — one package, not a code book.

**Track 0 — Credential benchmark (operator revision of D3, 2026-07-07: bounded credential
work under §F is allowed; open-ended benchmark science stays dead):**
- [x] F0 — SciCode hard-tier knowledge-bound flagship — **RUN 2026-07-07, HONEST NULL (reading
  (c)).** three arms on DBR_39.1, Tweezer_32.1, DFT_SCF_12.1 + controls Lanczos_5.1/SUPG_54.1,
  N=5, independent h5 gold, pre-registered + frozen, 65 counted deepseek-v4-pro calls, no canary.
  **Result: +CARAMEL packet 0/5 on all three headline problems; +SciCode background 5/5 on all
  three; controls no lift.** The task-blind topic-keyword pipeline did NOT match the background's
  lift. Diagnosis is precise and diagnostic, not a black-box null: the deciding content is the
  problem-SPECIFIC convention (DFT: Rydberg vs Hartree energy scaling — one factor of 2; DBR:
  wave-amplitude/Fresnel vs Abeles field basis; Tweezer: honest coverage:incomplete, backstop-
  confirmed 3/4 residuals genuinely absent). The apply-pass + grounding gate + backstop machinery
  worked flawlessly (no unflagged invention, cite-or-flag, no leak, 24/25 packet outputs cited the
  packet); the corpus under-determined convention. **Implication for outreach:** the credible claim
  is NOT "task-blind public packets match expert background." It is the durable-asset story
  (current-decisions §0.5.1): the moat is a verified, *convention-correct* corpus + mechanical
  audit trail; building that corpus is task-specific expert work, which the null makes concrete.
  Public report: `demo/scicode_flagship/PUBLIC-REPORT.md`. Internal: EXPERIMENT-INSIGHTS
  §2026-07-07. F4/F1 must cite the NULL honestly (it reframes the pitch; it does not kill it).
  Follow-up lever (optional, leaves "task-blind" behind by design): task-aware convention
  selection (SELECT rung sees the task) or an expert-authored convention claim.
  **F0-C follow-up RUN 2026-07-08 (the null STAYS; annotated, not replaced).** Per-problem
  adjudication on task text alone (committed BEFORE any packet, `experiment/ADJUDICATION.md`, 0ab4d2a):
  dbr_39.1 and dft_12.1 = **UNDERDETERMINED** (task names no formalism / declares no energy unit; the
  literal reading matches the packet's convention; corpus is single-convention with no gold-aligned
  finding to re-select) → no rerun, logged as a **benchmark-design finding** (deciding convention lives
  only in the task-specific background; an honest system cannot tie regardless of delivery).
  tweezer_32.1 = **PINNED** (free-`phi` signature forces general geometry; the general dyadic S-002#p1
  was already extracted+delivered but unused). Task-conditioned re-selection (`slice-tc.md` de-selects
  the φ⊥R special case F-twz-004, one recorded rationale, no new sources), re-rendered via the same
  apply pass, pre-registered + freeze-tc committed pre-run (bab5417), 5 counted calls: **+CARAMEL-tc
  = 3/5 correct (vs F0 +packet 0/5 all ran-but-WRONG)** — and **every clean-parsing run was correct
  (3/3)**; the 2 non-passes are subject code-formatting crashes, not physics. → **1/3 of the F0 null
  was convention-SELECTION and is recovered by binding the task-declared convention at compile time
  (G1 trigger-rule #1 measured positive); 2/3 are task under-specification.** Budget 5/15 counted, no
  canary. Artifacts: `experiment/{ADJUDICATION.md,predictions-tc.json,results-tc.json,runs-tc/}`,
  `tweezer_32/experiment/tc/packet-tc.md`. Internal: EXPERIMENT-INSIGHTS §2026-07-08.
- [ ] F0b — publish the MCU-errata silent-residual suite as an open benchmark (tasks, harness,
  trace predicates, gold) — open-core compatible; the benchmark-author credibility play.
  After F0.
- [ ] F0-D — **per-step requirement-closure research loop (OPERATOR PULL 2026-07-08, Fable
  session).** The beyond-first screening finding (mid-problem KB clustering: the deciding fact —
  Kraus terms, flux limiter, niche-overlap convention — appears at step 2/5, not step 1) plus the
  F0-C positive SELECT result are the trigger gap-filling.md §Requirement-closure names for
  starting G1. Build, in the scicode_flagship demo layer: (a) per-step loop orchestration
  (trigger rules → slots → coverage residuals → gap ladder → gate → apply render → generate
  step k); (b) first ~10 trigger rules mined ONLY from measured failures (F0/F0-C + beyond-first
  screen); (c) automated bounded external-research rung (authorized current-decisions §0b.2b;
  serious sources, reliability tiers, propose-never-self-certify, rejected-source log per
  W3/B5 discipline). Design note first (`specs/knowledge-core/per-step-loop.md`), then step-spec,
  then build. HARD GATE: zero counted subject calls — any counted screen is a separate
  pre-registered operator authorization. Honest-decline (UNDERDETERMINED) is a first-class loop
  outcome, not a failure (dbr/dft class; ask-expert closes it in pilots, benchmarks cannot).
  Prompt prepared 2026-07-08 (Fable session); operator runs it in a separate window.

**Track 2 — Embedded/Mittelstand (parallel, cheap; evidence transfer from the demo):**
- [ ] F4 — 2-page sanitized case study from REPORT §2.8–§2.11: "errata workarounds your reviews
  miss — every register write cited to the datasheet"; determinism (5/5 zero-variance) + 7.1×
  delivery cost + mechanical audit trail as the three claims; no internal codenames, no
  subject-model wars. Agent-writable from the repo.
- [ ] F5 — Target list: 5–10 Mittelstand firmware shops / embedded consultancies + warm-path
  Bosch contacts (TUM alumni, career-fair, BCAI) — ask is a 30-min call, not a pilot.
- [ ] F6 — Outreach sends (OPERATOR).

**Track 3 — pharma: explicitly LATER.** Reachable only with a pilot case study in hand (GxP
culture, no warm contacts, legal review before any pilot). Do not start.

## G. Caramel v-next architecture (build ONLY when a pilot pulls; payoff test applies)

_Direction settled in the 2026-07-07 Fable session; sequencing deliberately demand-driven.
Nothing here starts before F3 exists or a pilot failure demands it._

- [~] G1 — **trigger-rule half PULLED by Track 0 (F0-D, operator 2026-07-08)** — seed rules start
  there; corpus-grounded/operator-signed constraint unchanged; typed-relations half stays
  demand-driven. Meta-findings layer (the ABox/TBox split), TWO kinds of meta content: (a) typed
  relations, (b) **trigger rules** for requirement-closure discovery (task feature → required-
  finding slot; canonical: gap-filling.md §Requirement-closure discovery — the "physicist
  prompting" thesis, operator 2026-07-07). Typed relations as first-class findings —
  `overrides` / `limits` / `applies_when` / `supersedes` — as frontmatter facets + dependency-
  closure over the relation graph (constitution-compatible: files + git, no DB). Two hard rules:
  relations must be CORPUS-GROUNDED (the annex literally states the replacement) or operator-
  signed — inferred/doctrinal precedence is the parked meta-deduction rung (§E), and a wrong
  axiom is a silent-residual AMPLIFIER; and the schema starts minimal (3–4 relation types),
  instantiated against the pilot's first real failure, NOT designed as an ontology up front.
- [ ] G2 — Compile-targets frame: ONE claim base compiles to multiple targets — (a) batch checker
  code, (b) edit-time guards for the local-dimensional subset only (single-parameter bounds with
  citation popups; demo gold), (c) CI/output gates (validate_recipe-class validators, trace
  predicates), (d) **regulation-change impact query** via `implemented_by` links ("this finding
  changed → these guards/rules/modules are now unverified") — the recurring-value feature and
  likely the strongest commercial hook. Explicitly NOT: a general incremental evaluation engine
  for relational rules (dirty-flag + targeted batch re-check instead; full engine is post-revenue).
- [ ] G3 — Jacquard splice (minimum viable, not general integration): stage 01/06 research output
  format becomes findings (never prose alongside — two sources of domain truth violates
  cite-or-flag); stage 07 coder context = apply-pass render (D6–D9-validated delivery); stage
  07a/08 = validator gates + claim-cited review; iteration-loop error registry gains the
  in-corpus backstop rung (coverage-incomplete → navigate own corpus → propose → verify) —
  reimplemented over our own workspace, NO PageIndex dependency in product code (operator
  decision, 07-06). Full nine-stage rewiring: not now.
- [ ] G4 — Backstop productization prerequisite for G3: port `demo/mcu_errata/infra/
  recall_backstop.py` navigation to knowledge-core over our own page workspace (drop the
  vendored-PageIndex tree reuse that was fine for the experiment layer only); keep
  propose-never-self-certify; fresh-residual validation protocol from D9 carries over.

## E. Parked (do not start without operator)

- Meta-deduction level (gap-filling.md warning stands; revisit after construction corpus)
- Construction-contracts corpus (second domain)
- Any GraphRAG re-index (moratorium §0b.7)
- P4 Tier-3 semantic judges

## Recently completed (context for new windows)

- P5 core S01–S08 built + pushed (`6d81049..955b24c`), 194/194 tests — 07-05
- GRAG-v2 cold index completed (output-v2/), hardware taxonomy verified — 07-05
- Design notes: extraction-design.md + research-rung injection threat model (`e7f0579`) — 07-05
- Operator decisions §0b.1–8 incl. GraphRAG moratorium + PageIndex (`3dabcf9`) — 07-05
