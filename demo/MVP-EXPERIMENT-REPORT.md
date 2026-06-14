# MVP Experiment Report

Status: current experiment synthesis
Created: 2026-06-14

## Executive Conclusion

The experiments now contain two clean positive signals for Caramel's core hypothesis:

```text
Haldane Hamiltonian convention:
Arm A vanilla          0/5 correct
Arm B sanitized prose  0/5 correct
Arm C generated atomic 5/5 correct

Private MEELS conversion:
Arm A vanilla          0/5 correct
Arm B sanitized prose  0/5 correct
Arm C generated atomic 5/5 correct
```

This is the first evidence in the repo that Caramel can do something more specific than "background
helps." In these two traps, generic model knowledge and sanitized prose were not enough; generated,
source-cited atomic findings supplied the exact local convention needed to avoid silent errors.

The honest conclusion is:

> Caramel's routed atomic packet is promising for convention-sensitive scientific-code residuals,
> but the current evidence proves only the context-compiler layer over a manually curated corpus. It
> does not yet prove automated ingestion, broad generalization, product UX, or no-web experimental
> isolation.

## Experiment Protocol Now Required

The controlling rule is documented in `demo/ARM-C-PROMPT-BOUNDARY.md`.

Arm meanings:

- Arm A: task only.
- Arm B: sanitized prose background. It may warn about risk classes, but it must not include exact
  constants, formulas, signs, vector coordinates, or implementation steps.
- Arm C: task plus generated `arm-C-context.md`, produced from a frozen local findings corpus by
  `build_packet.py` / Caramel routing.

The request to Caramel must be clean. It may identify the task, target symbol, domain, and slice
manifest. It must not contain the answer.

## Results So Far

### 1. Ising Critical Temperature

Result: not a useful discriminator.

Reason: the exact 2D Ising critical temperature is too famous. Strong models can know it without
Caramel. Any success is ambiguous: memory, lookup, reasoning, or context all look the same.

Use going forward: keep as a harness wiring demo only, not MVP viability evidence.

### 2. Heat Equation FTCS Stability

Result: not a useful discriminator for GPT-5.5-level agents.

The clean-prompt vanilla pilot returned the correct `0.25`. The run was not technically no-web
sandboxed, but even with that caveat the practical conclusion is that this public textbook trap is
too easy or too searchable.

Use going forward: keep as a negative result and protocol reminder. Do not spend A/B/C budget on
public textbook constants.

### 3. Surface Green's Function Branch

Result: skipped after vanilla.

The private surface-GF branch task was solved by the vanilla pilot. This suggests the retarded
branch rule is derivable from general physics knowledge and not hard enough for the target model.

Use going forward: if revisited, make the task less derivable and more local-data dependent.

### 4. Haldane Hamiltonian Convention

Result: clean positive.

```text
Arm A vanilla          0/5 correct
Arm B sanitized prose  0/5 correct
Arm C generated atomic 5/5 correct
```

Why it worked:

- Vanilla produced plausible Hermitian matrices in the wrong convention.
- Sanitized prose warned about convention risk but did not pin the exact local convention.
- Generated atomic findings supplied exact nearest-neighbor vectors, next-nearest-neighbor vectors,
  Pauli expansion, and coefficient definitions.

Important audit note: an earlier Arm B formula-prose run was contaminated because it gave away the
implementation recipe. It is retained only as an audit artifact and excluded from the headline
comparison.

Files:

- `demo/haldane/experiment/results.md`
- `demo/haldane/experiment/context-request.md`
- `demo/haldane/experiment/arm-C-context.md`

### 5. Private MEELS Conversion

Result: clean positive.

```text
Arm A vanilla          0/5 correct
Arm B sanitized prose  0/5 correct
Arm C generated atomic 5/5 correct
```

Why it worked:

- Vanilla guessed generic MEELS/dielectric-loss formulas.
- Sanitized prose got closer to the shape but still guessed constants and denominator conventions.
- Generated atomic findings supplied the private prefactor, damping factor, denominator,
  retarded-sign convention, clipping, and no-normalization rule.

Important audit note: the original Arm B formula-prose pilot was contaminated because it contained
the exact private conversion. The corrected comparison uses sanitized prose and generated Arm C.

Files:

- `demo/meels_private/experiment/results.md`
- `demo/meels_private/experiment/context-request.md`
- `demo/meels_private/experiment/arm-C-context.md`

### 6. Private Thermostat Split-Step

Result: skipped after Arm B.

Vanilla failed by using the common `0.5*sum(v_i^2)` kinetic-energy convention. A sanitized prose
pilot then solved the task exactly by inferring the symmetric half-step update and benchmark kinetic
energy convention.

Use going forward: useful as a "background helps" example, but not an atomic-over-prose
discriminator. Do not run Arm C for this candidate unless the Arm B prompt is made even less
directive and re-audited.

