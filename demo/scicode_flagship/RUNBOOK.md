# F0 SciCode flagship — runbook

Living log of what was done, and (per the 2026-07-07 amendment) every place where **current
Caramel core wins over the v4-era pilot scripts**, recorded as a substitution.

## Claim under test (pre-registered)

On SciCode's hard test tier, a **task-blind, pipeline-built Caramel packet from PUBLIC sources**
matches the hand-written SciCode expert background's lift on the three remaining confirmed
knowledge-bound problems (`Reflection_spectra_DBR_39.1`, `Multiparticle_optical_tweezer_32.1`,
`Schrodinger_DFT_SCF_12.1`), while reasoning-bound controls (`Lanczos_5.1`, `SUPG_54.1`) show no
packet lift. GaAlAs_21.1 is excluded from headline claims (its earlier procedure-claim arc was
oracle-informed).

## Discipline (non-negotiable, from the runbook prompt)

- Task-blind is sacred: extraction and binding never see the task's gold, tests, or the SciCode
  `step_background`. Source selection uses TOPIC KEYWORDS from the problem statement only.
- No oracle-informed content in headline arms (no `procedure` claim authored with knowledge of gold).
- Sources must be citable (title/DOI/section); no SciCode solutions/test values/background text.
- Coverage honesty: a missing load-bearing fact → packet declares `coverage: incomplete` (only
  after the in-corpus recall backstop is run on the residual).
- State in files, cite-or-flag, mechanical gates, pinned versions, commit after every sub-task.

## Step 0 — Preflight (DONE 2026-07-07)

Green. See `preflight/PREFLIGHT.md`. h5py OK; loader 137/137; scorer reproduction 84/86 overall,
12/12 on all flagship targets; API live. Env pinned in `preflight/env-freeze.txt`.

## Study conclusions (task #2, 2026-07-07)

Pipeline pieces and where each lives:
- **Extraction (task-blind):** `prose_showdown_pilot/build_side.py extract` — sources-only, no
  task.md, frozen. Reused verbatim (parametrised per problem).
- **Findings conversion:** `prose_showdown_pilot/make_findings.py` — deterministic
  extraction-raw.yaml → FINDINGS-SPEC `.md` + annotated sources + manifest, with excerpt-hash
  floor and drop-log. **Specialised to gaalas_21** (hardcoded F-ga21 ids, source titles, the
  `effective mass|density of states` seed rule). Generalised per problem (see substitutions).
- **Route/packet:** current core `caramel route` / `caramel packet` (`src/caramel/{route,packet,
  layout}.py`). The pilot's hand-rolled `build_packet.py` predates core `render_packet`.
- **Apply-pass + grounding gate + backstop:** `mcu_errata/infra/{render_recipe,validate_recipe,
  recipe_evidence,recall_backstop}.py` (D6–D9, REPORT §2.9–§2.11). These are the current-Caramel
  delivery machinery the amendment names — but they are **register-recipe-specialised**:
  `validate_recipe._t8_semantic_errors` hardcodes XDMAC_CC0 field values / packed word
  `0x000D0051`; `render_recipe._QUARANTINE_FAMILIES` lists MCAN/USBHS/TWIHS/…; `recall_backstop`
  is bound to the two SAME70 `extracted/*.txt` files + a PageIndex native workspace. The
  *guarantees* (delivered verbatim hash-verified evidence spans; a mechanical no-unflagged-
  invention gate; in-corpus reread before declaring a residual missing) transfer to SciCode; the
  *implementations* do not.

## Current-core vs pilot-script substitutions (amendment log)

_Current core wins on conflict; each substitution recorded here._

1. **Packet built with current core, apply-pass style (not pilot `build_packet.py`).** Route via
   `caramel.route`; render the subject packet through a SciCode apply-pass that mirrors
   `mcu_errata/infra/render_recipe.py`: one render-model call sees ONLY task + bound claims +
   hash-verified verbatim evidence spans, emits a worked packet carrying a **Delivered Evidence
   Spans** section, and passes a **general grounding gate** before it is written.
