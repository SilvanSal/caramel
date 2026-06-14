---
id: S-private-surface-gf
citation: "Private Caramel experiment note: retarded surface Green's function convention for a scalar semi-infinite chain."
integrity: green
source_format: other
extraction_confidence: high
human_checked: true
---

<!-- passage: model -->
The private benchmark chain has onsite energy eps on every layer and real nearest-layer hopping tau.
For energy E and broadening eta>0, define z=E+i*eta. The retarded surface Green's function g obeys
g = 1 / (z - eps - tau^2*g).
<!-- /passage -->

<!-- passage: branch -->
The closed-form surface solution is g = (w - s)/(2*tau^2), where w=z-eps and
s=sqrt(w^2-4*tau^2). Choose the square-root branch/root so that Im(g)<0 for eta>0. A result with
Im(g)>0 is the advanced branch and is wrong for this benchmark.
<!-- /passage -->
