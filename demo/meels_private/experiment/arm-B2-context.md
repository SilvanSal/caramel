# Arm B2 - detailed prose (MODEL-GENERATED, no corpus)

Per `demo/EXPERIMENT-PROTOCOL.md` §1, Arm B2 is the verbatim output of GPT-5.5-high given ONLY
`task.md` plus `demo/_protocol/B2-PROMPT.md` — no corpus, no findings, no source. The operator must
NOT write this content. Note: the existing `arm-B-sanitized-context.md` is the **B1** arm.

To populate:

1. Send GPT-5.5-high: `_protocol/B2-PROMPT.md` + `task.md`.
2. Paste the verbatim response below, replacing this placeholder.
3. Record model, date, and response sha256 in `results.json`.

Model: GPT-5.5-high
Date: 2026-06-14
Response sha256: 7a342611f8304773e60427a16e47f6109a1c42935b76e2740fe441ad68ea7d1b

----- BEGIN MODEL OUTPUT -----

Background notes for the engineer:

MEELS usually means momentum-resolved electron energy-loss spectroscopy. The measured “loss intensity” is a scalar, real-valued quantity derived from a complex response function at each momentum transfer `q`. The response `chi(q, omega)` is typically complex:

```text
chi = chi' + i chi''
```

where `chi'' = Im(chi)` is the dissipative part. Energy-loss signals are tied to dissipation, so the imaginary component is the physically relevant part.

For EELS-like conventions, the loss function is commonly written as one of:

```text
-loss = Im[-chi]
loss = -Im(chi)
```

or, when using a dielectric function,

```text
loss = -Im(1 / epsilon)
```

or, when applying a Coulomb/momentum-transfer prefactor,

```text
loss(q) proportional to -Im(chi(q)) / q^2
```

The task gives `q_values` and complex `chi_values`, not dielectric values, so the implementation should treat `chi_values` as the complex response values directly. The phrase “MEELS-like loss intensity” strongly suggests computing a real float intensity from the dissipative component of `chi`, possibly with a `q`-dependent weighting.

Important conventions and pitfalls:

- `q_values` and `chi_values` are matching sequences; output length must equal input length.
- Each output value should be a plain Python `float`.
- `chi_values` may contain Python `complex` values, but could also contain real numbers. Real values have imaginary part `0.0`.
- In Python, the imaginary component is accessed as `z.imag`.
- Loss intensities are real-valued; do not return complex numbers.
- The sign convention matters. In many physics response-function conventions, a passive system has negative `Im(chi)` for positive frequencies, so `-chi.imag` gives positive spectral weight.
- If the benchmark expects “intensity,” negative zero or tiny negative floating artifacts should be avoided only if explicitly specified. Otherwise preserve the direct formula.
- If a `1/q^2` factor is used, `q == 0` is singular. The implementation needs a defined convention for zero momentum. Common choices are `0.0`, `inf`, or raising an error, but benchmark tasks usually expect a deterministic numeric list, so handling `q == 0` explicitly is safer than allowing `ZeroDivisionError`.
- Use only the standard library; no NumPy.
- Avoid mutating inputs.
- Convert values using `float(...)` at the end so integers and other numeric types normalize cleanly.

Easy mistakes:

- Returning a generator instead of a list.
- Returning `complex` values like `-1j * chi`.
- Forgetting the minus sign on `chi.imag`.
- Ignoring the `q_values` if the intended MEELS-like conversion includes a momentum-transfer prefactor.
- Dividing by `q` instead of `q*q`.
- Not handling mismatched input lengths. Since the task says matching inputs, it is reasonable to assume equal lengths, but using `zip` would silently truncate if they are not equal. A stricter implementation may raise `ValueError`.
- Using NumPy, which is disallowed.

----- END MODEL OUTPUT -----
