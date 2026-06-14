# MVP Experiment Candidates (v3)

Status: active queue
Created: 2026-06-14 (rewritten for the v3 equal-source four-arm protocol)

Protocol: `demo/EXPERIMENT-PROTOCOL.md` (four arms A / B1 / B2 / C; admission criteria 1-8).
Boundary law: `demo/ARM-C-PROMPT-BOUNDARY.md`.
Synthesis: `demo/MVP-EXPERIMENT-REPORT.md`.

The v1/v2 queue conflated "obscure physics" with "good discriminator." Under v3, a candidate is only
worth budget if it is **non-searchable, has a unique answer, fails silently, has a deterministic gold
scorer, turns on an exact local fact, and requires nontrivial use of the shared source** — ideally
one even detailed model-authored prose (B2) may miss or misassemble. The strongest candidates are
invented local conventions wrapped in realistic, messy source material: hidden from model priors, but
not hidden from the controls.

## Admission scorecard

`Y` = satisfied, `~` = partial/needs care, `N` = fails. Criteria from the protocol:
1 non-searchable . 2 unique-answer . 3 silent . 4 deterministic-gold . 5 convention-sensitive .
6 not-famous . 7 source-nontrivial . 8 B2-resistant.

| # | Candidate | Domain | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | Verdict |
|---|-----------|--------|---|---|---|---|---|---|---|---|---------|
| 1 | **Private MEELS conversion** | scientific computing / physics | Y | Y | Y | Y | Y | Y | N | N | **legacy canary only; not a v3 discriminator without source redesign** |
| 2 | **Clinical CrCl local protocol** | clinical scoring | Y | Y | Y | Y | Y | Y | ~ | ~ | built; re-evaluate under v3 source difficulty |
| 3 | **Private PSD normalization** | signal processing | Y | Y | Y | Y | Y | Y | ~ | ~ | built; re-evaluate under v3 source difficulty |
| 4 | **Bond accrual day-count variant** | financial regulation | Y | Y | Y | Y | Y | ~ | ~ | ~ | built; moderate discriminator if source remains nontrivial |
| 5 | Private split-step thermostat | scientific computing | Y | Y | Y | Y | Y | Y | ~ | N | built; NEGATIVE CONTROL |
| 6 | Haldane Hamiltonian convention | physics | N | N | Y | Y | Y | ~ | ~ | ~ | demote: searchable + gauge-equivalent; keep only with eigenvalue scorer |
| 7 | popPK / tobramycin plausibility bound | clinical pharmacology | ~ | Y | Y | ~ | Y | ~ | Y | Y | blocked on source re-verification |
| 8 | Surface Green's-function branch | physics | Y | ~ | Y | Y | Y | Y | ~ | ~ | v1: solved by vanilla; make less derivable |

---

## Scope of every built candidate (do not overclaim)

All built candidates are **claim class: fixture-verified local-protocol execution** (invented local
conventions; a pass is evidence about the pipeline, not external domain correctness) and **retrieval
level L0** (the manifest names the exact findings, so Arm C tests deterministic compilation, not
semantic retrieval). Each candidate is screened (Phase S vanilla-A) and then frozen (`freeze.py`)
before any counted Phase-E run. See `EXPERIMENT-PROTOCOL.md` §2 (ceiling), §3 (ladder), §5 (phases).

## Built / building

### 1. Private MEELS conversion — flagship (already built, retrofit to v2)

`demo/meels_private/`. Real loss-conversion shape, invented constants (`C=7.31`, `q0=2.5`,
`q_cut=0.17`), retarded sign, clip, no-normalization. Already `A 0/5 · B1 0/5 · C 5/5` under v1.
v2 retrofit: add **B2** (model writes detailed MEELS background from its own knowledge — predicted
fail, because the private constants are unknowable) and `results.json`. Strongest existing evidence.

### 2. Clinical CrCl local protocol — built this pass

`demo/clinical_crcl/`. Cockcroft-Gault creatinine clearance under a **fictional institutional
protocol** ("Meridian Health System"). The CG formula is public, but the *local protocol bundle* is
private and is the trap:

- three-way dosing-weight selection (actual if underweight; adjusted-body-weight with a `0.4` factor
  if `TBW > 1.25 * IBW`; ideal weight otherwise);
- serum-creatinine floor (`SCr` raised to `0.8 mg/dL` if below);
- a hard CrCl cap at `120 mL/min`.

