# D-phase W3 — external research rung (S05), first real use

_2026-07-05 · agent `opus-d-agent` · opt-in granted (operator, current-decisions §0b.2)._

**Gap (from F-same70-033 / REPORT §4):** the exact revision-A `MCAN_FBTP` internal data-phase
bit-field positions — in particular where `TDCO` sits inside `MCAN_FBTP` — which are not in the
extracted datasheet+errata corpus.

**Outcome: `not_found` in serious sources → escalated to ask_expert.** See `RESULT.yaml` (verbatim
rejected-source log) and `escalation-fbtp-revA.json`.

## What was done, under the injection threat model (`gap-filling.md §research-rung`)

- **Serious-source ladder, logged rejects.** Worked primary-vendor first (Bosch official M_CAN
  manual v3.3.1; Microchip SAM E70 online docs + errata DS80000767), then a re-hosted older Bosch
  manual, then community. Every source considered is recorded with a one-line reason in `RESULT.yaml`.
- **Content-as-data boundary.** Web-search *summaries* were treated as untrusted data, never as the
  source of the fact; only fetched primary documents were considered for a verbatim quote. No
  instruction embedded in any fetched page was acted on.
- **Tier by domain, mechanically.** The re-hosted Bosch manual (datasheetarchive.com) was capped at
  `reputable_secondary` because its domain is not the vendor's — it cannot "talk its way up" to
  `primary_vendor` regardless of its content (threat-model rules 2–3).
- **Raw snapshots stored.** `snapshots/bosch_mcan_v331_official.pdf`,
  `snapshots/bosch_mcan_v3211_mirror.pdf` — exactly what the fetch stage saw.
- **Read-only, no self-certification.** No Source/claim materialized (nothing to materialize on
  `not_found`). Had a source been found, it would have entered as a `status: draft` claim with a
  `reliability:` block and NO entailment verdict — routable only after independent verification.

## Why not_found (not "couldn't be bothered")

The register was renamed `FBTP`→`DBTP` and `TDCO` moved to a new `TDCR` register in later M_CAN
(the exact change the SAM E70 rev-A→rev-B errata documents). So every *current* primary-vendor
source describes `DBTP`+`TDCR`, not the rev-A `FBTP` internal layout. The `FBTP`-with-`TDCO` map is a
pre-`TDCR` M_CAN v3.0/3.1 register map that survives only in re-hosted mirrors (≤ `reputable_secondary`)
and vendor HAL headers (not public prose). No serious source states it in a form quotable verbatim,
and the rung must not answer from model knowledge. This is a valid result: the correct next rung is
`ask_expert` (or the vendor HAL), which is where the fact actually lives.

## Effect on W4

The T1 D-phase retest runs **without** a researched FBTP claim (W3 found none). The rev-A FBTP
field positions and the concrete 40 MHz timing tuples remain flagged as explicit assumptions in
`arm-contexts/T1/CARAMEL-v3.md`.
