# CARAMEL Context

_Rendered by the SciCode apply pass (build_apply.py): the bound claims and their verbatim evidence, synthesized once into a worked, cited implementation recipe. No finding ids._

## Coverage

coverage: incomplete

coverage_note: Corpus does not determine: dipole moment orientation from phi; polarization phi is perpendicular to separation vector R; surrounding medium is vacuum; trapping field is real and in phase at particle positions. Implement only what the claims determine; flag each remaining choice as an assumption.

## Worked Recipe

Calculate the optical binding force between two identical nanospheres trapped by identical linearly polarized Gaussian beams, assuming Rayleigh dipole approximation.

1. Compute the wavenumber k = 2 * pi / l in vacuum (surrounding medium assumed vacuum).  -- cite: [S-002#p1]
   - derived k from [l] -- k = 2*pi/lambda from S-002#p1, where lambda is the wavelength l.
   - ASSUMPTION surrounding medium is vacuum: Wavenumber definition in S-002#p1 uses lambda in the surrounding medium; no other medium specified, assuming vacuum.
2. Compute the quasi-static polarizability alpha of each nanosphere using the Clausius-Mossotti relation: alpha = 4 * pi * epsilon_0 * a^3 * (n^2 - 1) / (n^2 + 2).  -- cite: [S-001#p1]
   - derived alpha from [epsilon_0, a, n] -- Formula directly from S-001#p1; epsilon_0 from scipy.constants.
3. Compute the on-axis intensity of each trapping beam as I_0 = 2 * P / (pi * w^2), where P is the beam power (same for both traps, from input list P). Then compute the squared magnitude of the trapping field amplitude: |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0).  -- cite: [S-003#p3]
   - derived |E_trap|^2 from [P, w, c, epsilon_0] -- Formula directly from S-003#p3, using c and epsilon_0 from scipy.constants.
4. Compute the magnitude of the induced dipole moment of one particle (identical for both): p = alpha * sqrt(|E_trap|^2). The dipole orientation is along the polarization direction phi, i.e., p_vector = p * [cos(phi), sin(phi), 0] in the transverse plane, assuming propagation along z and polarization perpendicular to z.  -- cite: [S-003#p4, S-002#p2]
   - derived p from [alpha, |E_trap|^2] -- From S-003#p4: p = alpha * E_trap; magnitude taken here, orientation from polarization phi (task).
   - ASSUMPTION dipole moment orientation from phi: The task input phi is the polarization direction; dipoles align with the trapping field polarization (S-002#p2 assumes perpendicular to R, but orientation must come from task).
   - ASSUMPTION trapping field is real and in phase at particle positions: S-003#p4 assumes identical dipoles with p = alpha * E_trap; phase of E_trap absorbed into p (same for both), so we use magnitude.
5. For two dipoles polarized perpendicular to the separation vector R (as per task: same linear polarization, direction phi, particles separated along R, assumed perpendicular to phi), compute the parallel component of the electric field of dipole 1 at dipole 2 location using the formula from S-002#p2: E_perp(R) = (p / (4 * pi * epsilon_0)) * (k^2 / R + i * k / R^2 - 1 / R^3) * exp(i * k * R).  -- cite: [S-002#p2]
   - derived E_perp(R) from [p, epsilon_0, k, R] -- Formula directly from S-002#p2, assuming dipoles perpendicular to R. Input phi assumed perpendicular to separation vector (task: same polarization, distance R).
   - ASSUMPTION polarization phi is perpendicular to separation vector R: S-002#p2 states this formula applies when dipoles are perpendicular to R. Task specifies same polarization direction phi for both traps; binding force definition likely assumes this configuration, otherwise general E_dip from S-002#p1 must be used. Assuming standard optical binding configuration.
6. The total field at dipole 2 due to dipole 1 is E_total = E_perp(R) in the direction parallel to the dipole moments (i.e., along polarization vector). The gradient force on dipole 2 is F = (1/2) * Re{ p * conjugate(grad(E_perp(R))) }, but for the binding force along separation direction R, we compute the derivative of the interaction energy. Simpler: the binding force F_R (scalar, along R) is given by F_R = (1/2) * Re{ p * d/dR (E_perp*) } using chain rule. Compute derivative of E_perp(R) with respect to R: dE_perp/dR = (p / (4 * pi * epsilon_0)) * exp(i * k * R) * [ i * k * (k^2 / R + i * k / R^2 - 1 / R^3) + (-k^2 / R^2 - 2 * i * k / R^3 + 3 / R^4) ].  -- cite: [S-003#p1, S-002#p2]
   - derived dE_perp/dR from [p, epsilon_0, k, R] -- Derivative computed analytically from E_perp(R) formula in S-002#p2.
7. Compute the optical binding force magnitude (along R, attractive if negative): F = (1/2) * Re{ p * conjugate(dE_perp/dR) }. Since p is real and positive (phase omitted), this simplifies to F = (p/2) * Re{ dE_perp/dR }? No: strictly F = (1/2) * Re{ p * grad(E*) } (S-003#p1), where grad is along R. So F = (1/2) * Re{ p * (dE_perp/dR)* }. Note E_perp is complex, so we take the real part of p times conjugate of derivative. With p real, F = (p/2) * Re{ conjugate(dE_perp/dR) } = (p/2) * Re{ dE_perp/dR } (since real part of conjugate equals real part). Compute dE_perp/dR, take its real part, multiply by p/2.  -- cite: [S-003#p1, S-002#p2]
   - derived F from [p, dE_perp/dR] -- Force formula from S-003#p1 applied to the field gradient along R.

## Delivered Evidence Spans

### S-001#p1

```
For a homogeneous dielectric sphere of radius a and
refractive index n embedded in vacuum, the (quasi-static) polarizability is given by the
Clausius-Mossotti relation

    alpha = 4 * pi * epsilon_0 * a^3 * (n^2 - 1) / (n^2 + 2),

where epsilon_0 is the vacuum permittivity and n^2 is the relative permittivity of the sphere.
```

### S-002#p1

```
At a point separated from the
dipole by the vector R (magnitude R, unit vector n_hat = R/R), with wavenumber k = 2*pi/lambda in the
surrounding medium, the complex field amplitude for a dipole oscillating at optical frequency is

    E_dip(R) = (1/(4*pi*epsilon_0)) * { k^2 (n_hat x p) x n_hat * exp(i k R)/R
              + [3 n_hat (n_hat . p) - p] * (1/R^3 - i k/R^2) * exp(i k R) }.
```

### S-002#p2

```
For two dipoles whose moments are aligned perpendicular to the separation vector R (the case of two
traps with the same linear polarization, polarized transverse to the line joining the particles), the
component of the field of one dipole at the location of the other that is parallel to the dipole
moments is

    E_perp(R) = (p/(4*pi*epsilon_0)) * (k^2/R + i k/R^2 - 1/R^3) * exp(i k R).
```

### S-003#p1

```
The time-averaged
force on an induced dipole p in a total electric field E is the gradient force

    F = (1/2) * Re{ sum_j p_j * grad(E_j*) },
```

### S-003#p3

```
the field amplitude E_trap follows from the intensity via I_0 = (1/2) * c * epsilon_0 * |E_trap|^2,
so that

    |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0).
```

### S-003#p4

```
For two identical dipoles the optical binding force along the separation R is obtained
by taking p = alpha * E_trap for each particle and letting each dipole sit in the field E_dip(R)
radiated by the other; the binding force is the gradient of that mutual interaction along R.
```

## Cite or Flag

Every formula, convention, and numeric constant in the recipe above is either cited to a reference locator or flagged as an explicit ASSUMPTION. Keep those citations in your code comments. Any value not supplied by a cited claim, the delivered evidence spans, or the task is flagged above -- do not silently choose one.