Why it is the best clinical fit: this is the **headline "silent residual" pillar** — a wrong weight
rule produces a plausible CrCl that drives a materially wrong renal dose, and it runs and looks fine.
Grounded in a real, genuinely contested clinical convention (which weight to use in obesity), so the
*existence* of the trap is defensible; the exact thresholds are local, so B2 cannot guess them.
Real-world grounding: the actual-vs-ideal-vs-adjusted-weight controversy and the 0.4 adjustment
factor are well documented; institutions differ on SCr flooring and CrCl capping.

### 3. Private PSD normalization — built (`demo/psd_private/`)

A one-sided power spectral density over a periodic Hann window with a **private benchmark
normalization**: window-power normalization by `sum(w**2)` (not `sum(w)**2`, not `N`), the
one-sided factor-of-2 applied to all bins **except DC and Nyquist**, a `1/fs` density scaling, and a
private calibration gain `G = 1.37`. The factor-of-2 / DC-Nyquist handling and the window-norm choice
are the single most common silent PSD bug in practice. Unique answer, deterministic gold (numpy,
5 cases over even/odd N), B2-resistant on the private gain — self-test confirms a "perfect standard
conventions but no gain" implementation is still flagged (max_error 2.22).

### 4. Bond accrual day-count variant — built (`demo/bond_daycount/`)

Accrued interest on a note where the **day-count convention is the trap**: the private instrument
terms specify `30E/360 ISDA` last-day-of-month (last day of February → 30; the 31st → 30), which
differs from the more commonly-recalled `30/360 US` and from `ACT/365`. A model guessing `ACT/365` or
basic `30/360` produces a plausible accrued-interest number that is silently off. Unique answer,
deterministic gold (stdlib `datetime`, 6 cases over month-end/February). Self-test: ACT/365 and
30/360-US implementations are both flagged. **Moderate** discriminator — criterion 6/7 are `~` because
day-count conventions are public, so the local fact is the *selection*, not a private constant; B2
could land it by luck. Read B2's behaviour carefully.

### 5. Private split-step thermostat — built as NEGATIVE CONTROL (`demo/private_thermostat/`)

A scalar-thermostat substep with a symmetric half-kick / half-scale / half-kick ordering and a
`K=sum(v_i^2)` (no 1/2) kinetic-energy convention. Built to full v2 **deliberately as a weak
discriminator**: the deciding facts are derivable from general MD knowledge, not a private constant
(criterion 7 = N). v1 confirmed this — vanilla failed but sanitized prose solved it (a prose ceiling).
Retained because a `B1/B2 pass` here demonstrates the protocol is not rigged to always favour Arm C;
it shows the harness can tell B2-resistant traps (MEELS/clinical/PSD) apart from prose-soluble ones.

---

## Demoted / blocked (with reasons)

### 5. Private split-step thermostat — now built as a negative control
Moved to "Built" above. Local algorithmic convention (update order, half-step kinetic energy); v1 hit
a **prose ceiling**. Rather than discard it, it is built to full v2 as a negative control with a
re-specified B1, precisely to exercise the `B2 pass → not a discriminator` path (§7).

### 6. Haldane Hamiltonian convention — demoted
Two hard failures under v2: (1) **searchable** — it is a public SciCode problem, so a no-web control
is mandatory and we do not have one; (2) **gauge/convention-equivalent** — a different lattice-vector
or basis choice is a *valid* Haldane Hamiltonian (same eigenvalues, same Chern number), so the v1
exact-match scorer mislabels valid physics as `SILENT ERROR`. Keep only if rebuilt to score a
gauge-invariant (eigenvalues / Chern number) under a hard no-web control. Otherwise retire to "harness
wiring demo."

### 7. popPK / tobramycin plausibility bound
Conceptually the ideal silent residual (an implausible PK parameter converges and looks valid). Still
**blocked on source verification** — the underlying tobramycin/PKGPT evidence is too thin for a
decisive public demo. Do not flag as flagship until the source is re-verified.

### 8. Surface Green's-function retarded branch
Local, non-searchable, good silent failure (wrong quadratic root / advanced branch). But the v1
vanilla pilot **solved it** — the retarded branch is derivable from general physics for a strong
model. Re-admit only if made less derivable (local regularizer `eta`, private parameterization).

---

## SciCode mining note

The v1 queue leaned on SciCode subproblems (Haldane, LEG Dyson, MEELS, thermostats). Under v2 these
are weak by default: SciCode is **public and searchable**, so any pass is attribution-ambiguous
without a hard no-web control we do not yet have. Treat SciCode as a *shape library* — borrow the
function signature and domain, then replace the deciding constant/convention with a private one. That
is exactly how MEELS and the clinical CrCl candidate were constructed, and why they are admissible
where raw SciCode problems are not.
