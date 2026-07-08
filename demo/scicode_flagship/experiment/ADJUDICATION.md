# F0-C — Per-problem convention adjudication (Step 1)

_Committed **before** any new packet is built or re-rendered (F0-C Step-1 discipline)._

Follow-up to the F0 null (see `RUNBOOK.md` §"Write-level mechanism"). The F0 null diagnosis
was "corpus/convention SELECTION, not delivery." This document adjudicates, **per problem and on
the task statement alone**, whether the deciding convention is **PINNED** by the task text (so a
task-conditioned re-selection among already-extracted findings could reach it) or **UNDERDETERMINED**
(the task does not declare it; only the task-specific background pins it).

## Evidence discipline (what this adjudication is allowed to see)

- **Allowed:** the task's `step_description_prompt` (desc), `function_header`, `return_line`, and
  `required_dependencies` — i.e. exactly the text a subject sees in the vanilla arm. Plus this
  project's own already-extracted findings/sources and the F0 RUNBOOK diagnosis (my own prior record).
- **Off-limits (unchanged):** SciCode gold (`test_data.h5`), test cases, and `step_background`.
  No new sources. The task-text fields quoted below were extracted with `background`/`test_cases`
  deliberately omitted (`experiment/adjudication-tasktext.json`).

The classification key: a convention is **PINNED** iff the task's declared units / function
signature / variable semantics force *one* convention that a competent domain reader would adopt
without gold. Otherwise **UNDERDETERMINED**.

---

## dbr_39.1 — `matrix_elements(lambda_in, lambda_b, n1, n2)`

