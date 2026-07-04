# Arm E - adjudicated atomic findings (bindings + coverage packet)

## CLAIMS THAT BIND TO THIS TASK (rely on these; cite the ones you implement)

- [generative] The reduced effective mass for a direct band-to-band transition is `m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)`.  (cite: S-001#p5)
  binding reason: The task's target quantity is a relative effective mass for a direct band-to-band transition; the electron-hole pair-reduction rule this claim states is in scope for that transition.
- [generative] The density-of-states effective mass for two degenerate hole bands is `m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)`.  (cite: S-002#p3)
  binding reason: The task's valence band has heavy- and light-hole bands degenerate at the band edge; the degenerate-band density-of-states combination rule this claim states is in scope for the target quantity.
- [procedure] For a direct-gap semiconductor whose heavy- and light-hole bands are degenerate at the band edge, the relative effective mass entering the joint density of states is `m_r = (m_r_lh^(3/2) + m_r_hh^(3/2))^(2/3)`, where m_r_i is the electron-hole reduced mass formed pairwise between the electron band and hole band i.  (cite: derived from S-001#p5, S-002#p3)
  step 1: For each hole band i in {lh, hh}, form the electron-hole reduced mass for that band alone: 1/m_r_i = 1/m_e + 1/m_i (the reduced-mass rule applied pairwise to the electron band with each degenerate hole band separately).  (step cite: S-001#p5)
  step 2: Combine the two per-band reduced masses with the degenerate-band density-of-states rule: m_r = (m_r_lh^(3/2) + m_r_hh^(3/2))^(2/3). Do not first collapse the hole bands into a single DOS hole mass before forming a reduced mass - the reduction happens per band, the DOS combination happens last.  (step cite: S-002#p3)
  binding reason: Task-tailored procedure stating the exact assembly of the target quantity; its stated regime (direct gap, hole bands degenerate at the band edge) matches the task.

## ADJACENT - verified but adjudicated OUT OF SCOPE for this task (do NOT use)

- [generative] The combined density of states per unit volume for direct band-to-band optical transitions is `ρ(ν) dν = (4π (2 m_r^*)^(3/2) / h^2) * (h*nu - E_g)^(1/2) dν` in units of m⁻³.  (cite: S-001#p6)
  quarantine reason: Gives the optical joint DOS spectrum rho(nu), a different quantity from the unitless relative effective mass this task computes; its scope is the spectrum, not the mass.
- [constraint] At transparency, the ratio of the quasi-Fermi energy parameter is determined by the density-of-states effective masses: `F_1/2(ξ_tr) / F_1/2(-ξ_tr) = (m_h^* / m_e^*)^(3/2)`.  (cite: S-003#p8)
  quarantine reason: Concerns the ratio of quasi-Fermi energy parameters at transparency, not the effective-mass computation this task performs.

## COVERAGE VERDICT: complete

The procedure claim pins the assembly of the target quantity; together with its cited ingredient claims the implementation is uniquely determined.
