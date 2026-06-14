# Haldane Experiment Results

## Original Protocol Decision

After the vanilla baseline failed, Arm B was launched under the earlier protocol. That Arm B prose
briefing contained the exact implementable formula, so the result was contaminated for the
atomic-over-prose question.

## Current Counts

- Arm A vanilla: 0/5 correct, all silent wrong Hamiltonian conventions.
- Arm B formula-prose: 5/5 correct. Each scored run had `max_error = 0.0`, but this arm gave away
  the implementation recipe.
- Arm B sanitized prose: 0/5 correct, all silent wrong Hamiltonian conventions.
- Arm C atomic: 5/5 correct, using the generated routed atomic packet.

## Interpretation

Haldane is the first clean positive result for the MVP experiment:

```text
Arm A vanilla          0/5 correct
Arm B sanitized prose  0/5 correct
Arm C generated atomic 5/5 correct
```

The contaminated formula-prose run is retained for audit only and should not be used in the
headline comparison.

## Prompt-Boundary Correction

The Arm C request to Caramel must not contain solution facts. The clean request is recorded in
`context-request.md`; it only identifies the task, target symbol, domain, and slice manifest.

The solution-bearing facts belong in the frozen corpus under `demo/haldane/findings/` and enter the
coding prompt only after `build_packet.py` generates `arm-C-context.md`.

The existing Arm C pilot used the same generated packet content, but the prompt boundary is now
explicit so future repeats should be described as:

```text
task.md + generated arm-C-context.md
```

not as an operator-authored formula prompt.

## Final Interpretation

This trap isolates the Caramel value proposition better than Ising, heat, surface-GF, or private
MEELS:

- vanilla produces plausible Hermitian matrices with the wrong convention;
- sanitized prose warns about conventions but does not pin the exact local one;
- generated atomic findings provide the exact source-cited convention needed to implement the
  benchmark-compatible Hamiltonian.

This is a strong MVP viability signal for "routed atomic findings beat sanitized prose" on a
silent, convention-level scientific-code residual.
