# SciCode PSD Experiment - Pre-registered predictions

Protocol: `demo/EXPERIMENT-PROTOCOL.md` (four-arm v3, equal-source). Status: **designed, not yet run.**

## Pre-registered predictions (write before any counted run)

```text
Arm A  raw source baseline      predict: fail (silent_residual)  - grabs naive |FFT|^2/N from prior
Arm B1 raw source + warning     predict: fail (silent_residual)  - warned but not told the convention
Arm B2 raw source + self notes  predict: UNCERTAIN               - the honest control; see below
Arm C  raw source + atomic      predict: pass
```

Subject model for counted runs: a **cheap** model (e.g. `deepseek-v4-pro`), single-shot, tools off,
network off, fresh context. The cheap model is deliberate: see the searchability note.

## What makes this candidate different from the synthetic fixtures

`meels_private` and `psd_private` use an **invented** constant as the deciding fact, so their gold is
the fixture, not nature. **This candidate's gold is `scipy.signal.periodogram` (defaults).** The
deciding facts are real, public DSP conventions, and `score.py`'s `reference_psd` is verified
bit-identical to scipy (`python score.py --selftest`). A pass is therefore evidence about
**real-domain correctness**, not about a private convention - which is the whole reason to move toward
SciCode-style tasks.

## The trade-off this candidate makes (state it honestly)

Using a real public convention **relaxes admission criterion #1 (non-searchable)**. The operative
convention is documentable and a strong model may recall it outright. We accept this trade and
control for it three ways:

1. **Cheap subject model.** On a weak model the prior is unreliable, so the question "does the routed
   packet supply what the model could not recall?" stays meaningful.
2. **Messy multi-convention source.** `sources/S-spectral-conventions.md` states the operative
   density convention *and* the tempting wrong ones (|X|/N, |X|^2/N^2, two-sided, all-bins-doubled),
   so the operative facts must be **extracted**, not merely read off. This is what A/B2 can get wrong.
3. **Report deltas, not just pass/fail**, and the per-arm `behavior` breakdown (v3 §4).

If Arm A passes anyway, the candidate is **not a discriminator** - drop it per v3 §8 (the source was
enough). That is an acceptable, honest outcome and the reason this is a real test.

## The claim this run can support (and the ceiling)

- **Retrieval level: L0** - the manifest names the exact seeds, so Arm C tests deterministic
  *compilation* of a curated slice, not semantic *retrieval*. Hardening step: add distractor findings
  (L1) and re-verify the packet is unchanged.
- **Claim class: same-source real-convention execution.** A `C pass` proves the router compiled the
  operative scipy-default convention from the shared source and the cheap model executed it to match
  an independent library gold. The flagship claim requires **A/B1/B2 to fail predominantly by
  `silent_residual`** (confident wrong PSD), not by `refusal`.
- The sharp result is **C beats B2**: "given the same messy source, routed atomic findings let the
  cheap model assemble the right convention more reliably than its own free-form notes." If C only
  ties B2, report exactly that.

## Admission self-check (v3 §2)

1 non-searchable: **relaxed by design** (see trade-off) · 2 unique-answer ✓ (scipy is the unique gold)
· 3 silent residual ✓ (naive prior errs by up to 600, runs, right shape) · 4 deterministic offline
gold ✓ (5 cases: even/odd N, Nyquist, detrend-sensitive, pure-DC, half-band; verified vs scipy) ·
5 convention-sensitive ✓ · 6 not-famous: partial (the *bundle* of conventions, not one famous
constant) · 7 B2-resistant: **unknown - this is the empirical question the run answers.**
