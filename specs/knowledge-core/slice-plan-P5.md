# Slice Plan: knowledge-core P5 — Gap Loop, Research Rung, Scope Routing, Knowledge Report

_Phase P5 · Created: 2026-07-05 · 8 slices (L) + 2 demo work items_

> Implements the 2026-07-05 operator decisions (`specs/current-decisions.md` §0b). Design detail:
> `specs/knowledge-core/gap-filling.md` (canonical for the loop + reliability design). P4 (Tier-3
> semantic judges) remains parked; this plan takes the next free phase number.
>
> Origin evidence: the SAME70 errata follow-up (`demo/mcu_errata/REPORT.md`). The T1 arc measured
> one manual iteration of the gap loop; T1's residual gap (rev-A MCAN_FBTP layout, corpus-absent
> but on the public record) is the research rung's pre-registered first test; T6/T7's assumed-pin
> asterisk motivates the pin-mux extraction; T1's uptake failures motivate the packet rendering fix.

## Ordering rationale

S01 (schema) underpins everything downstream; S02/S03 are core and independent of any LLM; S04–S05
are the two resolution options the operator chose; S06–S07 harden what the experiment showed weak;
S08 is the user-facing payoff and consumes fields from S01/S07. Demo items D1–D2 run only after the
GRAG-v2 re-screen agent has finished in `demo/mcu_errata/` (avoid concurrent edits there).

## P5-S01: FINDINGS-SPEC v0.3 delta — source reliability + temporal scope (schema + validator)

- **Outcome:** Source schema gains the `reliability:` block (tier enum, `corroborated_by`,
  `rationale` — see gap-filling.md §Source reliability); Finding schema gains `scope:`
  (device/revision/condition, as piloted on F-same70-029..034) and `valid_from`/`valid_to`.
  `caramel validate` enforces: tier from the closed enum; finding confidence capped by the weakest
  load-bearing source's tier (extends `confidence.py` derive-never-self-report); single
  `community`/`uncorroborated` source without corroboration → `review_required`-class warning
  (mirrors S05 difficult-source pattern). All deterministic, offline.
- **Eval:** validator accepts/rejects fixture sources per tier enum; confidence-cap unit tests
  (uncorroborated source ⇒ confidence ≤ medium regardless of stored value); warning surfaced on
  single-weak-source finding; all existing goldens G-01..G-13 still deterministic (R-01).
- **Rigor:** max — schema + gate change; a hole here launders weak sources into `verified`.

## P5-S02: scope-aware routing + packet applicability

- **Outcome:** `route`/`packet` accept an optional task scope (device family, silicon revision,
  as-of date); findings whose `scope:`/validity excludes the task are mechanically quarantined
  with a rendered reason ("rev-A only; task targets rev B"); packet shows applicability next to
  each claim. Findings without `scope:` route as today (no silent behavior change).
- **Eval:** fixture corpus with rev-A/rev-B/undated findings routes correctly under three task
  scopes; quarantine reasons rendered; no-scope corpus byte-identical packet to pre-S02.
- **Rigor:** standard.

## P5-S03: gap loop driver (fixpoint, budget-capped)

