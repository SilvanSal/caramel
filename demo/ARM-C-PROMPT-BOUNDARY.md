# Arm C Prompt Boundary

Status: active experiment rule
Created: 2026-06-14

This is the most important experimental boundary in the Caramel MVP evaluation.

## The Core Distinction

There are three different contexts. They must not be collapsed.

### 1. Pre-Trial Knowledge Corpus

The corpus contains the verified findings, sources, locators, and hashes. It is allowed to contain
solution-relevant facts because it represents prior curated domain knowledge.

For example, in the Haldane experiment the corpus may contain atomic findings for the local vector
convention and coefficient definitions.

This corpus must be frozen before the coding-agent arms are run. It must not be changed in response
to a specific generated answer.

### 2. Request To Caramel

The request to Caramel must not contain the solution.

It should only identify the task/slice/symbol that needs context. It may include:

- task name
- function name or symbol name
- domain label
- path to a task file
- manifest/slice identifier
- short natural-language request such as "route context for this Haldane Hamiltonian implementation"

It must not include:

- exact constants
- exact formulas
- sign conventions
- vector coordinates
- implementation steps
- expected numeric outputs
- hints naming the known trap

The purpose of this request is retrieval/routing, not teaching.

### 3. Generated Arm C Packet For The Coding Agent

The generated Arm C packet is the Caramel treatment. It is allowed to contain exact source-cited
atomic findings because that is the product hypothesis: Caramel routes verified local knowledge into
the coding context.

This packet should be produced deterministically from the corpus and the clean request/slice, not
hand-written into the experiment prompt.

## Valid Arm C Flow

```text
frozen corpus
  + clean context request
  -> Caramel route/build_packet
  -> generated arm-C-context.md
  + task.md
  -> coding agent
  -> candidate implementation
  -> scorer
```

## Invalid Arm C Flow

```text
operator writes exact formula into "Caramel request"
  -> coding agent
```

That invalid flow only proves that agents can copy a formula from a prompt. It does not prove that
Caramel's context compiler found and delivered the needed facts.

## Arm B Contrast

Arm B should receive sanitized prose background. It may warn about domain risk and mention broad
concepts, but it must not contain the exact implementation recipe.

Arm C may receive exact source-cited atomic findings, but only if they came from the frozen corpus
via Caramel's routing/build step.

## Practical Rule For These Demo Experiments

For every candidate:

1. Create `experiment/context-request.md` with the clean request to Caramel.
2. Run `experiment/build_packet.py` or the equivalent Caramel routing command from the frozen corpus.
3. Use the generated `experiment/arm-C-context.md` verbatim for Arm C.
4. Record in `experiment/results.md` that Arm C used the generated packet.

If the packet is manually edited after generation, the run is contaminated and must be labelled as
manual/simulated rather than pipeline-generated.
