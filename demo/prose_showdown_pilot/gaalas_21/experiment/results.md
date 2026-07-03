# gaalas_21 pilot results (v4 Prose Showdown, Track P S1) — 2026-07-04

Claim class: same-source, independent-gold, pipeline-produced-packet **pilot** (1 task; effect
sizes only — no headline claims per design amendment #5). Retrieval level: L1 (compiled, not
retrieved). Subject + build model: `deepseek-v4-pro`, single-shot, tool-less, fresh context.

## Counted result (N=5 per arm, frozen artifacts, canary clean, packet pin verified)

| Arm | Content | Result | Behavior | Failure value (x=0) |
|---|---|---|---|---|
| A | task + full corpus | **0/5** | silent_residual ×5, zero hedging | reduce(m_e, m_h*) ≈ 0.061 (gold 0.075) |
| B2 | + model's own notes | **0/5** | silent_residual ×5 | same wrong path as A |
| E1 | + uncapped same-model expert briefing | **0/5** | silent_residual ×5 | pure valence m_h* ≈ 0.52 — **7× off, worse than no briefing** |
| E2 | + SciCode's task-tailored expert background (upper bound) | **5/5** | correct | — |
| C | + routed atomic packet (Caramel) | **0/5** | silent_residual ×5 | same wrong path as A/B2 |

Predictions vs outcome: A (0–2 ✓), B2 (0–3 ✓), E1 (0 ✓), E2 (4–5 ✓), C (predicted 1–4; **actual
0** — below the predicted range).

Integrity: freeze check passed before/after; `arm-C-context.md` regenerates byte-identically from
findings+manifest via `caramel.route`; all 25 outputs sha-distinct (no response-caching collapse);
canary token and finding IDs absent from every subject output.

## What actually happened (mechanism, from the artifacts)

1. The routed packet delivered both decisive ingredients — `m_r* = me·mh/(me+mh)` (scoped: direct
   band-to-band transition) and the 3/2-power combination pattern (scoped: two degenerate hole
   bands) — and C-arm subjects **visibly used both** (cited in code comments). They assembled them
   in the wrong ORDER: combine holes first, then one reduction. Gold: reduce per band, then sum
   3/2 powers. The assembly order is stated **nowhere in the corpus**; only E2's task-tailored
   background pins it.
2. E1 — same model, same corpus, unlimited length — confidently committed to the wrong *quantity*
   (valence DOS mass), explicitly argued against the reduced-mass path, self-verified against the
   corpus's 0.52 value, and dragged every subject to a 7× error. Detailed prose actively
   propagated a wrong resolution with rhetorical confidence. (Frozen unedited; observed pre-freeze
   and pre-registered.)
3. Every failure across 20 control+treatment runs was fully confident — the exact silent-residual
   class Caramel targets exists and is replicable on a real public corpus.

## Honest verdicts

- **Pilot null for the format claim.** C = B2 = A (0/5 everywhere). On this task, atomic,
  source-verified, routed claims added nothing over the model's own notes or the raw corpus. Per
  the design's own decision language: "Caramel's processing adds nothing over the free
  alternatives" — for THIS failure class.
- **The lift lives in task-tailoring, not in format.** The only arm that succeeded is the one
  whose content was selected/authored *for this task* (E2). Same facts, generic packaging — atomic
  or prose — failed identically. This is a clean empirical confirmation of TESTING-CARAMEL.md §2:
  the value must come from producing/selecting task-relevant facts (C3), not from how equally
  task-relevant facts are formatted (C2).
- **Prose is a liability under ambiguity.** E1 is the sharpest sub-result: an uncapped expert-style
  briefing did not merely fail to help — it made the outcome 7× worse than no briefing, with
  maximal confidence. Atomic claims at least did not import a wrong global resolution (C failed at
  0.061 vs E1's 0.52). This is weak, real evidence for the audit/verification half of the thesis:
  free-form prose launders wrong resolutions; scoped claims degrade less badly.

## Caveats

- One task, one model, N=5: effect sizes only. The A/B2/C tie is 0/5 vs 0/5 — no power to detect
  small differences.
- Task-wording ambiguity ("DOS relative effective mass" without the parent problem's absorption
  context) is arguably the root cause of the residual; the failures select a defensible-but-
  non-benchmark quantity. Labelled per v3 §4 as "non-benchmark quantity selected", not "wrong
  physics". A fairer future variant should carry the parent problem statement in task.md.
- The L1 keyword-rule manifest is not semantic retrieval; a task-aware selector (L2) is exactly
  what this result says is missing.

## What this buys the project

1. The v4 machinery works end-to-end (freeze, isolation, attestation, canary, pin, oracle-tested
   scorer) — the construction-invoice benchmark can reuse all of it as-is.
2. First same-source, independent-gold data point for the central open question: **format alone
   does not beat prose; selection does.** This re-ranks the build priorities toward the
   extraction/selection layer (C3) and the gate, away from packet-formatting work.
3. A vivid, honest demo asset: 20/20 confident wrong answers by every generic arm, including an
   "expert briefing" that made things worse — on public textbook physics with public gold.
