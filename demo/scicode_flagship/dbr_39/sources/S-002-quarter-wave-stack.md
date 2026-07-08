---
id: S-002
citation: "Distributed Bragg reflector as a quarter-wave stack — standard result stated in the DBR / transfer-matrix-method literature, e.g. 'Designing of Distributed Bragg Reflector (DBR) by Transfer Matrix Method' (ResearchGate 353590719) and standard photonics texts. Faithful transcription of the quarter-wave-thickness convention."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard DBR convention transcribed and checked by hand."
---

# The distributed Bragg reflector and the quarter-wave condition

A distributed Bragg reflector (DBR) is a periodic multilayer stack of two alternating materials with
high and low refractive indices, n1 and n2. Its high reflectivity arises from constructive
interference of the partial reflections at the many interfaces.

The defining geometric condition is that each individual layer is one quarter-wavelength thick at the
design (Bragg) wavelength lambda_b. That is, the physical thickness of a layer of refractive index n
is set to

    d = lambda_b / (4 * n),

so that the optical thickness n*d of every layer equals lambda_b / 4. Because the phase thickness is
delta = 2*pi*n*d/lambda, substituting the quarter-wave thickness d = lambda_b/(4 n) makes the layer
index n cancel, giving the phase shift of a quarter-wave layer for incident light of wavelength
lambda_in as

    phi = 2*pi*n*(lambda_b/(4 n))/lambda_in = pi * lambda_b / (2 * lambda_in).

This phase is therefore the same for both the high-index and the low-index layer of the pair, and at
the Bragg wavelength (lambda_in = lambda_b) it equals pi/2 — the origin of the name "quarter-wave".
