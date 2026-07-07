---
id: S-001
citation: "Piecewise-linear (P1) finite-element shape functions on a 1D mesh — standard finite-element result (T. J. R. Hughes, The Finite Element Method, ch. 1-2; Zienkiewicz & Taylor, The Finite Element Method, vol. 1). Faithful transcription."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard 1D linear shape functions transcribed and checked by hand."
---

# One-dimensional linear finite-element shape functions

On a one-dimensional mesh with nodes x_{i-1}, x_i, x_{i+1} and element sizes h_{i-1} = x_i - x_{i-1}
and h_i = x_{i+1} - x_i, the piecewise-linear (hat) basis function associated with node i is nonzero
only on the two elements adjacent to that node. It rises linearly from 0 at x_{i-1} to 1 at x_i, then
falls linearly back to 0 at x_{i+1}.

On the left element [x_{i-1}, x_i] the shape function is the rising branch

    omega^1(x) = (x - x_{i-1}) / h_{i-1},        for x_{i-1} <= x <= x_i,

and on the right element [x_i, x_{i+1}] it is the falling branch

    omega^2(x) = (x_{i+1} - x) / h_i,            for x_i <= x <= x_{i+1}.

Outside the support [x_{i-1}, x_{i+1}] the shape function is zero. Each branch is a linear polynomial
in x; the two branches meet with value 1 at the node x_i, giving the characteristic triangular "hat"
shape. A parameter selecting the branch (etype = 1 for the rising branch omega^1, etype = 2 for the
falling branch omega^2) returns the corresponding value.