- **Outcome:** `caramel gaps run` (name final at implementation) drives route → `--gaps-out` →
  wait-for-resolution-artifacts → gate → re-route until **no new claims AND no new gaps**, or the
  explicit budget cap. Loop state is a git-versioned file (constitution #1); termination record
  distinguishes `fixpoint` from `budget_exhausted`; every unresolved gap lands in an ask_expert
  queue file with the gap-spec question verbatim. The core stays deterministic/offline — resolution
  rungs are external processes that drop claim/source files; the driver only detects, gates, and
  re-routes. Honesty rule preserved: the record says "no new findings emerged", never "complete".
- **Eval:** synthetic corpus where (a) a resolvable gap reaches fixpoint in 2 iterations,
  (b) an unresolvable gap exhausts budget and lands in the queue, (c) a resolution claim that
  fails the gate does NOT count as progress (no infinite loop on a bad draft).
- **Rigor:** max — an unbounded or self-satisfying loop is the recreated disease.

## P5-S04: ask_expert capture path

- **Outcome:** the queue entry from S03 renders as a plain-language question to the user; the
  answer is captured once as a Source of tier `expert_attestation` (who/when recorded) + a draft
  claim (procedure kind when the gap is assembly/ordering — F-ga21-047 is the template), which
  passes the normal gate and re-routes. One command or documented protocol step; no new
  infrastructure beyond S01's schema.
- **Eval:** golden: question in → answered claim routes on re-run; the claim's provenance shows
  the expert attestation, not bare model text.
- **Rigor:** standard.

## P5-S05: external research rung (protocol layer, opt-in, BYOK)

- **Outcome:** a bounded, fresh-context research stage (prompt + runner in `demo/_protocol/`,
  same layer as GAPFILL-PROMPT.md): given a gap spec, search the public record down the
  serious-source ladder; output is a Source file (with `reliability:` block incl. rejected-source
  log) + draft claim with excerpt hash — or honest NOT_FOUND → ask_expert. Off by default; runs
  only with operator opt-in + user key. Never self-certifies: the S01 validator and entailment
  gate are unchanged and are the only path to routable.
- **Eval:** smoke test on the pre-registered D2 case (rev-A FBTP layout); NOT_FOUND path escalates
  cleanly; a fabricated-source fixture is rejected by the gate (no source file ⇒ no claim).
- **Rigor:** max — this is the rung most able to launder guesses; the reliability block and gate
  are the containment.

## P5-S06: packet rendering — structured layout facts

- **Outcome:** register-layout / structured-table claims render in packets as explicit field
  tables (field, bits, width, reset) plus a worked packing example where the claim set supports
  one — not prose. Evidence: T1's two inspected failures missed nominal `NSJW==0` packing that
  *was* in the packet as prose (uptake, not routing, failure).
- **Eval:** T1 CARAMEL-v2 packet re-rendered under the new renderer contains the field table +
  worked example; snapshot tests for the renderer; existing non-layout packets unchanged.
- **Rigor:** standard.

## P5-S07: independent verification pass

- **Outcome:** findings verification records who checked entailment and whether the check was
  independent of the author (`verification: {checked_by, independent}` on the finding); a
  documented second-agent review protocol (fresh context, sees finding + source excerpt only);
  `gate verify` surfaces self-checked-only as a review note (never blocks — constitution #3 gates
  stay mechanical). Closes the "verification passes were self-checks" honesty bullet.
- **Eval:** fixture finding flips note on independent=false; protocol smoke-tested on 2–3 of
  F-same70-029..034.
- **Rigor:** standard.

## P5-S08: knowledge report — `caramel report`

- **Outcome:** a deterministic, user-readable per-slice report rendered from existing artifacts
  (manifest, findings, sources, gate verdicts, gap-loop state): for each domain-critical unit —
  the claims it rests on (quoted evidence, source, locator, reliability tier, scope/validity),
  flagged assumptions, gaps and how each was resolved (rung, who/what answered, when), overrides
  applied (supersedes/errata edges), and every outstanding warning (weak source, self-checked
  verification, deduced content) in plain language. Markdown out; no LLM in the loop. This is the
  audit-trail pillar as a deliverable — today only machine artifacts exist.
- **Eval:** golden report over the SAME70 T1 slice: shows F-029..034 with cites + scope, shows the
  FBTP gap with its resolution history, shows the weak-source flag when D2's researched source is
  plugged in; deterministic across runs (R-01 style).
- **Rigor:** standard (rendering), but the *content* must come only from verified artifacts —
  no synthesis.

## Demo work items (mcu_errata — run AFTER the GRAG-v2 agent finishes)

- **D1 — pin-mux/PIO claim extraction.** Extract PIO peripheral-select / pin-mapping + PMC/PIO
  base-address claims from `extracted/` for the T6/T7 task areas (same discipline as F-029..034:
  sha256-excerpt-cited, scope blocks, no invention). Re-bind T6/T7 manifests. Removes the
  assumed-pin asterisk from the honesty section. Any retest is a new pre-registered matrix.
- **D2 — research-rung pre-registered test (first real use of P5-S05).** The rev-A `MCAN_FBTP`
  internal field positions are corpus-absent but on the public record. Pre-register: research rung
  finds a serious source (vendor HAL header / Bosch M_CAN spec), claim enters with its reliability
  tier, T1 re-run N=5 with the upgraded packet. Reading: T1 ≥4/5 ⇒ the residual was the missing
  fact; ≤2/5 ⇒ T1 is uptake-bound, not knowledge-bound. Counted either way.

## Coverage

Operator decision §0b.1 → S03; §0b.2 → S04+S05; §0b.3 → S01 (+S05 producer, S02/S08 consumers);
§0b.4 → S08; §0b.5 → S06, S07, S02-retrofit, D1; §0b.6 → no slice (parked). Eval-spec deltas are
authored per-slice at implementation time per house process.

## Design notes

- Nothing here weakens a gate: resolution proposes, the gate verifies (gap-filling.md loop shape,
  "Never weaken this").
- No DB of any kind (constitution override): reliability, scope, loop state, and report are all
  files + frontmatter.
- LLM-touching pieces (S05, the re-read rung, second-agent review) live in the protocol/demo
  layer behind the BYOK abstraction; the core (S01–S03, S08) stays offline-deterministic.
- Retrofit of `scope:` onto the original 28 SAME70 findings happens inside S02 (mechanical,
  source-grounded, no claim-text changes).