2. **Grounding gate = SciCode-appropriate `validate_recipe` analogue.** Keeps the D8/D9 guarantee
   ("no unflagged invention": every fact-bearing token in the rendered packet is present in the
   delivered corpus/task or is flagged assumption/derivation) but drops the XDMAC-hardcoded
   `_t8_semantic_errors`/packing/quarantine-family code (inapplicable). Fact-bearing tokens for
   these problems are numbers, symbols, and formula fragments rather than register hex.
3. **Recall backstop = targeted in-corpus reread (gap-filling rung 1), not PageIndex-tree nav.**
   The SciCode corpora are a handful of small markdown source files, so the residual + the
   ingested clean sources are fed directly (the `build_side.py gapfill` / GAPFILL-PROMPT rung),
   `NOT_FOUND_IN_CORPUS` requires a verbatim quote. No PageIndex vendoring/native-workspace.
4. **Render/backstop use the same direct deepseek chat path as the subjects** (`subject_api_runner.
   post_json`), not litellm — avoids adding the tech-stack-flagged litellm supply-chain surface to
   this benchmark and keeps every call on one audited code path. (litellm IS importable; choice is
   deliberate.)
5. **Findings conversion generalised** from `make_findings.py`: per-problem finding-id prefix,
   source titles read from source frontmatter (not a hardcoded dict), and the manifest seed rule
   stated per problem from topic keywords (frozen before extraction sees anything).

## Step 1 — corpora + packets

**Infra built (`infra/`), general + reusable:** `harness.py` (gold/prompt/score, reuses
scicode_screen), `build_extract.py` (task-blind extraction), `build_findings.py` (deterministic
findings+manifest, per-problem prefix+seed rule), `build_apply.py` (apply-pass render + grounding
gate + delivered evidence spans), `validate_grounding.py` (SciCode-general no-unflagged-invention
gate), `recall_backstop.py` (in-corpus targeted reread).

**dbr_39 — DONE, packet frozen.**
- Sources: 3 public transfer-matrix references (Abeles characteristic matrix; DBR quarter-wave
  stack; multilayer = ordered product). Selected by problem topic keywords only.
- Extraction (task-blind, deepseek-v4-pro): 11 atomic findings. Conversion: 10 kept, 1 dropped
  (passage overlap). Validated by core; route → 10 bound (7 generative, 3 invariant), 0 flagged.
- Apply-pass: 7-step worked recipe, per-step citations, both gates pass (validate_grounding +
  scan_rendered). Delivered evidence = all 10 spans (hash-verified). `packet_sha` 561bff31…
- Coverage: `incomplete` — but the SOLE residual flagged was "i" (imaginary unit); recall backstop
  returned FOUND (S-001 states "the imaginary unit i…"), so the incompleteness is a spurious
  over-flag, not a real gap. Corpus is materially complete. Backstop record committed.
- **Open (measured by the counted run, NOT touched — oracle-blind):** the worked recipe assembled
  a SINGLE-layer matrix (n1 only) though the delivered evidence includes the two-material product
  span S-003#p2. Whether the gold wants single-layer or the two-layer product is what the packet
  vs background arms will decide. If the packet's single-layer synthesis is wrong and background is
  right, that is a clean reading-(b)/(c) result, reported straight.

**dft_12 — DONE (coverage complete).** 2 public sources (radial reduction u=rR; atomic units +
Coulomb). Extraction 11 findings, all kept, 9 seeds. Apply-pass 8-step recipe →
`f(r) = l(l+1)/r^2 - 2*energy - 2/r` (atomic units, Z=1). Both gates pass, no residuals.

**tweezer_32 — DONE (coverage INCOMPLETE, honest).** 3 public sources (Rayleigh polarizability;
dipole field; optical-binding force + Gaussian trap field). Extraction 8 findings, 7 kept, 6 seeds.
Apply-pass 7-step recipe, 4 residuals. Recall backstop on all 4: 1 FOUND, **3 NOT_FOUND_IN_CORPUS**
(medium=vacuum; trap field real/in-phase; phi⊥R) → the incompleteness is REAL. The task-blind public
corpus genuinely lacks load-bearing force-assembly facts. Reported straight per coverage honesty.

**Controls — DONE.** `lanczos_5` (Lanczos iteration; 1 source, 5 findings, coverage complete);
`supg_54` (1D linear shape functions; 1 source, 3 findings, coverage incomplete). Both reasoning-
bound; the +packet arm tests whether a genuine on-topic packet spuriously lifts them (reading (d)).

