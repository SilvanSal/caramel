# PageIndex Prep for Next Qualification Screen

Date: 2026-07-06

Status: prep done; counted screen remains operator-gated.

## What Was Built

PageIndex was installed only in the `demo/mcu_errata` experiment layer as a git submodule:

- Upstream: https://github.com/VectifyAI/PageIndex
- License: MIT
- Pinned commit: `f413c66fee0bfbb7291c389333f9cc1adac68d57`
- Commit date: 2026-07-03T20:20:31+08:00
- Commit subject: `fix: prevent KeyError crash and context exhaustion in TOC processing (#188)`

Committed support files:

- `demo/mcu_errata/infra/pageindex/README.md`
- `demo/mcu_errata/infra/pageindex/requirements-pageindex.txt`
- `demo/mcu_errata/infra/pageindex_baseline.py`
- `demo/mcu_errata/infra/pageindex/workspace/*.json`
- `demo/mcu_errata/infra/pageindex/build-metadata.json`

The renderer has two phases:

1. `build`: creates a PageIndex-compatible workspace from the extracted text page markers.
2. `render-samples`: renders SAMPLE contexts for T1, T6, and T8 from the frozen GRAG-v2 queries.

## Equal-Source Discipline

The PageIndex workspace is built over exactly these two files:

- `demo/mcu_errata/extracted/SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt`
- `demo/mcu_errata/extracted/SAM-E70-S70-V70-V71-Errata-DS80000767J.txt`

No PDF, `knowledge/`, source markdown, packet, result, freeze, score, or reference-trace files are
used as PageIndex sources.

The open-source PageIndex builder accepts PDF or Markdown, not raw extracted `.txt`. To preserve the
screen's equal-source rule, the prep uses the already-present `[[page N]]` markers in the extracted
text and writes a PageIndex-compatible workspace directly:

- one document record per extracted `.txt`;
- one cached page-content record per extracted page;
- one tree root per document with page nodes as the retrieval structure.

This is intentionally conservative. It tests PageIndex-style tree/page retrieval over the same
material other arms saw, without re-ingesting richer PDFs or giving PageIndex additional OCR/layout
signal.

## BYOK and Cost

Tree build cost:

- LLM calls: 0
- Input tokens: 0
- Output tokens: 0
- Cost: 0 USD

The 3.4 MB datasheet was not sent to an LLM. A native PageIndex PDF tree build over the datasheet
would likely be non-trivial and would need operator approval before running; this prep avoided that
path to respect the D2 pause rule.

Provider/key behavior:

- PageIndex upstream defaults to OpenAI-style examples, but its local code routes model calls through
  LiteLLM.
- The deterministic tree build in this prep requires no provider key.
- SAMPLE context rendering used the operator-configured `DEEPSEEK_API_KEY` from the existing local
  `.env`, model `deepseek-v4-flash`.
- If a future counted re-render chooses a different PageIndex mode/model, it must use only an
  operator-configured key for that provider. Do not substitute an unapproved provider.

SAMPLE render cost (`demo/mcu_errata/infra/pageindex/sample-render-metadata.json`):

- LLM calls: 3
- Input tokens: 59,356
- Output tokens: 7,944
- Total tokens: 67,300

These calls produced context samples only. They were not counted subject-API calls.

## SAMPLE Contexts

Rendered files:

- `demo/mcu_errata/arm-contexts/T1/PAGEINDEX-SAMPLE.md`
- `demo/mcu_errata/arm-contexts/T6/PAGEINDEX-SAMPLE.md`
- `demo/mcu_errata/arm-contexts/T8/PAGEINDEX-SAMPLE.md`

Observations:

- T1: retrieved the revision-A MCAN errata and modern DBTP/TDCR datasheet context, but the answer
  still reports MCAN0 base address, MCAN_BTP offset/layout, and rev-A MCAN_FBTP internal layout as
  missing. This looks weak for the T1 discriminator unless the counted re-render retrieves the newly
  grounded vendor-header material, which is outside this arm's equal-source corpus and therefore not
  allowed for PageIndex.
- T6: retrieved the TWIHS CLEAR erratum and nine-clock workaround, plus generic PIO/TWIHS pages, but
  the SAMPLE answer did not recover the exact TWIHS0 pin mux or base address. This is weaker than
  Caramel's post-D1 routed packet on the pin-mux point.
- T8: retrieved useful XDMAC setup pages and erratum 6.2. It surfaced the fixed-address byte/halfword
  workaround and the XDMAC_CC field table, but still reports the XDMAC base and some channel register
  offsets as not in sources.

These are observations, not predictions. The counted screen must re-render under its own freeze.

## Counted Screen Gate

Before PageIndex can be counted:

1. Write pre-registered predictions and readings for the selected tasks.
2. Re-render `PAGEINDEX.md` contexts under that freeze, not from these SAMPLE files.
3. Add the counted arm name to `demo/mcu_errata/infra/subject_runner.py::ALLOWED_ARMS`.
4. Create and commit a freeze lock covering the subject prompt, tasks, scorer/predicates, PageIndex
   contexts, PageIndex workspace/metadata, and renderer.
5. Obtain explicit operator authorization for counted subject calls.

No counted subject-API calls were made in this prep.

## Operator decisions (2026-07-06, via Fable session) — counted screen AUTHORIZED with riders

1. **Native tree build APPROVED.** Run PageIndex's own LLM tree build over the two equal-source
   docs before counting (operator-configured key; record calls/tokens/cost in build-metadata). The
   deterministic page-node workspace above must not be the headline baseline — a loss against a
   degenerate tree invites the GRAG-v1 criticism. It may be kept as a labelled secondary arm.
2. **Equal-source rule (pre-register verbatim).** The researched vendor-header knowledge (F-037 /
   `S-SAME70-DFP-3.0.10`, found by the B5 research rung) is a **gap-filling feature and is
   switched OFF for this baseline comparison** — a retrieval arm cannot expand its own sources, so
   including it would be unfair. Concretely: PageIndex sees exactly the two `extracted/*.txt`
   documents; the Caramel comparison arm for T1 is **CARAMEL-v4 (counted 0/5), not CARAMEL-v5**;
   the v5 gap-filled result (overall 1/5, good_fbtp 1/5→4/5, gold-adjacency caveat) is reported
   separately as the measured effect of the gap-filling feature, never folded into the
   equal-source comparison row.

Amendments (operator, same day — "ok to everything"):
3. **T8 format symmetry: +5 counted CARAMEL-v4 T8 calls approved (20 counted total).** T8's only
   Caramel numbers (pooled 3/8) predate the B1 renderer fix; re-render T8 under the current
   v4-mode renderer and count N=5 so all three Caramel comparison rows are same-format. (T1/T6
   v4 rows are already current: nothing subject-facing changed since their counted runs — P5-S10
   is report-side only, B-src changed cite ids/hashes but no claim text or locators.)
4. **GRAG-v2 counted rows go in the comparison table** (T1 0/3 · T6 0/3 · T8 0/3) alongside
   PageIndex — two baselines, not one; if PageIndex underperforms GRAG-v2, GRAG-v2 remains the
   binding baseline for any "beats standard tooling" claim.
5. **Selection rationale + scoping pre-registered:** PageIndex is the representative flagship of
   the structure-aware/vectorless retrieval paradigm (adoption, published long-doc claims, D1
   verdict), not a provably-best baseline; all conclusions are scoped to "the tested baselines,"
   never "all standard tooling."
