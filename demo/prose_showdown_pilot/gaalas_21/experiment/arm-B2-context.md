# Arm B2 context (model-authored notes, same-source; generated, frozen)

Generated: 2026-07-03T22:49:22.463736+00:00  model: deepseek-v4-pro
Meta-prompt: _protocol/B2-PROMPT.md (verbatim)
Input: task.md + frozen sources/*.md. Never edited after generation.

----- BEGIN MODEL OUTPUT -----
## Background Notes — DOS relative effective mass for AlGaAs (SciCode 21.1)

### 1. What is being asked

The task is to compute the **density-of-states (DOS) relative effective mass** \( m_r \) of \( \mathrm{Al}_x\mathrm{Ga}_{1-x}\mathrm{As} \). The value is unitless when expressed as a fraction of the electron rest mass \( m_0 \). The function signature is:

```python
def m_eff(x, m0):
    # x: Al mole fraction (0 <= x <= 1)
    # m0: electron rest mass (default 1.0 to get dimensionless ratio)
    ...
```

The required output is the **DOS effective mass**, not the reduced effective mass from optical-transition theory.

---

### 2. What “DOS effective mass” means in a multi-band semiconductor

For a single parabolic band, the spherically averaged density of states per unit energy is

\[
\rho(E) = \frac{1}{2\pi^2}\left(\frac{2m^*}{\hbar^2}\right)^{3/2} \sqrt{E - E_0}
\]

If there are \( N \) equivalent valleys, an overall conduction-band DOS effective mass is

\[
m_{\text{e},\text{dos}}^* = N^{2/3} m_{\text{single valley}}^*
\]

For the valence band, **heavy holes (hh)** and **light holes (lh)** are degenerate at the zone centre, and the combined DOS effective mass is computed by adding their contributions in the \( m^{3/2} \) space:

\[
m_{\text{h},\text{dos}}^* = \left( m_{\text{hh}}^{3/2} + m_{\text{lh}}^{3/2} \right)^{2/3}
\]

This formula appears explicitly in **source S-002** (equation 12-17). The task instructions *say* “Take in the functions of the corresponding effective masses in the table,” but the only table-like data provided are the compositional formulas:

- \( m_e = (0.0637 + 0.083 x) m_0 \)
- \( m_{lh} = (0.087 + 0.063 x) m_0 \)
- \( m_{hh} = (0.50 + 0.29 x) m_0 \)

There is **no separate “hole DOS effective mass” formula given**. The only sensible interpretation in light of the source materials (especially S-002) is:

1. Use the three composition-dependent masses as the band-edge curvature masses.
2. Combine the two hole masses using the standard \( m^{3/2} \) rule to obtain the valence-band DOS effective mass.
3. Compute the **overall relative DOS effective mass** \( m_r \). But what exactly is meant by “DOS relative effective mass” for the whole material?

---

### 3. Interpreting “\( m_r \)” — the likely definition

In the scientific literature, the DOS effective mass of a semiconductor enters formulas for, e.g., the joint density of states for optical transitions (**source S-001**, equation 13-17):

\[
\rho(\nu) = \frac{4\pi (2m_r^*)^{3/2}}{h^3} (h\nu - E_g)^{1/2}
\]

where \( m_r^* \) is the **reduced effective mass**:

\[
m_r^* = \frac{m_e^* m_h^*}{m_e^* + m_h^*}
\tag{13-15}
\]

However, the task explicitly asks for “DOS relative effective mass \( m_r \)” and the input masses are \( m_e, m_{hh}, m_{lh} \) — three numbers. The reduced mass formula only uses **one** hole mass.

**But the word “unitless” and the phrase “relative” point to a different convention:**
In many semiconductor handbooks, the **DOS effective mass** for the whole band structure (sometimes called “reduced DOS effective mass”) is defined as

\[
m_r = \left( m_{\text{e,dos}}^* \, m_{\text{h,dos}}^* \right)^{1/2}
\!\Big/ m_0
\quad\text{or}\quad
m_r = \left( \frac{1}{m_{\text{e,dos}}^*} + \frac{1}{m_{\text{h,dos}}^*} \right)^{-1} \!\Big/ m_0
\]

Given the family of source documents, the **reduced** form (harmonic mean) is most plausible ***if*** this were an optical-properties calculation. But the task says “DOS relative effective mass” and explicitly lists three input masses.

**Important nuance:** Some textbooks define a “DOS relative effective mass” for the joint density of states by still using the reduced mass formula, but with \( m_h^* \) taken as the **DOS effective mass of the valence band** — i.e. the combined hh + lh mass from equation (12-17). So the chain would be:

1. Compute valence-band DOS effective mass:  
   \[
   m_{v,dos} = (m_{hh}^{3/2} + m_{lh}^{3/2})^{2/3}
   \]
2. Compute the reduced effective mass:
   \[
   m_r = \frac{m_e \cdot m_{v,dos}}{m_e + m_{v,dos}}
   \]
3. Output it (in units of \( m_0 \)).

This interpretation bridges the three-input requirement with the standard semiconductor formulas found in the sources.

**Alternative interpretation:** The task might simply want the **electron DOS effective mass** (which is just \( m_e \) for direct-gap AlGaAs, since there is only one Γ valley). But then the heavy and light hole masses are unused, contradicting the instructions to “take in the functions.” That makes the combined interpretation more likely.

---

### 4. Constants and units

- The function receives `m0` (electron rest mass). Usually `m0 = 1.0` is passed when the dimensionless ratio is desired. If the caller passes a value in kg, the function returns a value in kg. The implementation must not hardcode \( m_0 \) but use the argument.
- The formulas for \( m_e, m_{hh}, m_{lh} \) are already scaled by `m0` in the task statement. Therefore, if you call `m_eff(x=..., m0=1.0)`, `me, mhh, mlh` are already in units of \( m_0 \) and the final result is dimensionless.

---

### 5. Domain conventions and edge cases

- **x range**: \( 0 \le x \le 1 \). AlGaAs is a direct-gap semiconductor for \( x \lesssim 0.45 \), but the formulas are still widely quoted for larger \( x \) because people use them for barrier layers as well. The implementation should handle any float, though physically \( x \) is between 0 and 1.
- **Mass positivity**: All three expressions are positive for \( x \ge 0 \). No special guards needed for negative mass.
- **Return type**: A float (or numpy scalar).

---

### 6. Mistakes that are easy to make

1. **Using only one hole mass**: If you plug \( m_{hh} \) or \( m_{lh} \) directly into a reduced-mass formula, you ignore the valence-band degeneracy. The correct procedure combines them first.

2. **Forgetting the \( 3/2 \) exponent rule**: Some textbooks list \( m_{v,dos} = (m_{hh}^{3/2} + m_{lh}^{3/2})^{2/3} \). Using an arithmetic or geometric mean gives wrong results.

3. **Returning the combined hole mass instead of the reduced mass**: The problem asks for \( m_r \) (unitless), which implies a single effective mass for the density of states, not the valence-band DOS mass alone.

4. **Mishandling `m0`**: If the caller passes `m0 = 9.1093837e-31` (kg), the result should be in kg. If they pass `1.0`, it’s dimensionless. The implementation must treat `m0` as a multiplier and not hard-code a division by \( m_0 \). The input formulas already include `* m0`; the output is already in whatever units `m0` supplies.

5. **Confusing reduced effective mass with conductivity effective mass**: The reduced mass formula \( (m_e^{-1} + m_h^{-1})^{-1} \) is the correct one for joint density of states; the conductivity effective mass uses a harmonic average over directions, which is not relevant here.

---

### 7. Summary of recommended algorithm

```text
Input: x (float), m0 (float, default 1.0)
1. Compute:
   me   = (0.0637 + 0.083 * x) * m0
   mhh  = (0.50  + 0.29  * x) * m0
   mlh  = (0.087 + 0.063 * x) * m0
2. Compute valence-band DOS effective mass:
   mv_dos = (mhh**(3/2) + mlh**(3/2))**(2/3)
3. Compute reduced DOS effective mass:
   mr = (me * mv_dos) / (me + mv_dos)
4. Return mr
```

If `m0 = 1.0`, the output is a unitless ratio. Otherwise it carries the units of `m0`.

---

### 8. Only numpy is needed

`numpy` is not required for this arithmetic, but if used, floating-point operations are fine. No advanced functions needed.
----- END MODEL OUTPUT -----
