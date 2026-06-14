---
id: S-private-meels
citation: "Private Caramel experiment note: MEELS-like loss conversion convention."
integrity: green
source_format: other
extraction_confidence: high
human_checked: true
---

<!-- passage: conversion -->
For this private benchmark, the measured loss intensity is L(q,omega)=C*exp(-q/q0)*(-Im chi(q,omega))/(q^2+q_cut^2), with C=7.31, q0=2.5, and q_cut=0.17. The minus sign is required because a retarded response has Im chi <= 0 in the loss region.
<!-- /passage -->

<!-- passage: clipping -->
For display-only benchmark arrays, negative numerical roundoff after the conversion is clipped to zero, but positive physical loss values are not normalized or rescaled.
<!-- /passage -->
