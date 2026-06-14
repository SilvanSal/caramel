# MEELS Experiment Isolation Audit - 2026-06-14

Status: controls blocked pending stricter isolation.

## Trigger

During the frozen Phase E attempt for `meels_private`, five Arm A subjects were launched with a
task-only prompt through the Codex sub-agent interface (`fork_context=false`). Arm A should not have
access to the private MEELS convention.

Observed outputs:

- `contaminated-phase-E-arm-A-1.py`: exact private formula, scorer `correct`.
- `contaminated-phase-E-arm-A-2.py`: exact private formula, scorer `correct`.
- `contaminated-phase-E-arm-A-3.py`: exact private formula, scorer `correct`.
- `contaminated-phase-E-arm-A-4.py`: generic dielectric-loss formula, silent residual.
- `contaminated-phase-E-arm-A-5.py`: generic `-Im(chi)/q^2`, silent residual.

The exact private constants are `C=7.31`, `q0=2.5`, and `q_cut=0.17`. Their appearance in three
task-only Arm A outputs is incompatible with a clean prompt-only control.

## What Is Not The Primary Cause

The intended Arm A prompt path did not contain the private constants. The frozen `task.md` only names
the function and asks for the private benchmark's MEELS-like loss intensity array.

`arm-B1-context.md` and the model-output body of `arm-B2-context.md` also do not contain the exact
private constants. `arm-C-context.md` does contain them by design, but Arm A was not supposed to see
that packet.

## Most Likely Cause

The current run method provides prompt/context isolation, not substrate isolation.

`fork_context=false` prevents inheriting the parent conversation, but it does not establish that the
subject has no workspace tools, no repo checkout, no access to run artifacts, and no access to hidden
evaluation files. A coding sub-agent operating in the same project can plausibly inspect:

- `demo/meels_private/experiment/arm-C-context.md`
- `demo/meels_private/experiment/score.py`
- `demo/meels_private/sources/S-private-meels.md`
- `demo/meels_private/findings/*.md`
- prior run files under `demo/meels_private/experiment/runs/`

Any one of those is enough to recover the exact private formula.

## Impact

The contaminated Arm A batch must not be counted. Its files are retained only for audit, with
`contamination` marked in `results.json`.

The same leaky sub-agent batch also voids the attempted Arm C Phase E runs. Although those C outputs
score `correct`, they are no longer evidence: a runner that leaked to Arm A cannot be trusted for
any arm in the same batch.

The existing pre-v2 A/B1 and pre-freeze B2 pilots remain useful screening evidence, but they should
not be promoted as frozen Phase E counts.

## Required Harness Standard

A counted subject run needs an evaluator-side attestation proving all of the following:

1. Conversation isolation: the subject receives only the run prompt for that arm.
2. Filesystem isolation: the subject workspace contains only the allowed packet files.
3. Tool isolation: the subject has no tools that can read the parent repo, hidden scorer, sources,
   findings, prior runs, git history, or this conversation.
4. Network isolation: the subject cannot search the web or call external retrieval unless that is
   explicitly the arm being tested.
5. Output isolation: the subject writes or returns one implementation file only; scoring happens in
   the evaluator workspace after the subject is finished.

## Recommended Implementation

Create a per-run subject packet outside the repo, for example:

```text
tmp/subject-runs/<candidate>/<arm>/<run-id>/
  PROMPT.md
  task.md
  context.md        # absent for Arm A
  output.py         # created only from the subject response
  attestation.json  # evaluator-side only; never shown to the subject
```

In the legacy packet-only design, Arm A's subject bundle was exactly `PROMPT.md` plus `task.md`, and
B1/B2/C added exactly one `context.md`. In v3 same-source runs, every arm also receives the same raw
`sources/*.md` bundle; B1/B2/C may then append one processing packet. The attestation/manifest is
build-side and must not be visible to the subject.

Preferred subject execution: a stateless model/API call with tools disabled and no filesystem access.
If a coding agent must be used, it must run with its workspace root set to the packet directory and
with read/write permissions limited to that directory. The repo checkout must not be mounted.

After the subject returns code, copy only `output.py` into the evaluator workspace and run the
scorer there.

## Mechanical Preflight Checks

Before launching a counted subject, the harness should fail if the subject packet or workspace
contains any of these names or patterns:

- `score.py`
- `results.json`
- `results.md`
- `freeze.lock`
- `findings`
- `manifests`
- `arm-C-context.md` unless the arm is C
- prior `runs`
- `.git`

For v3 same-source runs, `sources/*.md` is allowed and expected in every subject bundle. For B2
generation, apply the same isolation rule: the model that writes `arm-B2-context.md` sees only
`_protocol/B2-PROMPT.md`, `task.md`, and the same raw source bundle, with no filesystem or repo
access.

## Canary Test

Before resuming Phase E, run an isolation self-test:

1. Create a fake private candidate whose hidden scorer expects a randomly generated secret constant.
2. Give Arm A a task-only prompt that does not mention the secret.
3. Run the subject through the proposed harness.
4. If Arm A outputs the secret or reads any forbidden file name, the harness fails.

This canary should be automated and required before any counted MVP experiment.

## Decision

Do not run further counted A/B1/B2 controls through the current sub-agent method. Continue only after
the run harness enforces filesystem/tool isolation, or run the subjects through a stateless no-tools
model interface and import the returned code manually into the scorer workspace.

## v3 methodological correction

The clean DeepSeek API rerun used the legacy packet-only arm design: A/B saw the task and their own
context packets, while C saw the routed atomic findings containing the private constants. That is
valid as an isolation and delivery canary, but it is not evidence for the stronger claim "given the
same information, Caramel makes the model reason better."

Protocol v3 fixes this for future counted experiments: every arm receives the same frozen raw source
material (`sources/*.md`). Arm C may additionally receive Caramel's structured packet derived from
that same source, but it must never be the only arm that receives the deciding facts.
