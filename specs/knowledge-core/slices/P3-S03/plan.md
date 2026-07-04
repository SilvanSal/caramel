# Implementation Plan — Prose-Showdown Fixes (R1–R5)

_2026-07-04 · Anchor slice: P3-S03 (step-spec.md in this directory) · Origin evidence:
`demo/prose_showdown_pilot/gaalas_21/experiment/results.md`_

## Fix-to-workstream map

| Fix | What | Workstream |
|---|---|---|
| R3 procedure claims | `claim_role: procedure` + ordered steps citing findings | WS1 (core) |
| R4 scope-aware gate | citing an out-of-scope claim blocks | WS1 (core) |
| R5 coverage honesty | incomplete coverage ⇒ assumption required | WS1 (core, enforcement) + WS2 (verdict production) |
| R2 applicability adjudication | selector proposes claim↔task bindings; packet quarantines ADJACENT | WS2 (experiment layer; product ingestion later) |
| R1 context control | rerun with parent-problem context to isolate task-ambiguity effect | WS3 (experiment) |
| — | review cluster on core diff (hard rule #2) | WS4 |

## WS1 — Core slice P3-S03 (src/caramel)

Contract: `specs/knowledge-core/slices/P3-S03/step-spec.md` (evals E-08.1…E-08.7).

| Step | File | Change | Status |
|---|---|---|---|
| 1 | `model.py` | `ClaimRole.procedure`; `ProcedureStep`; `Finding.steps` + Level-1 rules (procedure ⇒ non-empty strictly-ascending steps; steps illegal elsewhere); `BindingKind`, `SliceBinding`, `CoverageEnum`, `SliceManifest` | **DONE** |
| 2 | `route.py` | `load_manifest → SliceManifest` (decisive API change, no dual path); `RouteResult += adjacent, binding_status, coverage, coverage_note`; `step_cites` edges in corpus graph; quarantine after dirty logic (dirty wins); procedures route generative | **DONE** |
| 3 | `citegate.py` | `check_cite_or_flag(..., adjacent=frozenset(), coverage="unassessed")`; citing relation to adjacent finding ⇒ symbol status `out_of_scope` (blocking); `coverage == incomplete` and symbol cited without assumption ⇒ `coverage_assumption_missing` (blocking); both statuses in verdict file; `passed` updated | todo |
| 4 | `cli.py` | route command prints adjacent/binding_status/coverage; gate cite-or-flag accepts `--slice-manifest` (optional) to source adjacent set + coverage; exit semantics unchanged (fail on any blocking status) | todo |
| 5 | callers | update `demo/scicode_psd/experiment/build_packet.py` + `demo/prose_showdown_pilot/gaalas_21/experiment/build_packet.py` to the new `load_manifest`; regenerate both packets to temp and assert byte-identity with committed files (pin must hold — no-bindings manifests route identically) | todo |
| 6 | tests | new `tests/test_scope_binding.py` with E-08.1…E-08.7; run it plus existing route/citegate/model/golden tests; fix regressions the API change causes in existing tests (mechanical: seeds list → SliceManifest) | todo |

Scope guards (from step-spec): Tier-1 stays deterministic/offline — bindings are *declared*
adjudications, enforcement only; no new node types; absence of bindings = `unadjudicated`, never
silently complete.

## WS2 — Selector + adjudicated packet (demo layer)

The LLM half that *produces* bindings/coverage. Lives in `demo/prose_showdown_pilot/`, not core
(the deterministic/LLM boundary the constitution requires; product ingestion comes later via its
own slice).

1. `_protocol/SELECT-PROMPT.md` (frozen before use): input = task.md + the routed claim list
   (claims + scopes ONLY — no sources, no gold, no scorer); output = YAML: per claim id
   `binding: applies|adjacent` + one-sentence reason, plus `coverage: complete|incomplete` +
   `coverage_note` ("do the applying claims uniquely determine the computation?").
2. `build_side.py select` subcommand — same build model (`deepseek-v4-pro`, amendment #1),
   single-shot, verbatim-saved, sha256-logged. One shot, no re-rolls (same discipline as E1: if
   the selector adjudicates wrong, that is a counted result, not a defect to fix).
3. Deterministic writer: selector YAML → `manifests/slice-v2.md` (seeds unchanged, bindings +
   coverage added). The v1 `slice.md` stays frozen.
4. `build_packet_v2.py`: renders `## CLAIMS THAT BIND TO THIS TASK` / `## ADJACENT — verified but
   adjudicated OUT OF SCOPE for this task (do not use; reasons given)` / coverage verdict; when
   coverage is `incomplete`, the packet instructs: implement only what the binding claims
   determine and declare an explicit `ASSUMPTION:` comment for the rest.

## WS3 — Validation matrix (gaalas_21_v2)

New candidate `demo/prose_showdown_pilot/gaalas_21_v2/` — copies the frozen v1 corpus byte-for-byte;
v1 artifacts are never touched.

Two factors, four counted arms (N=5 each, v3 isolation machinery, new freeze):

| Arm | Task file | Packet | Isolates |
|---|---|---|---|
| A-ctx | task + parent-problem context | none | R1: was it task ambiguity? |
| C-ctx | task + context | v1 flat packet | context × old packet |
| C2 | bare v1 task | adjudicated packet | R2 effect alone |
| C2-ctx | task + context | adjudicated packet | combined fix |

Parent context = SciCode problem 21's own `problem_description_main` (absorption coefficient of
AlGaAs), verbatim, same for every ctx arm.

Pre-registered predictions (final values fixed at freeze): A-ctx 0–2/5 (ambiguity partially
resolved, assembly gap remains) · C-ctx 1–3/5 · C2 1–4/5 · C2-ctx 3–5/5.

Pre-registered reading:
- **Fixes validated** iff C2-ctx ≥ 4/5 AND C2 > 0/5 (v1 C baseline).
- **Quarantine insufficient** if C2 ≤ 1/5 while A-ctx also low → the absent bridging fact
  (Layer 1) dominates; record null, the remedy is a procedure claim (R3) authored from an
  expert/task source, not more selection.
- **Ambiguity was the story** if A-ctx ≥ 4/5 → v1 trap dissolves; candidate demoted to sanity row;
  fixes remain unvalidated on this task (need the next candidate).
- Selector binding wrong-way (m_r quarantined instead of m_h*) → counted as-is; C2 arms fail;
  honest negative for one-shot LLM adjudication; log verbatim selector output either way.

Budget: 1 selector call + 20 subject runs (~25 calls). All artifacts committed.

## WS4 — Review cluster

`/code-review` on the WS1 core diff (hard rule: never skip review); fix findings; separate
security-relevant eyes on: manifest parsing (untrusted YAML → pydantic), no path joins from
manifest input, determinism of new outputs. Commit after fixes; update
`specs/knowledge-core/STATUS.md` only as side effect (ship-mode).

## Execution order & commits

1. WS1 steps 3–5 → run tests (step 6) → commit `feat(core): P3-S03 …`
2. WS4 review → fixes → commit
3. WS2 selector + packet v2 → commit `feat(experiment): R2 selector …`
4. WS3 build candidate → freeze (predictions finalized) → screen nothing (Phase S already
   informed by v1) → counted 4×5 → collect → results.md + EXPERIMENT-INSIGHTS entry → commit
5. Memory update (discriminator-thesis file) with matrix outcome.

## Risks / honesty notes

- The `load_manifest` API change touches frozen v1 demo scripts; the byte-pin re-check (WS1 step
  5) is mandatory before any WS3 run counts.
- Existing test suite state is unknown ("messed up" per operator); regressions unrelated to
  P3-S03 are recorded, not silently fixed in this slice.
- WS3 cannot prove the product claim (still 1 task, pilot scale, L1) — it validates *these
  fixes'* mechanism, nothing broader. Claim ceiling unchanged.
- The selector is one LLM call adjudicating bindings; a correct-by-luck or wrong-by-luck outcome
  at N=1 selector-sample is acknowledged pilot noise (the production design would version and
  human-review bindings).
