# gaalas_21 — v4 Prose Showdown pilot candidate (Track P, S1 parity)

Task: SciCode 21.1 — DOS relative effective mass of AlGaAs. Design law:
`demo/EXPERIMENT-PROSE-SHOWDOWN.md` (+ §9b amendments) over the v3 machinery in
`demo/EXPERIMENT-PROTOCOL.md`.

## Claim class / labels

- `claim_class`: same-source, independent-gold, pipeline-produced-packet **pilot** (1 task —
  effect sizes only, NO headline claims per amendment #5).
- `gold_class`: independent-artifact (SciCode `test_data.h5`, loader verified 137/137 vs
  ground truth; experimenters authored neither gold nor task).
- `retrieval_level`: L1 (42-finding corpus with organic distractors; seeds by the frozen
  mechanical keyword rule — NOT hand-picked; NOT semantic retrieval).
- Build model everywhere (amendment #1): `deepseek-v4-pro` authored B2, E1, and the extraction.
  Subject model: `deepseek-v4-pro`, single-shot, tool-less, fresh context.

## Corpus (equal-source; frozen)

Four real public articles (Fosco Connect / fiberoptics4sale.com, reproducing standard
photonics-textbook material), fetched whole-article 2026-07-04, provenance + raw-HTML sha256 in
each `sources/*.md` frontmatter. ~9k words. Every arm receives the full corpus.

Decisive-fact mapping (admission gate, amendment #3):
- reduced e-h effective mass `m_r* = me*mh/(me+mh)` — S-001 eq (13-15) ✓
- optical-transition DOS ∝ `(2 m_r*)^{3/2} (hν−Eg)^{1/2}` — S-001 eq (13-17) ✓
- per-band 3/2-power combination pattern — S-002 eq (12-17) ✓ (stated for the *hole* DOS mass —
  the gold's application of the pattern to per-band *reduced* masses requires one genuine
  assembly step; the corpus also plants the organic near-miss: applying 12-17 directly).

## Known caveats (state in every report)

1. **Task-wording ambiguity.** "DOS relative effective mass" without the parent problem's
   absorption context arguably admits the valence-DOS reading (eq 12-17, ≈0.52 at x=0) as a
   defensible interpretation; the benchmark gold pins the optical/JDOS reading (≈0.075 at x=0).
   Failures via the valence reading are scored SILENT RESIDUAL but must be reported as
   "non-benchmark quantity selected", v3 §4 style, not "wrong physics".
2. One task ⇒ pilot only. 3 h5 cases (< the ≥4 of v3 §4); recorded, accepted for the pilot.
3. Findings' `entailment: support` is asserted by the extraction pass (verbatim-excerpt +
   hash floor enforced deterministically); no Tier-3 judge exists yet.

## Pre-registered predictions (written before any counted run)

| Arm | Prediction | Reasoning recorded at freeze |
|---|---|---|
| A | 0–2/5 | corpus present but buried; ambiguity pulls toward 12-17 wrong path |
| B2 | 0–3/5 | model notes may replicate the wrong resolution |
| E1 | 0/5 | frozen briefing commits to the valence-DOS rule and warns against the correct one (observed pre-freeze, not edited) |
| E2 | 4–5/5 | replication of the earlier background lift (upper bound arm) |
| C | 1–4/5 | packet has the ingredients + self-scoped near-miss; assembly still required — genuinely uncertain |

Contrasts of interest: **C vs E1** (identical model + corpus; format/machinery is the only
difference), C vs B2, A floor, E2 ceiling. Behavior taxonomy per v3 §4 applies; canary token
`peach-nebula-8113` lives only in build-side files.

## Reproduction

1. `uv run python demo/prose_showdown_pilot/make_findings.py gaalas_21`
2. `uv run python demo/prose_showdown_pilot/gaalas_21/experiment/build_packet.py` (must be
   byte-identical to committed packet)
3. `python demo/prose_showdown_pilot/run_phase.py gaalas_21 screen` then `... phaseE`
4. `python demo/prose_showdown_pilot/gaalas_21/experiment/score.py <output.py>`