## What This Proves

The current experiments support these claims:

- Exact local conventions are a real failure mode: vanilla models can produce plausible code that
  runs but implements the wrong domain convention.
- Sanitized prose is not always enough. Warning the model "be careful about conventions" did not
  rescue Haldane or MEELS.
- Source-cited atomic findings can rescue the task when they contain the missing exact convention.
- The prompt boundary matters. Formula-prose turns Arm B into Arm C and invalidates the comparison.
- Famous constants are bad MVP traps. The task must be obscure, local, or convention-sensitive.

## What This Does Not Prove Yet

This evidence is still narrow.

- It does not prove automated ingestion. The findings were manually/agent-authored, then validated.
- It does not prove semantic task-to-finding retrieval. The demos still use explicit slice manifests.
- It does not prove performance across many domains, models, or agents.
- It does not prove a no-web benchmark. The sub-agent API did not expose hard network/tool isolation.
- It does not prove that users will tolerate the authoring overhead.
- It does not prove the gate catches real production regressions in an IDE or CI workflow.
- It does not prove Arm C beats a very detailed, formula-level prose document. It beats sanitized
  prose, which is the right comparison for "does exact atomic routing add value beyond broad
  background?"

## Product Implications

Caramel should not position itself as "LLMs do not know science." Frontier models know a lot.

The sharper claim is:

> Frontier models often know plausible conventions, but local scientific code needs the exact
> convention for this corpus, benchmark, paper, parameterization, or project. Caramel routes those
> exact verified claims at build time.

This points the MVP toward:

- convention-sensitive code;
- local parameterizations;
- paper/benchmark-specific formulas;
- physiological or physical plausibility bounds;
- branch/sign/unit/normalization choices;
- stale or retracted evidence paths.

It points away from:

- famous textbook constants;
- public formulas that the model can recall;
- broad "domain background helps" demos;
- demos where Arm B contains the formula.

## Roadmap

### R0: Freeze The Experiment Protocol

Owner: now.

- Keep `demo/ARM-C-PROMPT-BOUNDARY.md` as the experimental law.
- For every new candidate, require `context-request.md`, `task.md`, `arm-B-context.md`,
  generated `arm-C-context.md`, scorer, and `results.md`.
- Add a contamination label when an arm prompt includes exact answer facts by mistake.

Exit condition: no future run is ambiguous about which arm received which information.

### R1: Turn Haldane And MEELS Into The MVP Demo Pair

Owner: immediate MVP.

- Haldane demonstrates public/scientific convention mismatch.
- Private MEELS demonstrates local-only convention retrieval.
- Both show `0/5 -> 0/5 -> 5/5`.

Exit condition: a five-minute demo can show one failure trace and one Caramel rescue trace without
explaining the whole product.

### R2: Add Machine-Readable Result Summaries

Owner: next experiment pass.

- Add `results.json` for Haldane and MEELS.
- Include arm, model, prompt class, scorer outcome, max error, and contamination status.
- Add a tiny summarizer script that prints the A/B/C table from saved runs.

Exit condition: results are reproducible without reading every run file.

### R3: Harden The Context Compiler Boundary

Owner: P2/P3 integration.

- Replace demo-specific `build_packet.py` duplication with one shared experiment runner.
- Make the runner accept a clean `context-request.md` and a manifest, then emit `arm-C-context.md`.
- Save the exact generated packet hash used for each Arm C run.

Exit condition: Arm C is visibly generated, not hand-pasted.

### R4: Continue Candidate Search Only After R1-R3

Owner: after the demo pair is stable.

Current candidate lessons:

- Haldane and private MEELS are clean positives.
- Thermostat is a prose-ceiling case.
- Surface-GF, heat, and Ising are too easy/famous/derivable for the current model.

Next candidates:

- a less-public SciCode subproblem with exact gold scorer;
- a verified popPK/tobramycin-style plausibility bound only after source verification.

Exit condition: at least one third task replicates `A fail / B sanitized fail / C pass`.

### R5: Connect To MVP Viability Checklist

Owner: after P1-P3 core is finished.

Use this experiment evidence as the input to `MVP-VIABILITY.md`, not as a replacement for it.

Minimum package before claiming viability:

- deterministic core passes;
- two clean positive demos;
- result tables and prompts committed;
- context-boundary doc committed;
- no unlabelled contaminated runs;
- clear statement that ingestion automation remains future work.

## Recommendation

Move forward, but with disciplined claims.

The experiments are strong enough to justify continuing the Caramel MVP around routed verified
findings. They are not strong enough to claim broad scientific-code correctness or automated
research ingestion.

The next build priority should be the boring one: make the experiment harness and context compiler
repeatable. That turns today's promising handmade evidence into something the project can trust.
