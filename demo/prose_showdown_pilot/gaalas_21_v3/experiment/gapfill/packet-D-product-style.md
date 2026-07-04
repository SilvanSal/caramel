# gaalas_21_v3_D - adjudicated atomic findings (bindings + coverage packet)

## CLAIMS THAT BIND TO THIS TASK (rely on these; cite the ones you implement)

- [generative] The reduced effective mass for a direct band-to-band transition is `m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)`.  (cite: F-ga21-005; source: S-001#p5)
  binding reason: The task's target quantity is a relative effective mass for a direct band-to-band transition; the electron-hole pair-reduction rule this claim states is in scope for that transition.
- [generative] The density-of-states effective mass for two degenerate hole bands is `m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)`.  (cite: F-ga21-018; source: S-002#p3)
  binding reason: The task's valence band has heavy- and light-hole bands degenerate at the band edge; the degenerate-band density-of-states combination rule this claim states is in scope for the target quantity.

## ADJACENT - verified but adjudicated OUT OF SCOPE for this task (do NOT use)

- [generative] The combined density of states per unit volume for direct band-to-band optical transitions is `ρ(ν) dν = (4π (2 m_r^*)^(3/2) / h^2) * (h*nu - E_g)^(1/2) dν` in units of m⁻³.  (cite: F-ga21-006; source: S-001#p6)
  quarantine reason: Gives the optical joint DOS spectrum rho(nu), a different quantity from the unitless relative effective mass this task computes; its scope is the spectrum, not the mass.
- [constraint] At transparency, the ratio of the quasi-Fermi energy parameter is determined by the density-of-states effective masses: `F_1/2(ξ_tr) / F_1/2(-ξ_tr) = (m_h^* / m_e^*)^(3/2)`.  (cite: F-ga21-042; source: S-003#p8)
  quarantine reason: Concerns the ratio of quasi-Fermi energy parameters at transparency, not the effective-mass computation this task performs.

## COVERAGE VERDICT: incomplete

The binding claims supply two ingredient rules, but no claim states how they compose into the final unitless relative effective mass for this task; the composition rule (which quantities combine, and how) is absent from every source.

The binding claims do NOT uniquely determine the implementation. Implement only what
they determine, and mark every remaining choice with an explicit `# ASSUMPTION:`
comment stating the assumption you made. Do not silently invent the missing rule.
