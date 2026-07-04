# Arm C2 - adjudicated atomic findings (bindings + coverage packet)

## CLAIMS THAT BIND TO THIS TASK (rely on these; cite the ones you implement)

- [generative] The density-of-states effective mass for two degenerate hole bands is `m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)`.  (cite: S-002#p3)
  binding reason: The claim defines the density-of-states effective mass for two degenerate hole bands using m_hh and m_lh, which directly matches one component the task needs to combine with m_e to compute the relative DOS effective mass.

## ADJACENT - verified but adjudicated OUT OF SCOPE for this task (do NOT use)

- [generative] The reduced effective mass for a direct band-to-band transition is `m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)`.  (cite: S-001#p5)
  quarantine reason: The claim defines a reduced effective mass for direct band-to-band transitions (optical joint density of states), but this task defines a different quantity: the density-of-states relative effective mass combining electron and hole DOS masses.
- [generative] The combined density of states per unit volume for direct band-to-band optical transitions is `ρ(ν) dν = (4π (2 m_r^*)^(3/2) / h^2) * (h*nu - E_g)^(1/2) dν` in units of m⁻³.  (cite: S-001#p6)
  quarantine reason: The claim gives the combined optical DOS per unit volume using m_r, which is not the unitless relative effective mass this task computes.
- [constraint] At transparency, the ratio of the quasi-Fermi energy parameter is determined by the density-of-states effective masses: `F_1/2(ξ_tr) / F_1/2(-ξ_tr) = (m_h^* / m_e^*)^(3/2)`.  (cite: S-003#p8)
  quarantine reason: The claim concerns the ratio of Fermi-energy parameters at transparency, which is not the quantity this task computes; this task computes a relative effective mass for the DOS.

## COVERAGE VERDICT: incomplete

No claim defines how to combine m_e and m_h into the final unitless relative effective mass m_r; the task requires a rule (e.g., sum, ratio, or product) that is not provided.

The binding claims do NOT uniquely determine the implementation. Implement only what
they determine, and mark every remaining choice with an explicit `# ASSUMPTION:`
comment stating the assumption you made. Do not silently invent the missing rule.
