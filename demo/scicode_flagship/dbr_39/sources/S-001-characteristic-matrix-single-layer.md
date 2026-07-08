---
id: S-001
citation: "Characteristic (Abeles) matrix of a single dielectric thin film — standard transfer-matrix-method result, as stated in H. A. Macleod, Thin-Film Optical Filters (5th ed., CRC Press, 2018) ch. 2, and the thin-film / transfer-matrix-method optics literature (Abeles 1950). Faithful transcription of the standard normal-incidence result."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard textbook result transcribed and checked by hand against the cited references."
---

# Characteristic matrix of a single homogeneous dielectric layer

In the transfer-matrix method for stratified optical media, each homogeneous layer is represented
by a 2x2 characteristic matrix that relates the tangential electric and magnetic field components
at its two faces. For a single layer of refractive index n and physical thickness d, at normal
incidence, the characteristic matrix has the form

    M = [ [ cos(delta),        (i/eta) * sin(delta) ],
          [ i * eta * sin(delta), cos(delta)        ] ]

where delta is the phase thickness of the layer and eta is its optical admittance. The four
elements are conventionally written as A = cos(delta), B = (i/eta) sin(delta), C = i eta sin(delta),
and D = cos(delta), so that the matrix is (A, B, C, D). The matrix is unimodular: A*D - B*C = 1.

The phase thickness (also called the layer phase or phase shift) is

    delta = 2 * pi * n * d / lambda,

where lambda is the free-space wavelength of the incident light and n*d is the optical thickness of
the layer. At normal incidence the optical admittance eta equals the refractive index n (in free-space
admittance units), so eta = n may be substituted directly. The imaginary unit i appears in the
off-diagonal elements because the layer imposes a phase, not an amplitude, change on a lossless film.
