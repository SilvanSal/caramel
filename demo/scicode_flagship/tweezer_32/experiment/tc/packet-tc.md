# CARAMEL Context

_Rendered by the SciCode apply pass (build_apply.py): the bound claims and their verbatim evidence, synthesized once into a worked, cited implementation recipe. No finding ids._

## Coverage

coverage: incomplete

coverage_note: Corpus does not determine: Direction of separation vector; Nanospheres located at the beam waist; Propagation axis and zero phase offset. Implement only what the claims determine; flag each remaining choice as an assumption.

## Worked Recipe

Computes the optical binding force between two optically trapped nanospheres, each modeled as a Rayleigh dipole, due to their mutual dipole-dipole interaction.

1. Compute the wavenumber k = 2*pi/l from the given wavelength l (in vacuum) as per S-002#p1.  -- cite: [S-002#p1]
2. Compute the quasi-static polarizability alpha of a nanosphere using the formula alpha = 4*pi*epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2) from S-001#p1, where epsilon_0 is the vacuum permittivity (scipy.constants.epsilon_0).  -- cite: [S-001#p1]
3. For each trap i=0,1, compute the squared magnitude of the trapping field amplitude |E_trap_i|^2 from its power P[i] and beam waist w using |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0) from S-003#p3, where c is the speed of light in vacuum. Note: This assumes the nanospheres are located at the beam waist where intensity is maximum.  -- cite: [S-003#p3]
   - ASSUMPTION Nanospheres located at the beam waist: The intensity relation in S-003#p3 relates power to field amplitude at the beam waist. The task does not specify the spheres' positions within the traps, so we assume they are trapped at the waist.
4. For each trap i, construct the complex trapping field amplitude vector E_trap_i. Given the polarization direction phi, the field is linearly polarized along the unit vector e_pol = (cos(phi), sin(phi), 0) in the plane perpendicular to the beam propagation (assumed along z). The magnitude is the real positive square root of |E_trap_i|^2, and we assign zero temporal phase offset, so E_trap_i = sqrt(|E_trap_i|^2) * e_pol.  -- cite: [S-003#p3, task]
   - ASSUMPTION Propagation axis and zero phase offset: The task provides polarization direction phi but no propagation axis or complex phase. We assume propagation along z and a real, positive amplitude at the waist with zero phase.
5. For each trap i, compute the induced dipole moment of the corresponding nanosphere as p_i = alpha * E_trap_i, following the prescription in S-003#p4 (identical dipoles, each with polarizability alpha in the trapping field).  -- cite: [S-003#p4, S-001#p1]
6. Choose a coordinate system. Place particle 0 at the origin. Particle 1 is located at position vector R_vec = R * n_hat, where n_hat is the unit vector from particle 0 to particle 1. The task gives separation R but not the direction; assume the particles lie along the x-axis, so n_hat = (1,0,0) and R_vec = (R,0,0). This is sufficient for computing the binding force along R.  -- cite: [task]
   - ASSUMPTION Direction of separation vector: The task provides scalar distance R but not the direction between the particles. The optical binding force is along the line connecting the dipoles, so we align the separation with the x-axis for convenience.
7. Compute the electric field E_0_1 radiated by dipole p_1 at the location of dipole 0. Use the formula from S-002#p1 with p = p_1, R_vec pointing from dipole 1 to dipole 0 (i.e., position vector of dipole 0 relative to dipole 1 is -R_vec, with magnitude R and unit vector -n_hat). Simplify: distance = R, unit vector = -n_hat. E_0_1 = (1/(4*pi*epsilon_0)) * { k^2 ((-n_hat) x p_1) x (-n_hat) * exp(i k R)/R + [3 (-n_hat) ((-n_hat) . p_1) - p_1] * (1/R^3 - i k/R^2) * exp(i k R) }.  -- cite: [S-002#p1, S-003#p4]
8. Compute the time-averaged optical force on dipole 0 due to field E_0_1 using the gradient force formula from S-003#p1: F_0 = (1/2) * Re{ sum_j p_0_j * grad( E_0_1_j* ) }, where grad is taken with respect to the coordinates of particle 0. Since we only need the binding force along the separation direction (x-axis), we must compute the x-component of this force. The total binding force between the two particles is symmetric: the force on particle 1 is equal and opposite to F_0 along the line of separation. We take the x-component of F_0 as the binding force magnitude (positive if repulsive, negative if attractive, depending on convention).  -- cite: [S-003#p1, S-003#p4]
9. To obtain the x-component of the force analytically, note that for a dipole p_0 = (p_0x, p_0y, p_0z) at the origin and field E_0_1 depending on x, the x-component F_x = (1/2) * Re{ p_0x * d(E_0_1x*)/dx + p_0y * d(E_0_1y*)/dx + p_0z * d(E_0_1z*)/dx }. In our geometry, n_hat = x_hat, so the field from S-002#p1 simplifies. The interaction is only along x (gradient along R). Instead of taking the full spatial derivative, we can use the fact that for a dipole acting on another, the force along the separation R is given by F_R = (1/2) * Re{ p_0 * d(E_0_1*)/dR }, where derivative is with respect to the separation distance R. The field E_0_1 depends on R through the terms exp(i k R)/R, (1/R^3 - i k/R^2)*exp(i k R). Compute dE_0_1*/dR analytically and then evaluate F_R.  -- cite: [S-003#p1, S-002#p1]
10. Implement the derivative analytically. For a term of the form A * exp(-i k R)/R, derivative with respect to R is A * ( -i k/R - 1/R^2 ) * exp(-i k R). For a term B * (1/R^3 + i k/R^2) * exp(-i k R), derivative is B * [ (-3/R^4 - i 2k/R^3) + (1/R^3 + i k/R^2)*(-i k) ] * exp(-i k R). Apply this to the expression from step 7. Note: compute complex conjugate of E_0_1 first: E_0_1* = (1/(4*pi*epsilon_0)) * { k^2 ((-n_hat) x p_1*) x (-n_hat) * exp(-i k R)/R + [3 (-n_hat) ((-n_hat) . p_1*) - p_1*] * (1/R^3 + i k/R^2) * exp(-i k R) }, since R is real.  -- cite: [S-002#p1]
11. For our chosen geometry (x-axis separation, polarization angle phi, p_i along e_pol), compute p_1 components, evaluate the field and its derivative, then dot product with p_0 to get F_x. The final optical binding force F between the two nanospheres is F = F_x (along the line connecting them). Return this scalar value (positive for repulsion along +x, negative for attraction).  -- cite: [S-003#p1, S-003#p4, task]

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
