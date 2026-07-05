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

- [x] B-post — B1–B4 DONE, B5 operator-gated (skipped) (Opus, 07-05); **reviewed, merged to master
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
  - [ ] B5 — OPERATOR-GATED: T1 v4 retest is PARTIALLY SUPERSEDED by the Uptake experiment
    (§D5 runbook, arm V4 = the B5(a) "S06 fix alone" test). What remains gated here: the
    vendor-primary FBTP research pass (Microchip CMSIS/ASF/Harmony headers; gold-adjacency
    caveat) and any retest WITH a newly grounded FBTP claim.
- [ ] B-src — source provisioning (B2/B4 honest gap): `demo/mcu_errata/knowledge/sources/` was
  never committed, so excerpt hashes can't resolve → `caramel validate`/route flag dirty and the
  T1 report withholds all findings. Fix = author Source files (S05-convention passage blocks) for
  the datasheet/errata excerpts the findings cite, from `extracted/` — mechanical but sizeable;
  makes the corpus fully validate-clean and the T1 report exhibit complete. Also unblocks the 3
  recorded S08 renderer gaps as testable (supersedes_source, verification records, coverage_note
  rendering — candidate core slice P5-S10).

## OPERATOR DECISION QUEUE (needs Silvan; everything else is dispatchable)

1. **Ratify or amend current-decisions §10 (PROPOSED, from B3):** no `override` claim_role;
   promote `supersedes_source` to a first-class rendered edge. Evidence: all 9 overrides migrated
   cleanly to role+scope; the frontmatter block is currently inert.
2. **BPOST B5 authorization** (vendor-primary FBTP research + grounded retest) — optional,
   token-cheap, only worthwhile after the Uptake experiment reads out.
3. **D1 research agent dispatch** — deferred by operator 07-05 (session-token budget); brief is
   ready when tokens are.

## C. Core hygiene

- [~] C1 — ruff/mypy dev tooling + lint P5 code (separate worktree session, task chip started 07-05)
- [ ] C2 — merge C1's worktree branch back to master when done

## D. Competitive positioning (canonical: current-decisions §0b.7–8)

- [ ] D1 — competitor landscape research — self-contained brief committed at
  **specs/strategy/competitor-research-brief.md** (now incl. §Strategy addendum: industrial-buyer
  hypothesis Bosch/Siemens-class + certification-evidence hook, and **Arctory** (TUM,
  "Lovable for industrial machines") — competitor/partner/customer verdict required); hand it to
  a research agent in any window
- [ ] D2 — PageIndex as baseline arm in the NEXT qualification screen (replaces GraphRAG arm per §0b.7)
- [ ] D3 — external-benchmark decision: whether/what to run of PageIndex's benchmarks (FinanceBench measures retrieval-QA, not silent-residual codegen — see tracker note below); decide after D1
- [ ] D4 — open-source decision (§0b.8): BLOCKED on a Caramel-vs-PageIndex result (D2)
- [~] D5 — packet delivery & uptake — **OPERATOR-PRIORITIZED NEXT (07-05, over D1)**. Design note:
  specs/knowledge-core/packet-delivery.md. First counted experiment is fully specified in
  **demo/mcu_errata/UPTAKE-RUNBOOK.md** (2 arms × 2 tasks × N=5 = 20 calls ≈ cents): arm V4 tests
  the B1 S06 fix alone (absorbs BPOST B5(a)), arm CHK tests a mechanically derived obligation
  checklist. Hand the runbook to any capable agent in any window.
- FBTP grounding note: ask_expert rung CLOSED (operator not a domain expert, 07-05); remaining
  path is an agent-run vendor-primary pass (Microchip CMSIS/ASF/Harmony headers), gold-adjacency
  caveat mandatory — see BPOST-RUNBOOK B5.

**D3 note:** FinanceBench-style QA benchmarks measure the layer PageIndex optimizes (find the
passage, answer). Caramel's claim is a different layer (verified claims → gated codegen → audit
trail). Running Caramel on FinanceBench mainly tests our retrieval, not our value; running
PageIndex on OUR qualification screen tests whether standard tooling solves our tasks — cheaper
and directly load-bearing for the discriminator thesis. Do D2 before considering D3.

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
