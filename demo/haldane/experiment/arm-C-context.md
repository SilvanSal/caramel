# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [constraint] SciCode Haldane nearest-neighbor vector a1 equals (0,a).  (cite: S-scicode-haldane#vectors)
- [constraint] SciCode Haldane nearest-neighbor vector a2 equals (sqrt(3)*a/2,-a/2).  (cite: S-scicode-haldane#vectors)
- [constraint] SciCode Haldane nearest-neighbor vector a3 equals (-sqrt(3)*a/2,-a/2).  (cite: S-scicode-haldane#vectors)
- [constraint] SciCode Haldane next-nearest-neighbor vector b1 equals a2-a3.  (cite: S-scicode-haldane#vectors)
- [constraint] SciCode Haldane next-nearest-neighbor vector b2 equals a3-a1.  (cite: S-scicode-haldane#vectors)
- [constraint] SciCode Haldane next-nearest-neighbor vector b3 equals a1-a2.  (cite: S-scicode-haldane#vectors)
- [invariant] SciCode Haldane coefficient d0 equals 2*t2*cos(phi)*sum_i cos(k dot b_i).  (cite: S-scicode-haldane#coefficients)
- [invariant] SciCode Haldane coefficient d1 equals t1*sum_i cos(k dot a_i).  (cite: S-scicode-haldane#coefficients)
- [invariant] SciCode Haldane coefficient d2 equals t1*sum_i sin(k dot a_i).  (cite: S-scicode-haldane#coefficients)
- [invariant] SciCode Haldane coefficient d3 equals m-2*t2*sin(phi)*sum_i sin(k dot b_i).  (cite: S-scicode-haldane#coefficients)
- [invariant] SciCode Haldane Hamiltonian basis: H(k)=d0*I+d1*sigma1+d2*sigma2+d3*sigma3.  (cite: S-scicode-haldane#coefficients)
