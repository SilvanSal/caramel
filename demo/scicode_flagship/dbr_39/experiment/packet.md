# CARAMEL Context

_Rendered by the SciCode apply pass (build_apply.py): the bound claims and their verbatim evidence, synthesized once into a worked, cited implementation recipe. No finding ids._

## Coverage

coverage: incomplete

coverage_note: Corpus does not determine: i. Implement only what the claims determine; flag each remaining choice as an assumption.

## Worked Recipe

For a single quarter-wave layer at normal incidence, compute the phase shift phi and the (A,B,C,D) characteristic matrix elements using the refractive index n1, wavelength lambda_in and design wavelength lambda_b.

1. Compute the phase shift phi for the quarter-wave layer using the formula phi = pi * lambda_b / (2 * lambda_in).  -- cite: [S-002#p2]
2. Set the optical admittance eta equal to the refractive index n1 using the convention eta = n (free-space admittance units).  -- cite: [S-001#p4]
3. Compute A = cos(phi).  -- cite: [S-001#p2]
4. Compute B = (i / eta) * sin(phi), where i is the imaginary unit.  -- cite: [S-001#p2]
   - ASSUMPTION i: imaginary unit, standard in complex numbers, not explicitly defined in claims beyond the matrix form in S-001#p1
5. Compute C = i * eta * sin(phi).  -- cite: [S-001#p2]
   - ASSUMPTION i: imaginary unit, standard in complex numbers, not explicitly defined in claims beyond the matrix form in S-001#p1
6. Compute D = cos(phi).  -- cite: [S-001#p2]
7. Form the 2x2 matrix as [[A, B], [C, D]] using the computed values.  -- cite: [S-001#p1, S-001#p2]

## Delivered Evidence Spans

### S-001#p4

```
At normal incidence the optical admittance eta equals the refractive index n (in free-space
admittance units), so eta = n may be substituted directly.
```

### S-002#p3

```
This phase is therefore the same for both the high-index and the low-index layer of the pair, and at
the Bragg wavelength (lambda_in = lambda_b) it equals pi/2 — the origin of the name "quarter-wave".
```

### S-003#p3

```
Matrix
multiplication is not commutative, so the order M(n1) then M(n2) must be preserved.
```

### S-001#p1

```
For a single layer of refractive index n and physical thickness d, at normal
incidence, the characteristic matrix has the form

    M = [ [ cos(delta),        (i/eta) * sin(delta) ],
          [ i * eta * sin(delta), cos(delta)        ] ]
```

### S-001#p2

```
The four
elements are conventionally written as A = cos(delta), B = (i/eta) sin(delta), C = i eta sin(delta),
and D = cos(delta), so that the matrix is (A, B, C, D).
```

### S-001#p3

```
The phase thickness (also called the layer phase or phase shift) is

    delta = 2 * pi * n * d / lambda,
```

### S-002#p1

```
That is, the physical thickness of a layer of refractive index n
is set to

    d = lambda_b / (4 * n),

so that the optical thickness n*d of every layer equals lambda_b / 4.
```

### S-002#p2

```
Because the phase thickness is
delta = 2*pi*n*d/lambda, substituting the quarter-wave thickness d = lambda_b/(4 n) makes the layer
index n cancel, giving the phase shift of a quarter-wave layer for incident light of wavelength
lambda_in as

    phi = 2*pi*n*(lambda_b/(4 n))/lambda_in = pi * lambda_b / (2 * lambda_in).
```

### S-003#p1

```
When several layers are stacked, the characteristic matrix of the whole stack is the ordered product
of the individual layer characteristic matrices, taken in the order in which the light crosses them:

    M_stack = M_1 * M_2 * ... * M_N.
```

### S-003#p2

```
For one period of a two-material distributed Bragg reflector the stack matrix is the product of the
two single-layer matrices, one for the first material (refractive index n1) and one for the second
(refractive index n2):

    M = M(n1) * M(n2),

with each factor evaluated using that layer's own admittance eta = n while both share the same
quarter-wave phase phi.
```

## Cite or Flag

Every formula, convention, and numeric constant in the recipe above is either cited to a reference locator or flagged as an explicit ASSUMPTION. Keep those citations in your code comments. Any value not supplied by a cited claim, the delivered evidence spans, or the task is flagged above -- do not silently choose one.
