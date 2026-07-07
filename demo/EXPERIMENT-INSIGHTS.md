# Experiment insights (running)

Decision-relevant findings from the MVP discriminator experiments. Updated as evidence lands.

## 2026-07-08 (latest) — F0-C: the F0 null decomposes — 1/3 was convention-SELECTION (recovered), 2/3 are benchmark under-specification

Annotated follow-up to the F0 null below (which STAYS reported). The F0 diagnosis was "convention
SELECTION, not delivery." F0-C tests it on the task text alone (gold/tests/`step_background` still
off-limits; no new sources): does the **task statement pin** the deciding convention — so a
task-conditioned re-selection among the **already-extracted** findings could reach it? Adjudication
committed BEFORE any packet (`demo/scicode_flagship/experiment/ADJUDICATION.md`, 0ab4d2a). 5 counted
deepseek-v4-pro calls (of 15 authorized), pre-registered + `freeze-tc.lock` before the first call, no
canary.

| problem | task pins convention? | gold-aligned finding already in corpus? | decision | outcome |
|---|---|---|---|---|
| dbr_39.1 | no (formalism unnamed; literal read → Abelès = packet) | no (corpus uniformly Abelès) | UNDERDETERMINED | no rerun |
| dft_12.1 | no (no energy unit declared; literal read → atomic = packet) | no (corpus uniformly atomic) | UNDERDETERMINED | no rerun |
| tweezer_32.1 | **partial** (free-`phi` signature forces general geometry) | **yes** (general dyadic S-002#p1 delivered, unused) | **PINNED** | **0/5 → 3/5** |

1. **tweezer_32 was a real SELECTION mistake, and task-awareness fixes it (0/5 → 3/5, and the
   mechanism is cleaner than the count).** The F0 packet specialised to the unforced `φ⊥R` case
   (S-002#p2); the signature declares `phi` a *free* polarization angle, so the general dyadic dipole
   field S-002#p1 (already extracted **and delivered**, just unused) is the task-appropriate law.
   De-selecting F-twz-004 in `slice-tc.md` (one recorded rationale, no new sources) and re-rendering
   through the **same apply pass** flipped the result. **Every run whose code parsed returned the
   correct gold answer (3/3);** the two non-passes were subject code-formatting crashes (whole-body
   indentation; an unstripped ```` ```python ```` fence) — the same crash mode seen in the F0 *vanilla*
   arm — not physics. Contrast the F0 +packet arm: 0/5 **all ran-but-WRONG** (silent_residual). So the
   φ⊥R selection was *confidently wrong*; binding the task-declared convention at compile time made it
   *correct*. Count-band = (partial); mechanism = **convention-SELECTION recovered** — the G1
   trigger-rule #1 signal, measured positive where the gold convention was corpus-available.
2. **dbr_39 and dft_12 are benchmark under-specification, not pipeline defects (no rerun, by design).**
   The task never names the matrix formalism (dbr) nor declares an energy unit (dft); the *literal*
   reading of each matches the packet's convention (Abelès / Hartree) — the one that scored 0/5 — while
   the gold silently commits to the *other* standard convention. And the extracted corpus is
   single-convention (all 11 dbr findings Abelès; dft atomic-only, F-dft-003 symbolic but with no
   Rydberg specialisation), so no re-selection can reach the gold form without new sources. A
   task-blind *or* task-conditioned honest system cannot tie the background here **regardless of
   delivery** — the deciding convention lives only in the task-specific briefing. This is the honest
   ceiling for these two, and it belongs in the public honesty section (it is).
3. **Refines the F0 thesis-refinement (not a reversal).** F0 said the moat is a verified,
   convention-correct corpus. F0-C adds the actionable half: **when the task declares the convention,
   the SELECT rung reading the task recovers it from an already-verified corpus** (tweezer); when the
   task does *not*, the right behavior is to decline to guess (dbr/dft) — both are correct reviewable-
   pipeline behaviors. The lever the F0 verdict named ("task-aware convention selection, leaves
   task-blind behind by design") is now measured, positive, on the one problem where it applies.

Discipline/caveats: adjudication and freeze-tc committed pre-run; gold withheld; 5/15 counted calls
used; longer general-dyadic recipe (11 vs 7 steps) is marginally more crash-prone in subject
formatting; tweezer's medium=vacuum / in-phase residuals stayed *assumptions* yet did not block
correctness (consistent with, not proof of, the gold's assumptions); N=5, 1 model. Artifacts:
`demo/scicode_flagship/experiment/{ADJUDICATION.md,predictions-tc.json,results-tc.json,runs-tc/}`,
`tweezer_32/experiment/tc/packet-tc.md`, `tweezer_32/manifests/slice-tc.md`. Public report updated
(honesty-section follow-up); RUNBOOK §F0-C; tracker F0.

## 2026-07-07 — F0 SciCode flagship: task-blind packets vs expert background — HONEST NULL, and it is diagnostic

The pre-registered flagship (tracker F0). On SciCode's hard test tier, three confirmed
knowledge-bound problems (`Reflection_spectra_DBR_39.1`, `Multiparticle_optical_tweezer_32.1`,
`Schrodinger_DFT_SCF_12.1`) run vanilla vs **task-blind current-Caramel packet** vs SciCode expert
background, N=5, independent h5 gold (loader re-verified 137/137), + two reasoning-bound controls
(`Lanczos_5.1`, `SUPG_54.1`) × {vanilla, packet}. 65 counted deepseek-v4-pro calls, gold withheld,
freeze.lock + predictions committed pre-run, no canary hits. Artifacts:
`demo/scicode_flagship/` (RUNBOOK.md, experiment/results.json, per-run outputs).

**Counted (same-day, fresh all arms):**

| problem | vanilla | +CARAMEL packet | +SciCode background |
|---|---|---|---|
| DBR_39.1 | 0/5 | **0/5** | 5/5 |
| tweezer_32.1 | 0/5 | **0/5** | 5/5 |
| DFT_SCF_12.1 | 0/5 | **0/5** | 5/5 |
| Lanczos_5.1 (ctrl) | 0/5 | 0/5 | — |
| SUPG_54.1 (ctrl) | 0/5 | 0/5 | — |

Pre-registered **reading (c): no headline packet lift.** The current task-blind pipeline did not
recover what the background carries. Controls flat (reading (d) did not fire). This is the result;
it is reported straight, and it is more useful than a manufactured positive.

1. **The null is a CONVENTION-SELECTION gap, not a delivery or invention failure.** 24/25 packet-arm
   outputs cite the packet's source locators — the packets were delivered AND used. The grounding
   gate held (no unflagged invention; cite-or-flag; honest coverage; no canary). Each headline
   problem failed because the **problem-specific convention** the gold assumes differs from the
   standard convention a topic-keyword public corpus supplies:
   - **DFT_SCF_12.1:** gold uses Rydberg-scaled dimensionless units, `f=l(l+1)/x^2-2Z/x-eps`
     (energy coeff **1**). Packet delivered internally-consistent Hartree atomic units,
     `f=l(l+1)/r^2-2*energy-2/r` (energy coeff **2**). Both standard; only the background's is this
     problem's. The whole miss is one factor of 2 on the energy term.
   - **DBR_39.1:** subject followed the delivered evidence and assembled the two-layer product
     correctly, but in the **Abeles field-matrix basis** (`A=cos, B=(i/n)sin,…`). Gold uses the
     **wave-amplitude/Fresnel basis** (`A=(n1+n2)^2/4n1n2·e^-2iφ-…`). Right physics, wrong basis.
   - **tweezer_32.1:** honest `coverage: incomplete` — recall backstop confirmed 3/4 load-bearing
     residuals (geometry, the dyadic Green's-function propagator, field phase) are genuinely absent
     from the public corpus. Background supplies the exact propagator + force formula verbatim.

2. **Why the background wins and a task-blind corpus cannot (structural).** The SciCode background is
   task-specific by construction: it states the exact scaling, basis, and closed-form the gold was
   generated from. Source selection restricted to problem-statement topic keywords pulls the *most
   standard* public treatment of the domain — which is frequently a *different* legitimate convention
   than the one a particular problem fixes. Caramel's machinery guarantees "no unflagged invention";
   it does not, and cannot on its own, guarantee "the corpus encodes THIS problem's convention." That
   selection is exactly what an expert (or the task's own framing) provides.

3. **Refines the thesis (updates the 2026-06-14 green light).** The 2026-06-14 rows showed these
   backgrounds are fact-heavy and knowledge-bound — true. But "fact-heavy" here means
   *convention-heavy*: the deciding content is which of several standard parametrizations to use, not
   a discoverable constant. So the cost-democratization win requires a corpus that carries the
   problem's specific convention — which needs task-aware selection/expert authorship, not
   topic-keyword public assembly. This is consistent with the durable-asset framing (current-decisions
   §0.5.1): the moat is the *verified, convention-correct corpus*, and building one is task-specific
   work, not free public scraping.

4. **What worked end-to-end (reusable).** The full current-Caramel apply-pass pipeline ran clean:
   task-blind extraction → deterministic findings+hashes → core route → apply-pass worked render with
   delivered evidence spans → SciCode-general grounding gate (caught real locator/number invention on
   two renders, forcing pipeline fixes not hand-edits) → in-corpus recall backstop (correctly
   FOUND/NOT_FOUND per residual). Coverage honesty is measured: tweezer declared incomplete and the
   backstop proved the gap real. The machinery is sound; the input corpus under-determined convention.

Honest caveats: (a) the corpus builder read the mandatory INSIGHTS §2026-06-14, which paraphrases
DBR's `φ=πλ_b/2λ` — a standard public result, and source selection stayed topic-keyword only, but
this is a real human-layer contamination caveat, logged. (b) GaAlAs_21.1's earlier procedure-claim
arc was oracle-informed and is excluded from these headline claims. (c) N=5, 1 model; the null is
strong (0/5 ×3 with 5/5 background) but not a proof that NO task-blind corpus could pass — only that
this topic-keyword one did not. Next lever, if pursued: task-aware convention selection (the SELECT
rung seeing the task) or an expert-authored convention claim — both leave "task-blind" behind by
design.

## 2026-07-04 — right-way quarantine matrix (gaalas_21_v3): R2 success side + R3 at ceiling

Closes the two questions the v2 matrix left open. New candidate `gaalas_21_v3` (corpus/gold/
scorer byte-identical to v2) plus ONE new finding: F-ga21-047, the first `claim_role: procedure`
exemplar — task-tailored, oracle-informed expert authorship, honestly labelled. Bindings for the
right-way arm human-adjudicated per the production design (selector proposes, human reviews).
Counted, frozen, pre-registered, canary clean: **D 0/5 correct but 5/5 flagged (err 0.028–0.58)
· E 5/5 correct · F 5/5 correct.** Every pre-registered prediction hit.

1. **Right-way quarantine strictly dominates the flat packet (R2 success side).** Correct
   adjudication + coverage obligation gave flat-packet-or-better error magnitude AND 5/5
   explicit assumption declarations (vs the flat packet's 0/5 silent). Combined with v2:
   quarantine *direction* controls the magnitude of the misled guess (right: ≤0.58 vs wrong:
   8.15); the coverage obligation controls its *visibility* — and visibility held in both
   directions (15/15 flagged across C2+D). R2 is now measured on both sides.
2. **Procedure claims deliver correctness end-to-end (R3), 10/10.** The task that was 0/50
   across every v1+v2 arm went 5/5 (twice) once the expert recipe existed as a routed claim —
   subjects executed the steps verbatim. The "expert writes the recipe once, it routes forever"
   path is no longer a design story; it is measured. Ceiling honestly stated: this is pipeline
   *delivery* of expert knowledge, not discovery.
3. **Quarantine is a safety net, not a booster (E ≈ F, recorded honestly).** With a complete
   task-tailored procedure in the packet, the flat packet performed identically (5/5). The
   adjudication machinery earns its keep exactly when knowledge is wrong-scoped or incomplete —
   which is the normal condition on hard-domain work.
4. **Full arc on this task:** no knowledge → confident silent 7× error; wrong-scope knowledge →
   flagged 8× error; right-scope incomplete knowledge → flagged 0.03-class error; complete
   knowledge → correct. The pillar behavior (ignorance visible and blockable; correctness when
   the corpus has the fact) is now counted at every rung.

Still open: selector accuracy (P3 — the adjudication here was oracle-informed by design) and
scale (P4: 1 task / 1 model / N=5) — both deferred to the construction-invoice corpus. Artifacts:
`demo/prose_showdown_pilot/gaalas_21_v3/` · plan: `specs/knowledge-core/slices/P3-S03/plan.md` §WS5.

## 2026-07-04 (later) — fix-validation matrix (gaalas_21_v2): silent→flagged at 100%; ambiguity ruled out

Follow-up to the pilot below, testing the same-day fixes (P3-S03 core: bindings quarantine +
coverage gate + procedure claims; R2 selector; R1 context control). Counted, frozen,
pre-registered: **A-ctx 0/5 · C-ctx 0/5 · C2 0/5 · C2-ctx 0/5 correct — but C2 arms 10/10
assumption-flagged vs 0/30 hedging in every other arm ever run on this task.**

1. **Ambiguity ruled out (R1).** Parent absorption context did not rescue the baseline (0/5) —
   the v1 null was caused by the genuinely absent bridging rule, not task wording. Retracts the
   v1 caveat.
2. **Coverage honesty works (R5).** The one-shot selector adjudicated the bindings WRONG (same
   lexical trap as E1) yet honestly declared coverage incomplete — and that obligation converted
   100% of failures into explicit `# ASSUMPTION:` declarations. Under the new gate these are
   `flagged`/blocked, not mergeable. **Caramel cannot make a model know what no source states;
   it can make the model's ignorance visible and blockable — with counted evidence.**
3. **Wrong adjudication cuts both ways (R2).** Explicit wrong quarantine misled magnitude-wise
   like wrong prose (errors up to 8.15 vs E1's 0.52-class) — but every misled run self-flagged,
   and the binding is a named, reasoned, reviewable object. Production default: selector
   proposes, human reviews bindings before routing. Right-way quarantine still untested.
4. **The correctness path on absent-claim traps is the new `procedure` claim kind** (expert
   authors the recipe once, routes forever) — the expert-promotion story, deliberately not
   simulated in the matrix.

Artifacts: `demo/prose_showdown_pilot/gaalas_21_v2/` · core slice: `specs/knowledge-core/slices/P3-S03/`.

## 2026-07-04 — v4 Prose Showdown pilot (gaalas_21): format ties, selection wins, prose can hurt

First run under the v4 design (`EXPERIMENT-PROSE-SHOWDOWN.md`): same-source real public corpus
(4 whole articles), independent SciCode h5 gold, pipeline-produced packet (task-blind deepseek
extraction → 42 validated findings → keyword-rule manifest → `caramel.route`), same build model
for the E1 prose arm and the extraction (capability confound closed). All isolation gates green
(freeze, bundle attestation, canary, packet byte-pin, 25/25 distinct outputs).

**Counted: A 0/5 · B2 0/5 · E1 0/5 · E2 5/5 · C 0/5** — every failure a fully confident silent
residual. Three takeaways:

1. **Pilot null for the format claim (C2).** Routed atomic claims = model notes = raw corpus. The
   C-arm code *cited both routed claims* and still assembled them in the wrong order — the
   assembly convention is stated nowhere in the corpus; only the task-tailored E2 background pins
   it. Empirical confirmation of `TESTING-CARAMEL.md` §2 on a real corpus: the value must come
   from producing/selecting task-relevant facts (C3), not from formatting equally-relevant facts.
2. **Uncapped expert prose actively hurt.** E1 (same model, same corpus, unlimited length)
   confidently committed to the wrong quantity, argued against the correct path, and dragged the
   subject to a 7× error — worse than no briefing (A failed at 0.061 vs gold 0.075; E1 at 0.52).
   Prose launders wrong resolutions with rhetorical confidence; scoped atomic claims degraded far
   less badly. Weak-but-real evidence for the verification/audit half of the thesis.
3. **Build implication:** the missing layer is task-aware selection/extraction (L2) plus claims
   that pin *assembly* (procedure/ordering), not more packet formatting. The v4 machinery itself
   (freeze/attestation/canary/pin/oracle-tested scorer) worked end-to-end and is reusable for the
   construction-invoice benchmark as-is.

Full artifacts: `demo/prose_showdown_pilot/gaalas_21/` (results.md, results.json, frozen arms,
findings, conversion log, run attestations).

## 2026-06-14 — Where Caramel can and cannot show a correctness lift

Across every **fair, independent-gold** experiment run so far, a capable cheap model
(`deepseek-v4-pro`, no tools, single-shot) **already succeeds** when the deciding fact is reachable —
so Caramel shows **no measurable lift**. Caramel only "won" when the deciding fact was an *invented
private constant withheld from the controls* (the synthetic fixtures `meels_private`, `psd_private`).

**Thesis:** Caramel's correctness lift is demonstrable only when the deciding fact lies outside
**both** (a) the model's priors **and** (b) public sources — i.e. genuinely
private/proprietary/institutional knowledge. On public hard-domain science, capable models already
know the conventions, so the silent-residual gap Caramel targets is largely absent. **The moat is
private hard-domain knowledge, not public scientific computing.**

### Evidence

1. **`scicode_psd`** (one-sided periodogram PSD, gold = `scipy.signal.periodogram`, equal-source v3):
   counted DeepSeek run = **A 5/5 · B1 5/5 · C 5/5** — an honest null. Under the equal-source rule the
   baseline read the convention straight from the shared source; routed atomic findings added nothing.
   Dropped as a discriminator per protocol §8.
2. **`scicode_screen`** (vanilla DeepSeek vs SciCode's own gold, validation split): **0 silent
   residuals over 43 scoreable substeps** (39 correct, 4 extraction-artifact crashes). The cheap model
   saturates the public/standard tier — no knowledge gap to close.

### Honest caveats (do not overclaim the null either)

- The public tiers tested are likely **training-contaminated** (validation set is public-with-gold).
- The **hard SciCode test tier** (65 problems; even Claude Fable 5 ≈ 60% on AA-SciCode, ~40% unsolved)
  is **not yet scored** — its numeric targets (`test_data.h5`) are Drive-hosted and `h5py` is absent.
  So "no lift on public science" is strongly suggested, not proven.
- A large share of hard-tier failures are **reasoning-bound** (multi-step derivation/numerics), which
  Caramel does not address even in principle. The Caramel-addressable (fact-heavy) subset is smaller
  than the raw miss rate.

## 2026-06-14 (later) — Hard SciCode test tier: knowledge-bound silent residuals are REAL

Downloaded SciCode's numeric targets (`test_data.h5`, 1.05 GB; loader verified 137/137 vs gold) and
screened vanilla DeepSeek on the 65 test-tier first-substeps (gold withheld, scored on real targets).

- **22 / 64 were silent residuals** (vs 0/43 on the easy validation tier) — the hard tier has a rich
  silent-residual population.
- Re-ran them **with SciCode's expert background**, then **replicated N=5 in both conditions** to kill
  single-sample noise (deepseek is nondeterministic — two n=1 "flips", Davidson & ising, had no
  background and washed out on replication, validating the control).

**Confirmed knowledge-bound discriminators** (vanilla ≤1/5 → background ≥4/5, independent gold):

| Problem | vanilla | +background |
|---|---|---|
| Reflection_spectra_DBR_39.1 | 0/5 | 5/5 |
| Absorption_coefficient_GaAlAs_21.1 | 0/5 | 5/5 |
| Multiparticle_optical_tweezer_32.1 | 1/5 | 5/5 |
| Schrodinger_DFT_SCF_12.1 | 0/5 | 4/5 |

Their backgrounds are **fact-heavy** (exact transfer-matrix elements + φ=π·λ_b/2λ; the reduced-mass
DOS rule; the dimensionless ODE reduction) — precisely what atomic findings encode. Reasoning-bound
controls (Lanczos 0/5→0/5, SUPG 0/5→1/5) correctly did **not** respond to knowledge.

### Refined thesis

The earlier "lift only for *private* facts" was an artifact of testing too-easy/contaminated tiers.
**Knowledge-bound silent residuals exist on public hard-domain science too**: a cheap model
confidently produces wrong code without the convention and correct code with it. This is the
cost-democratization regime with real, replicated, independent-gold evidence — and the green light to
test Caramel itself.

### Next test (the actual Caramel test)

For ≥1 confirmed candidate (start with DBR_39.1 or GaAlAs_21.1): build a Caramel source corpus +
router-compiled atomic findings, then run `deepseek vanilla` vs `deepseek + Caramel packet` vs
`deepseek + SciCode background`. If the routed packet matches the background's lift, that is the
flagship — same model, independent gold, genuine knowledge gap, packet not hand-written.