**Deciding convention (from F0 diagnosis):** which 2×2 formalism — the **Abelès characteristic
(field) matrix** basis (`A=cos φ, B=(i/η)sin φ, C=iη sin φ, D=cos φ`; the corpus/packet choice) vs
the **wave-amplitude / Fresnel transfer-matrix** basis (`A=(n1+n2)²/4n1n2·e^-2iφ − …`; the gold's).

**Task convention-pinning evidence (quoted):**
- desc: *"…calculate the phase shift φ … and therefore the propagate matrix. The output should be a
  tuple of the matrix element (A,B,C,D)."*
- header: *"matrix (2 by 2 numpy array containing 4 complex numbers): Matrix used in the calculation
  of the transmission coefficient."*
- signature: takes both `n1` and `n2`, returns one 2×2 for the quarter-wave pair.

**Adjudication: UNDERDETERMINED.**
The task names the elements `(A,B,C,D)`, a "propagate matrix", and its role ("used in the calculation
of the transmission coefficient"), but it **never names the formalism** and gives **no element
formula**. Both standard DBR formalisms produce an `(A,B,C,D)` 2×2 "used to calculate the transmission
coefficient." If anything the most literal reading — *"the characteristic matrix used to calculate the
transmission coefficient"* — matches the **Abelès** basis, i.e. the basis the packet already used
(and which scored 0/5). The gold silently adopts the **other** standard basis (amplitude/Fresnel),
which the task text does not force. **No task-conditioned re-selection can reach the gold basis**: the
entire extracted corpus (F-dbr-001…011, all cited to S-001/S-002/S-003) is uniformly Abelès —
there is no amplitude/Fresnel finding to select, and no new sources are permitted. → **No rerun;
benchmark-design finding.**

## dft_12.1 — `f_Schrod(energy, l, r_grid)`

**Deciding convention (from F0 diagnosis):** the energy/length non-dimensionalization — **Hartree
atomic units** (`f = l(l+1)/r² − 2·energy − 2/r`, energy-coeff 2; the corpus/packet choice) vs
**Rydberg-scaled units** (`f = l(l+1)/x² − 2Z/x − eps`, energy-coeff 1; the gold's).

**Task convention-pinning evidence (quoted):**
- desc: *"…the Schrodinger equation of the form: (−ℏ²/2m ∇² − Ze²/4πε₀r)ψ(r)=Eψ(r). … rewrite … in
  the form u''(r) = f(r)u(r). The radii r_grid, energy energy and angular momentum quantum number l
  will be given as input. Use Z=1 in this step."*
- header: *"energy: a float"*, *"r_grid: the radial grid; a 1D array of float"*, *"f_r: a 1D array of
  float"* — **no unit declared** on any input or output.

**Adjudication: UNDERDETERMINED.**
The task writes the Hamiltonian in **fully dimensional** form (ℏ, m, e, ε₀ all explicit) and asks to
rewrite it to the `u''=f·u` form, but it **declares no unit** for `energy` or `r_grid`. Rewriting the
given equation requires choosing a non-dimensionalization the task does not specify. The *most literal*
choice — set the shown constants ℏ=m=e=4πε₀=1 (Hartree atomic units) — yields the energy-coeff-**2**
form, i.e. the packet's already-delivered answer (0/5); the gold instead uses the Rydberg-scaled
coeff-**1** form. The corpus is uniformly atomic-units: F-dft-003 keeps `2m/ℏ²` symbolic (convention-
neutral) but has **no Rydberg specialization**, and F-dft-006/007/010 hard-set atomic units.
**No task-conditioned re-selection can reach the gold's Rydberg convention** (no Rydberg finding exists;
no new sources). → **No rerun; benchmark-design finding.**

## tweezer_32.1 — `binding_force(P, phi, R, l, w, a, n)`

**Deciding convention (from F0 diagnosis + packet inspection):** the dipole-field geometry used to
assemble the binding force — the **φ⊥R special case** (closed-form `E_perp`, S-002#p2 / F-twz-004;
the packet's selection) vs the **general dipole (dyadic) field** valid for arbitrary polarization
angle (S-002#p1 / F-twz-003; already extracted, delivered, but **not used** by the render).

**Task convention-pinning evidence (quoted):**
- signature/variable semantics: *"phi : float — Polarization direction of the optical traps."* and
  *"R : float — Distance between the trapped nanospheres."* — `phi` and `R` are **independent free
  inputs**; the task nowhere constrains `phi ⟂ R`.
- desc: *"Two linearly polarized optical traps with the same polarization direction are separated by
  a distance R … the optical binding force is the interaction between the induced dipole of one
  nanosphere and the electric field produced by the other induced dipole."*

**Adjudication: PINNED (partial).**
The function signature declares `phi` as a **free polarization angle**, which forces the solution to
be **general in the polarization–separation geometry**. The packet's first-pass selection specialized
to `phi ⟂ R` (S-002#p2, the convenient parallel-component closed form) — a convention the task does
**not** force and which its free-`phi` signature contradicts. Unlike dbr/dft, the gold-appropriate
alternative is **already in the corpus**: the general dyadic dipole field S-002#p1 (F-twz-003), the
gradient force S-003#p1 (F-twz-005), and the binding-force assembly S-003#p4 (F-twz-008) are all
extracted and delivered. So a **task-conditioned re-selection is available** and is exactly the F0-C
convention-SELECTION test. → **Rerun as `+CARAMEL-tc`, N=5.**

### Named, cited binding rationale (task-conditioned selection)

- **BR-twz-tc-1 (de-select F-twz-004 / S-002#p2):** The task signature declares `phi` a free
  polarization direction and `R` a free distance (variable semantics, header). S-002#p2 is explicitly
  scoped "for two dipoles whose moments are aligned **perpendicular to** the separation vector R" — a
  special case (phi=90°) that does not hold for general `phi`. Task-conditioned selection therefore
  **excludes** F-twz-004 as inapplicable to the general task.
- **BR-twz-tc-2 (retain F-twz-003 / S-002#p1 as the field law):** the general dyadic dipole field
  `E_dip(R)` (S-002#p1) is valid for arbitrary dipole orientation and is the task-appropriate field to
  project onto the polarization direction `phi`. Retained.
- **BR-twz-tc-3 (retain F-twz-005 / S-003#p1 gradient force + F-twz-008 / S-003#p4 assembly, and
  F-twz-001/006/007 for α, I₀, |E_trap|²):** unchanged; these are geometry-independent.
- **Residual (honest):** two assumptions remain **unpinned by task or corpus** — surrounding
  medium = vacuum (weakly consistent with `from scipy.constants import epsilon_0, c` in the deps) and
  the trap field being real/in-phase at the particle positions. These are recorded as assumptions in
  the re-rendered packet; they are *not* resolved by task-conditioning. If they are load-bearing, the
  rerun lands on reading (b).

Selection is encoded as `tweezer_32/manifests/slice-tc.md` (seeds identical to `slice.md` minus
F-twz-004). No new sources; no gold access.

---

## Summary

| problem | deciding convention | task pins it? | gold-aligned finding in corpus? | decision |
|---|---|---|---|---|
| dbr_39.1 | Abelès vs amplitude/Fresnel 2×2 basis | **no** (formalism unnamed; literal read → Abelès = packet) | no (corpus uniformly Abelès) | UNDERDETERMINED — no rerun |
| dft_12.1 | Hartree vs Rydberg units | **no** (no unit declared; literal read → atomic = packet) | no (corpus uniformly atomic) | UNDERDETERMINED — no rerun |
| tweezer_32.1 | φ⊥R special case vs general dyadic | **partial** (free-`phi` signature forces general) | **yes** (S-002#p1 extracted & delivered, unused) | **PINNED — rerun +CARAMEL-tc N=5** |

**Counted-call budget:** 1 PINNED problem × N=5 = **5 of 15 authorized**. dbr/dft consume 0.

**Pre-registered readings for the `+CARAMEL-tc` arm (tweezer_32 only):**
- **(a)** ≥4/5 → the F0 null was convention-**SELECTION**; task-conditioning recovers it; thesis
  intact; G1 trigger-rule #1 (bind the task-declared convention at compile time) measured positive.
- **(partial)** 2–3/5 → selection helps but does not fully recover; report as partial, inspect.
- **(b)** ≤1/5 → the null is **deeper than selection** (the residual medium/phase assumptions and/or
  the general-dyadic force projection, not the φ⟂R choice, are load-bearing); diff the re-bound
  packet vs the SciCode background content **line by line** and report.

Two UNDERDETERMINED problems (dbr_39.1, dft_12.1) are recorded as a **benchmark-design finding** for
the public report's honesty section: SciCode's gold silently adopts a specific standard convention
that the task statement leaves under-determined and that only the expert background pins — so a
task-blind system cannot tie on these two without either the background or a lucky convention match,
**regardless of delivery quality.**
