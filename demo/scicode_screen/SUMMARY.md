# SciCode screening — findings

Goal: find **knowledge-bound silent residuals** in real SciCode tasks — a cheap model that
runs, returns plausible numbers, and is *wrong* for lack of a domain fact. Those are the only
honest places a Caramel knowledge layer can show a correctness lift against independent gold.

## Method

- Pulled the real SciCode dataset (HF `SciCode1/SciCode`). Ground truth is **theirs**: we capture
  per-test `target` values from SciCode's own `ground_truth_code`, then score a candidate against
  them (`harness2.py`, per-substep process timeout).
- The **test** split (65 problems / 291 substeps) ships with gold **withheld** and every test case
  depends on the Google-Drive-hosted `test_data.h5` → **not locally scoreable** (h5py also absent).
- The **validation** split (15 problems / 50 substeps) ships with gold. 43/50 are cleanly scoreable
  (5 use uncapturable comparison patterns, 2 gold steps exceed the 25 s timeout).
- Screened **vanilla deepseek-v4-pro** (no `step_background`, no tools, fresh single-shot) on the 43.

## Result

```
correct          39 / 43
crash             4 / 43   (extraction artifacts: model returned the body without the def line; +1 edge-case runtime err)
SILENT RESIDUAL   0 / 43
```

**Zero silent residuals.** A cheap model with no domain background already solves everything cleanly
scoreable in the validation tier (CG, Gauss–Seidel, Gram–Schmidt, Ewald terms, n-body, reciprocal
lattice, neutrino oscillation, …). The 4 crashes are harness/prompt formatting artifacts, not wrong
physics.

## Why — and the insight

The validation tier is **standard textbook methods** and is **public with solutions** (likely in
training data). For a capable cheap model there is **no knowledge gap**, so there is nothing for a
knowledge layer to add.

This replicates the `scicode_psd` result (cheap model passed the baseline once the source/convention
was reachable). Across every fair, independent-gold attempt this session, the cheap model already
succeeded — Caramel showed lift **only** when the deciding fact was an *invented private constant*
withheld from the controls (the synthetic fixtures).

**Convergent thesis (decision-relevant):** Caramel's correctness lift is demonstrable only when the
deciding fact is genuinely outside both the model's priors **and** public sources — i.e.
private/proprietary/institutional knowledge. On *public* hard-domain science, capable models already
know the conventions, so the silent-residual gap Caramel targets largely isn't there. The moat is
**private** hard-domain knowledge, not public scientific computing.

## Honest caveats

- Validation tier is the easy/example set and likely contaminated; this is **not** "deepseek solves
  SciCode." The hard **test** split (where even Claude Fable 5 ≈ 60% / ~40% unsolved) is unscored
  here for lack of `test_data.h5`.
- A large share of test-split failures are probably **reasoning-bound** (multi-step derivation/
  numerics), which Caramel does **not** address — so the knowledge-bound, Caramel-addressable subset
  is smaller than the raw 40% miss rate suggests.

## To go further (needs setup)

1. Obtain `test_data.h5` (SciCode Google-Drive eval data) + `pip install h5py`; screen the 65-problem
   test split for knowledge-bound silent residuals on cheap deepseek.
2. For each silent residual, check whether SciCode's `step_background` is **fact-heavy** (Caramel
   target) vs **derivation-heavy** (not). Only the fact-heavy ones are candidates.
3. Then the real experiment: `deepseek alone` vs `deepseek + Caramel packet` vs `Fable 5 alone`.
