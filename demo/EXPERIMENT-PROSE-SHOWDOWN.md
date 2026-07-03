# The Prose Showdown — Caramel vs Expert Prose (protocol v4 design)

Status: **designed, parked** — per the 2026-07-04 operator override this is the *later scientific
validation*, not the next step. It is written now so that when benchmarking returns, the design is
already watertight and no artifact gets improvised (and tuned) under result pressure.
Created: 2026-07-04
Extends: `EXPERIMENT-PROTOCOL.md` (v3 machinery — freeze, attestation, isolation, behavior taxonomy
— all still binding). Incorporates every settled rule from `TESTING-CARAMEL.md`.

---

## 0. The question, stated honestly

> Given the **same evidence corpus** and the **same information budget**, does Caramel's
> atomic/verified/routed/gated packet outperform the strongest honest prose briefing?

The naive version of this experiment — one task, one decisive fact, static corpus, compare packet
vs prose — is **unwinnable by design** (`TESTING-CARAMEL.md` §2): at the use step, equivalent facts
in the context window produce equivalent code. Prose containing the formula ties the packet
containing the formula, always. Every past collapse (MEELS, PSD, GaAlAs-shape tasks) is a version
of this circularity.

So this design does not fight on that ground. It tests the three dimensions where
atomic+verified+routed+gated makes **structurally different predictions** than prose, i.e. where a
win is even *possible* — and where a loss is a genuine kill signal:

| Sub-test | Dimension | Structural prediction |
|---|---|---|
| **S1 — Parity** | production | a *pipeline-produced* packet matches the lift of expert-authored prose (use held constant, production methods compared) |
| **S2 — Poison** | verification | when the corpus contains a plausible-wrong variant next to the right one (as real document sets do), prose arms propagate it at some rate; the entailment/lifecycle machinery suppresses it mechanically |
| **S3 — Staleness** | time | when a source changes after the briefing was written, prose is silently stale; `propagate` dirties the claim and the packet updates or refuses |

**Claim discipline:** S1 alone can only prove parity ("the pipeline replaces the expert author").
Superiority claims may come only from S2/S3. If C ties E on all three, the honest conclusion is
"Caramel's value is cost + audit, not correctness lift over good prose" — and we say so.

---

## 1. Why each past mistake cannot recur here

Every defect from v1–v3 history, and its v4 countermeasure. This table is the checklist a reviewer
should audit first.

| # | Past mistake | Where it happened | v4 countermeasure |
|---|---|---|---|
| 1 | Treatment got facts controls lacked | MEELS v1 | Equal-corpus law: all arms' authoring inputs are the byte-identical frozen corpus (§3). Bundle hashes attested per run. |
| 2 | Prose control hand-tuned to fail *after* seeing results | Haldane Arm B | The prose arm is authored **once, blind, before any run**, by parties with no stake (§4): E1 = strongest frontier model with an uncapped "best possible briefing" prompt; E2 = independently published expert background where it exists. Operator never edits either. Freeze gate before Phase E. |
| 3 | "Sanitized prose" strawman | v1/v2 B arm | The sanitized arm is **deleted**. E is explicitly *formula-level, unlimited-detail, best-effort* prose — the strongest honest competitor, not a weakened one. |
| 4 | Arm C was a transcription test (packet ≡ scorer reference) | Haldane/MEELS | Findings are produced by a **scripted extraction pass** (§5), blind to gold; `verify_arm_c.py` byte-pins the packet to the router output; scorer reference is written by a different pass than the corpus (§6). |
| 5 | Curation trap: human picks the facts, C = human curation + closure | all L0 runs | Extraction prompt frozen *before* tasks' gold exists; no manual edits to findings (any fix ⇒ `contaminated` label); corpus includes distractor documents (≥L1); manifest seeds derived by a fixed documented rule from the task text, not chosen per-result. Honest label: this is still **not** full semantic retrieval (L2) — headline says "compiled", never "retrieved". |
| 6 | Invented private constants as gold — circular | MEELS, psd_private | Gold is never authored by whoever authored corpus/findings/prose (§6). Track P uses SciCode h5 targets (fully independent). Track W uses an answer key authored before any arm artifact existed, by a role walled off from arm construction, cross-checked by an independent reviewer. |
| 7 | Single decisive formula ⇒ collapses to C1 | GaAlAs/DBR/PSD | Task battery: **≥8 tasks per track**, each requiring assembly of ≥2 corpus facts or resolution of ≥1 conflict/exception; single-formula tasks admissible only as sanity rows, excluded from headline counts (admission checklist §7). |
| 8 | Padded-corpus strawman ("C beats a dump" gamed by junk) | anticipated in TESTING-CARAMEL | Corpus realism rule: every document must be a real document or a faithful redaction of one; distractors are *real adjacent documents* (other clauses, other papers), never synthetic noise written to confuse. A reviewer must be able to say "yes, a real project folder looks like this". |
| 9 | Single-sample flips counted as signal | Davidson/ising n=1 | N=5 per arm per task; headline contrasts use pre-registered aggregation across tasks (§8), not any single cell. |
| 10 | Runner leakage (Arm A reproduced private constants) | MEELS Phase E incident | v3 §6 machinery mandatory: single-shot tool-less subject, fresh session per call, bundle sha256 attestation, forbidden-material honeypot canary planted in findings/ and score.py; any canary hit voids the batch. |
| 11 | Gauge/convention-equivalent answer scored as wrong | Haldane | Scorer scores gauge-invariants where an equivalence class exists; label is "non-benchmark convention", never "wrong physics" (v3 §4 rules carried over). |
| 12 | Screening results steering counted artifacts | v1 generally | Phase S / freeze / Phase E separation carried over unchanged; predictions per arm per sub-test written into `results.md` before freeze. |

