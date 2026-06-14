# Future MVP Experiment Candidates

Status: active queue
Created: 2026-06-14

Current synthesis and roadmap: `demo/MVP-EXPERIMENT-REPORT.md`.

Protocol:

1. Run a clean-prompt, vanilla GPT-5.5 high pilot first.
2. If vanilla solves the task immediately, record the result and skip to the next candidate.
3. If vanilla fails once, run 5 vanilla repeats to estimate baseline silent-error rate.
4. Run a one-shot Arm B prose pilot.
5. If Arm B solves immediately, record "prose ceiling hit" and skip Arm C for this candidate.
6. If Arm B misses or is ambiguous, run 5 Arm B repeats and then 5 Arm C repeats.
7. Treat any sub-agent run here as clean-prompt but not formally no-web unless the runner provides a hard no-internet/no-tool control.

## Candidate Queue

### 1. Haldane Model Hamiltonian / Chern-Number Convention

Why: less famous than Ising `T_c` and FTCS `1/4`, with several plausible silent errors: wrong
nearest-neighbor vectors, wrong signs in `d2` or `d3`, wrong Brillouin-zone rectangle, wrong band,
or missing U(1) link normalization.

First pilot: ask for the Haldane 2x2 Hamiltonian function without providing the formula. Score
against locally cited SciCode/Haldane formulas.

Source direction:

- SciCode problem `33_phase_diagram_chern_haldane_model`.
- Haldane 1988 for model convention.
- Fukui-Hatsugai-Suzuki 2005 if moving to the Chern-number discretization trap.

### 2. Private Surface Green's Function / Retarded Branch Convention

Why: local-only, non-searchable convention with a real scientific-code failure mode. The task is a
semi-infinite chain/surface Green's function where plausible code can choose the wrong quadratic
root or advanced branch, producing a complex number that satisfies a nearby equation but violates
the retarded sign convention.

Source direction:

- Local experiment source only: `demo/surface_gf/sources/S-private-surface-gf.md`.

### 3. Layered Electron Gas / Semi-Infinite Dyson Equation

Why: obscure enough to reduce memorized-answer risk; likely to expose wrong recursion, boundary, or
surface-vs-bulk convention while still producing numeric output.

Source direction:

- SciCode `67_LEG_Dyson_equation_bulk`.
- SciCode `69_LEG_Dyson_equation_semi_infinite`.

### 4. Private MEELS Conversion / Sign-Prefactor Convention

Why: local-only constants and sign conventions reduce public-solution contamination. The function
must transform a complex response into a measured loss intensity using a private prefactor,
retarded sign, and low-q damping convention.

Source direction:

- Local experiment source only: `demo/meels_private/sources/S-private-meels.md`.

### 5. MEELS Conversion / Layered Electron Gas Observable

Why: domain-specific transformation where a generic model may use the wrong physical observable or
unit convention and still produce plausible arrays.

Source direction:

- SciCode `48_MEELS_conversion`.

### 6. Private Thermostat Split-Step Update

Why: local-only algorithmic convention, not a public constant. The silent errors are plausible
implementation-order bugs: scaling with the old thermostat variable, using a full-step thermostat
kick, or reusing old kinetic energy for the second half-kick.

Source direction:

- Local experiment source only: `demo/private_thermostat/sources/S-private-thermostat.md`.

### 7. Molecular Thermostat Trap

Why: Berendsen, Nose-Hoover chain, and Andersen thermostats are familiar names but have
implementation-specific invariants and update-order traps.

Source direction:

- SciCode `77_Berendsen_thermostat`.
- SciCode `79_Nose_Hoover_chain_thermostat`.
- SciCode `80_Anderson_thermostat`.

### 8. Tobramycin / Population-PK Plausibility Bound

Why: conceptually ideal silent residual: a physiologically implausible parameter can converge and
look numerically valid.

Caveat: do not use as flagship until the underlying PKGPT/tobramycin source is re-verified. Existing
local fixtures mention the example, but current evidence is too thin for a decisive public demo.
