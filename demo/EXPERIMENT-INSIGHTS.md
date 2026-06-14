# Experiment insights (running)

Decision-relevant findings from the MVP discriminator experiments. Updated as evidence lands.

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
