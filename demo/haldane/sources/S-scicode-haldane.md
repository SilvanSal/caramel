---
id: S-scicode-haldane
citation: "SciCode benchmark example problem: Haldane model Hamiltonian and Chern-number setup."
integrity: green
source_format: html
extraction_confidence: high
human_checked: true
---

<!-- passage: vectors -->
For the Haldane model convention used in the SciCode example, the nearest-neighbor vectors from a B
site to the three A sites are a1=(0,a), a2=(sqrt(3)*a/2,-a/2), and
a3=(-sqrt(3)*a/2,-a/2). The next-nearest-neighbor vectors are b1=a2-a3,
b2=a3-a1, and b3=a1-a2.
<!-- /passage -->

<!-- passage: coefficients -->
The Bloch Hamiltonian is H(k)=d0*I+d1*sigma1+d2*sigma2+d3*sigma3 with
d0=2*t2*cos(phi)*sum_i cos(k dot b_i), d1=t1*sum_i cos(k dot a_i),
d2=t1*sum_i sin(k dot a_i), and d3=m-2*t2*sin(phi)*sum_i sin(k dot b_i).
<!-- /passage -->
