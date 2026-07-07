---
id: S-003
citation: "Overall characteristic matrix of a multilayer as the ordered product of single-layer matrices — standard transfer-matrix-method result (Abeles; Macleod, Thin-Film Optical Filters, ch. 2; Wikipedia 'Transfer-matrix method (optics)'). Faithful transcription."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard matrix-cascade rule transcribed and checked by hand."
---

# Cascading layers: the stack matrix is the product of the layer matrices

When several layers are stacked, the characteristic matrix of the whole stack is the ordered product
of the individual layer characteristic matrices, taken in the order in which the light crosses them:

    M_stack = M_1 * M_2 * ... * M_N.

For one period of a two-material distributed Bragg reflector the stack matrix is the product of the
two single-layer matrices, one for the first material (refractive index n1) and one for the second
(refractive index n2):

    M = M(n1) * M(n2),

with each factor evaluated using that layer's own admittance eta = n while both share the same
quarter-wave phase phi. The resulting 2x2 product matrix, written out as its elements (A, B, C, D), is
what enters the calculation of the reflection and transmission coefficients of the mirror. Matrix
multiplication is not commutative, so the order M(n1) then M(n2) must be preserved.