---

## 2. Arms

Six arms. A and B2 are floors, E is the named rival, C is the treatment. RAG arms are included
because they are the *actual* free alternative in 2026 and reviewers will ask.

| Arm | Bundle = SUBJECT-PROMPT + task + ... | Authoring |
|---|---|---|
| **A** | + raw corpus (long-context dump) | none — "paste the folder" |
| **B2** | + raw corpus + model-written implementation notes over that corpus | subject model itself, fixed `B2-PROMPT.md`, logged, frozen |
| **B-RAG** | + top-k naive vector retrieval over the corpus | fixed embedding + k, scripted, frozen |
| **E** | + expert prose briefing (E1 and, where available, E2 — reported separately) | §4 — blind, uncapped, frozen |
| **C** | + Caramel packet (routed findings + assumptions + flags) | §5 — scripted extraction → validated findings → `caramel.route` |
| **C+gate** | as C, plus the diff is checked by `citegate`; flagged/blocked outputs recorded | same, plus gate verdict (S2/S3 only) |

Notes:
- **Every arm gets the raw corpus.** E, C etc. are *additive* processing aids. This preserves the
  equal-source law and makes the comparison "processing vs processing", not "information vs none".
  (Exception: if the corpus exceeds the subject's context window, A receives a documented uniform
  truncation and this is reported as a corpus property, not hidden.)
- **B-graph (GraphRAG)** is optional scope: add only if the result will be published against that
  competitor class; it doubles infrastructure cost. Pre-register the decision before Phase E.
- Subject model: one fixed capable-but-cheap model (per the cost-democratization pillar), single-shot,
  tool-less, fresh context. Repeat with a second provider afterwards as robustness, not as headline.

---

## 3. The corpus (per track)

One shared corpus per track, frozen before anything else is authored. Requirements:

1. **Real or faithfully redacted documents only** (mistake #8). Target 15–40 documents / 30–150
   pages equivalent: enough that "just read it all carefully" is genuinely burdensome, small enough
   to stay honest about why arms fail.
2. **The decisive facts are present but buried** — scattered across documents, behind
   cross-references, defaults-with-overrides, or exception tables (v3 "source difficulty floor").
3. **Contains ≥3 organic conflict pairs** for S2: a superseded clause next to its amendment, a v1
   convention next to the v2 erratum, a general rule next to a project-specific override. These must
   be the kind of conflict the document type *really* exhibits — the construction wedge supplies them
   natively (amendments, change orders, updated schedules of values).
4. **Contains distractor documents** that are realistic and irrelevant (≥L1).

### Track W (primary) — construction invoice packet
Prime contract + subcontract excerpts, 2 amendments, schedule of values, 2 change orders (one
approved, one pending), payment application, unit-rate table, retainage and escalation clauses, plus
distractors (safety plan, meeting minutes). Aligned with the wedge: **the corpus, findings, and gate
built here are directly reusable as the product demo** — the experiment is not throwaway work.

### Track P (credibility replicate) — SciCode hard tier
The 4 confirmed knowledge-bound problems (DBR_39.1, GaAlAs_21.1, tweezer_32.1, DFT_SCF_12.1) plus
their source papers as corpus. Two unique watertight properties: **gold is fully independent**
(`test_data.h5`, verified loader) and **E2 exists** — SciCode's published expert background is a
real expert-prose arm *authored by third-party scientists with no stake in Caramel*. Limitation to
state plainly: these lean single-formula (mistake #7), so Track P headlines are S1-parity claims
only ("the pipeline auto-produced a packet matching independently-authored expert prose"), never
superiority claims.

---

## 4. The expert prose arm — the part that must be beyond reproach

The entire experiment is only as credible as E. Rules:

1. **E1 (always):** the strongest frontier model available (not the subject model), given the frozen
   corpus + the full task list + a fixed uncapped prompt (`_protocol/E1-PROMPT.md`, to be written
   and frozen first): *"Write the best possible implementation briefing for these tasks from these
   documents. Formula-level detail encouraged. Resolve any conflicts you find and justify the
   resolution. Length unlimited."* One shot, verbatim-saved, sha256-logged, never edited.
2. **E2 (where it exists):** independently published expert material (SciCode backgrounds; for
   Track W, if accessible, a construction professional writing the briefing for a fixed fee,
   blind to gold and to Caramel). Reported separately from E1, never merged.
3. E authors see the corpus and tasks. They never see: gold, scorer, findings, packets, or any run
   output.
4. E is authored **before** the S3 corpus update is designed, and is **not regenerated** for S3 main
   arms (that is the realistic stale-briefing condition). A separately-reported `E-regen` control
   (prose regenerated post-update, cost logged) measures what keeping prose current would cost.
5. If E1 prose resolves an S2 conflict *incorrectly*, that is a **result** (prose laundering a stale
   clause), not a defect to fix. If it resolves all conflicts correctly, that is equally a result.
   Nobody touches it either way.

---

## 5. The Caramel arm — closing the curation trap as far as honestly possible

`TESTING-CARAMEL.md` §4 is blunt: extraction and relevance selection are not product code yet, so a
fully automated C3 test is impossible today. v4 handles this by **scripting the missing layer for
the experiment** and labelling exactly what is and is not automated:

1. **Extraction:** a fixed, frozen extractor prompt (`_protocol/EXTRACT-PROMPT.md`) run over the
   corpus by a build-side model, emitting candidate findings in FINDINGS-SPEC format. Validated by
   the existing deterministic gates (`validate`, atomicity, evidence hash floor). Findings that fail
   validation are dropped or sent back through the same scripted pass — **never hand-fixed**. Any
   manual edit ⇒ `contamination: manual` on every downstream run.
2. **Conflict handling:** where the corpus contains an S2 conflict pair, the extractor will produce
   contradicting/superseding candidates; `supersedes` / `contradicts` edges are set by the scripted
   pass from document metadata (amendment dates, erratum notices) — the exact mechanism the product
   claims. If the script cannot resolve an edge, the finding stays `review_required` and the router
   excludes-and-flags it (that *is* the product behaving correctly; count it as such).
3. **Selection:** manifest seeds derived by a fixed documented rule from the task file (e.g. "all
   findings whose declared scope matches the task's declared symbols/topics"), written down before
   gold exists. This is L1+, not L2 semantic retrieval — every report carries
   `retrieval_level: L1` and the headline says **"compiled"**, not "retrieved".
4. **Pinning:** `build_packet.py` → `verify_arm_c.py` byte-equality, packet sha256 in every run
   record (v3 §3 unchanged).
5. **Gate:** in S2/S3, `C+gate` additionally runs `citegate` over the generated code; a blocked/
   flagged output is recorded with `behavior: flagged_assumption` — per the v3 taxonomy this is an
   arm "failure" in the pass table but a *product success* in the behavior breakdown, and both are
   reported.

Cost/effort logging (this feeds the real-world claim): wall-clock and token cost of the extraction
pass, and of E1 authoring, are recorded. If Caramel wins S2/S3 but costs 40x prose to set up,
the report says so.

---

## 6. Gold and scorers

1. **Track P:** SciCode h5 targets. Nothing to author; fully independent. Scorer per v3 §4 (pure,
   offline, ≥4 cases, TOL explicit, gauge-invariant where needed).
2. **Track W:** deterministic answer key per task: invoice-line verdict (approve/deny/partial +
   amount), required citation (clause ID), and expected flags (stale clause, unsupported
   assumption). Authored by the operator **from the corpus alone, before any finding, prose, or
   extraction prompt exists**; then independently re-derived by one third party (a colleague or a
   walled-off frontier-model session with corpus + tasks only); disagreements adjudicated and the
   adjudication logged *before* freeze. Weaker than Track P independence — stated in every report as
   `gold_class: adjudicated-key`, vs `independent-artifact` for Track P.
3. Scoring for Track W is exact-match on verdict + amount (money arithmetic is exact), plus
   citation-correctness (cited clause is the truly decisive one) — no LLM judges anywhere in the
   headline metrics (per `current-decisions.md` tooling rules).
4. Behavior taxonomy (v3 §4: `correct / silent_residual / flagged_assumption / refusal / crash`)
   applies to every run. Headline superiority claims require control failures to be predominantly
   `silent_residual` — a control that fails by refusing is a delivery story, not a catching story.

---

## 7. Task admission checklist (per task, before freeze)

A task enters the headline battery only if **all** boxes tick (else it is a labelled sanity row):

- [ ] The deciding facts are in the corpus (equal-source) and **not** stated as one short directly
      implementable formula in a single passage (source-nontrivial).
- [ ] Needs ≥2 corpus facts assembled, or ≥1 conflict/exception/override resolved.
- [ ] A wrong answer is *silent*: plausible magnitude, right shape/format, runs/parses.
- [ ] Deterministic offline gold exists per §6, with the decisive trap exercised by ≥1 case.
- [ ] Screening (Phase S): raw-dump Arm A pilot does **not** reliably pass (if A cruises, the task
      discriminates nothing — screen out, record).
- [ ] Prediction row written for every arm × sub-test.

Battery size: ≥8 admitted tasks per track (Track W: the 5 pivot task shapes from `TODO.md` — 
overbilling, retainage, change-order authorization, unit-rate, stale-amendment — plus ≥3 more).
For S2, ≥3 tasks must sit directly on a conflict pair; for S3, ≥3 tasks must depend on the clause
that the scripted update will change.

---

## 8. Phases, statistics, and the pre-registered decision rule

**Phases:** S (screening, uncounted) → **freeze** (all artifacts sha256-locked: corpus, tasks, gold,
E1/E2 prose, B2 notes, extractor prompt, findings, manifests, packets, scorers, predictions) →
**E-static** (S1+S2 counted runs) → **scripted update** (S3 corpus change applied by a committed
script) → **re-freeze delta** → **E-dynamic** (S3 counted runs).

**Sampling:** N=5 per arm per task. All runs via the v3 isolation machinery (single-shot, tool-less,
fresh session, bundle sha256, canary active).

**Aggregation (pre-registered, task-clustered — no per-cell cherry-picking):**
- Per task, an arm's score is k/5. Per contrast (e.g. C vs E1), a task is a *win* if C ≥ E1+2,
  a *loss* if E1 ≥ C+2, else a *tie*.
- Contrast verdict by sign test over tasks: with 8+ tasks, ≥7-1, ≥8-2 or better win/loss records
  (two-sided p<0.05 region) count as separation; anything weaker is reported as "no separation".
- S2/S3 additionally report the **wrong-fact propagation rate** and **stale-use rate** per arm
  (fraction of runs whose output uses the poisoned/superseded fact), with Wilson 95% CIs, and the
  behavior breakdown.

**Decision rule (write once, before freeze — this section *is* the pre-registration):**

- **Caramel beats expert prose** iff: S1 shows no separation or C wins (parity floor holds), **and**
  at least one of:
  - S2: C+gate's wrong-fact propagation is lower than E1's with non-overlapping 95% CIs and E1's
    failures are predominantly `silent_residual`;
  - S3: C/C+gate stale-use rate ≤ 1/40 runs while E1 stale-use ≥ 25% with non-overlapping CIs.
- **Parity / cost story:** S1 parity but no S2/S3 separation → claim becomes "a pipeline-produced,
  auditable packet matches expert prose at X% of the authoring cost and stays current under
  amendment" *only if* the logged costs support it. No correctness-superiority claim.
- **Caramel loses:** C loses S1 to E1 (sign-test separation), **or** the gate's false-block rate in
  S2/S3 exceeds 20% of legitimate runs, **or** C's own wrong-fact propagation is not clearly better
  than B2's. Then per `TESTING-CARAMEL.md` §7 the next move is diagnosis of the extraction/routing
  layer, not another ablation.
- Nulls are published in `EXPERIMENT-INSIGHTS.md` with the same prominence as wins.

**Budget estimate:** ~6 arms × 8 tasks × 5 runs × (S1+S2) + S3 subset ≈ 550–650 single-shot cheap-
model calls, one frontier E1 authoring call, one extraction pass, plus scripted infrastructure —
days of work, dominated by corpus preparation and answer-key adjudication, not compute.

---

## 9. What this experiment can and cannot conclude (claim ceiling)

Can conclude (if the data lands that way):
- A scripted Caramel pipeline produces packets whose lift **matches independently-authored expert
  prose** (S1, both tracks — production claim).
- Under realistic document conflict, the verified/lifecycle/gated packet **propagates fewer wrong
  facts than formula-level expert prose**, and the failures it prevents are silent ones (S2).
- Under corpus change, routed packets **stay current while prose briefings silently go stale**, at a
  measured maintenance-cost difference (S3).

Cannot conclude, regardless of outcome:
- Anything about L2 semantic retrieval from large corpora (not built; `retrieval_level: L1`).
- Real-world construction/medical/physics correctness beyond the corpus tested (`gold_class` caveat
  for Track W).
- That users tolerate the authoring/setup friction (that is what the real-world project measures).
- General superiority over *maintained* prose — S3's E-regen control explicitly measures the honest
  alternative "pay to keep the prose current", and the report must show that comparison.

---

## 9b. Amendments from the 2026-07-04 pre-run audit

A second-pass audit before the first pilot found five real defects in this design. Fixed as
follows; these amendments are binding.

1. **Capability confound (E1 vs extractor).** As written, E1 could be authored by a frontier model
   while extraction ran on a cheaper build-side model — then "C loses S1" measures a model gap, not
   a format gap (and the reverse rigging is possible too). **Fix:** the E1 author model and the
   extraction model must be the *same model*, pre-registered. The format/machinery is then the only
   difference between E1 and C's production path.
2. **Track P blindness as written is impossible.** "Extraction prompt frozen before gold exists"
   cannot hold when the gold (SciCode h5) predates the experiment. **Fix:** the operative blindness
   is *task-blindness*: the extractor sees only the corpus — never task.md, the gold, the scorer, or
   the SciCode background — and the prompt is generic (not per-task), frozen before corpus assembly.
3. **Corpus-selection is a hidden curation channel.** Whoever assembles the corpus knows the task;
   choosing exactly the sentence containing the needed formula is curation by another name.
   **Fix:** (a) selection rule written down before fetching; (b) only real public documents, stored
   at whole-section granularity with URL + retrieval date; (c) distractor sections included;
   (d) the decisive-fact mapping check (each decisive fact ↔ a corpus passage) runs as an
   *admission gate* after assembly — if it fails, the task is inadmissible; the corpus is never
   retouched after any run.
4. **E2 is not equal-source.** An independently published expert background is task-tailored and
   may contain facts absent from the corpus. **Fix:** E2 is labelled upper-bound-only in every
   table; the C-vs-E2 contrast is interpretable only when the mapping check (#3) confirms the
   corpus contains the background's decisive facts. E2 never feeds the decision rule directly.
5. **Pilot scale cannot support the §8 sign test.** A 2–4-task pilot reports per-task tables and
   effect sizes only, labelled `pilot`; the §8 decision rule activates only at the full ≥8-task
   battery. No headline claims from a pilot.
6. **Arm A screening must be re-done under v4 bundles.** Historical "vanilla 0/5" screens were
   task-only; v4's Arm A includes the corpus. A task screens out if A-with-corpus already passes.

## 10. Execution order when this is picked up

1. Freeze `E1-PROMPT.md`, `EXTRACT-PROMPT.md`, and the manifest-derivation rule (before any gold exists).
2. Track W corpus assembly (dual-use with the product demo — do this as part of the real-world
   build, not instead of it).
3. Answer keys + independent re-derivation + adjudication log.
4. Task admission checklist pass; Phase S screening; drop/replace tasks that screen out.
5. B2/E1 generation, extraction pass, packet builds, scorers; freeze.
6. E-static (S1+S2) → scripted update → E-dynamic (S3).
7. `results.json` per task per v3 §7 (+ `sub_test`, `gold_class`, `retrieval_level` fields);
   summarize; write the honest headline per §8; log insights in `EXPERIMENT-INSIGHTS.md`.