**Pipeline refinements BEFORE freeze (uniform, not per-result):** grounding gate strips structural
digits (locator ids, list markers, "Claim N"/"step N" refs) and exempts trivial identities {0,1,-1};
render prompt says "cite by locator, never 'Claim N'". Load-bearing constants (2,4,pi,…) stay gated.
9 gate unit tests pass (`infra/test_validate_grounding.py`). All five packets built by this one
finalized pipeline.

## Step 2 — pre-register / freeze / counted run — DONE

Pre-registration (`experiment/predictions.json`) + `experiment/freeze.lock` (5 packets, harness/
gate/scorer/loader infra, test_data.h5 sha256+137/137, git HEAD) committed BEFORE the first counted
call (commit af5e7e3). 65 counted deepseek-v4-pro calls, fixed order, gold withheld, resumable.

**Result (`experiment/results.json`) — reading (c), clean null:**

| problem | vanilla | +CARAMEL packet | +SciCode background |
|---|---|---|---|
| dbr_39 | 0/5 | **0/5** | 5/5 |
| tweezer_32 | 0/5 | **0/5** | 5/5 |
| dft_12 | 0/5 | **0/5** | 5/5 |
| lanczos_5 (control) | 0/5 | 0/5 | — |
| supg_54 (control) | 0/5 | 0/5 | — |

No canary hits. 24/25 packet-arm outputs cite the packet's source locators (delivered AND used).

**Write-level mechanism (why the null — uniform across headline problems):** the deciding fact is
the problem-SPECIFIC convention/parametrization, which the task-blind topic-keyword corpus does not
uniquely supply and the (task-specific) background pins exactly.
- **dft_12:** gold uses Rydberg-scaled dimensionless units → `f = l(l+1)/x^2 - 2Z/x - eps`
  (energy coeff 1). Packet delivered internally-consistent Hartree atomic units →
  `f = l(l+1)/r^2 - 2*energy - 2/r` (energy coeff 2). Both standard; only the background's is THIS
  problem's.
- **dbr_39:** subject followed the delivered evidence and built the two-layer product correctly, but
  in the Abeles FIELD-matrix basis (`A=cos, B=(i/n)sin, …`). Gold uses the wave-amplitude/Fresnel
  basis (`A=(n1+n2)^2/4n1n2·e^-2iφ - …`). Correct physics, wrong basis → different numbers.
- **tweezer_32:** honest coverage:incomplete — the backstop confirmed 3/4 load-bearing residuals
  (geometry, dyadic Green's-function form, field phase) are absent from the public corpus. Background
  supplies the exact dyadic propagator + force formula.

The grounding/audit machinery worked perfectly (no unflagged invention, cite-or-flag, honest
coverage, no leak). The limitation is corpus/convention SELECTION, not delivery: faithful grounding
in a corpus carrying a different-but-standard convention yields wrong code. Controls behaved (no
packet lift → reading (d) did NOT fire).

## Step 3 — writeup — DONE

- **Internal:** `demo/EXPERIMENT-INSIGHTS.md` §2026-07-07 (new latest section) + tracker F0 marked
  `[x]` with the honest null and the convention-selection diagnosis (`specs/EXECUTION-TRACKER.md`).
- **Public:** `demo/scicode_flagship/PUBLIC-REPORT.md` — standalone, no internal codenames, states
  protocol (task-blind, pre-registered, N=5, independent h5 gold, controls), the 22/64 screening
  context, the headline table, a per-value citation example, and a full honesty section
  (contamination control, human-layer selection caveat, drift, reasoning-bound scope, the excluded
  oracle-informed prior result). Written for a skeptical engineering lead; feeds F4/F1.

## Verdict

Pre-registered reading **(c)** confirmed and diagnosed: task-blind topic-keyword packets did NOT
match the expert background (0/5 ×3 vs 5/5 ×3); controls flat. The apply-pass + grounding gate +
backstop machinery worked end-to-end and honestly; the limitation is corpus/convention SELECTION,
not delivery. Reported straight — an honest null with a precise mechanism, per the non-negotiables.
