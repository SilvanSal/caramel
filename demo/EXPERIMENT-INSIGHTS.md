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

### Next test (in progress)

Chase the hard test tier: obtain `test_data.h5` + `h5py`, screen cheap DeepSeek for **fact-heavy**
silent residuals (check each `step_background`: facts = Caramel target, derivation = not). If a real
knowledge-bound silent residual exists, run `deepseek alone` vs `deepseek + Caramel packet` vs a
frontier model. If the hard tier also yields no fact-heavy silent residuals, pivot to a
private-but-real-gold candidate (real institutional protocol as gold).
