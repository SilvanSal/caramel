# D7 recall backstop design

_2026-07-06. Experiment-layer only. No knowledge-core changes._

## Purpose

D7 adds an in-corpus recall backstop for coverage residuals: when a packet or manifest says
coverage is incomplete because a named fact is missing, the demo can navigate the already-ingested
corpus for that residual before escalating to re-read, ask-expert, or external research.

The motivating case is T8. The v4 coverage note says the extracted findings do not include the
XDMAC peripheral base address, yet the equal-source corpus contains the relevant product memory
mapping on datasheet p51. This is a recall failure, not an external knowledge gap.

The backstop is a proposer only. A FOUND result is a candidate fact with a verbatim quote and page
locator. It must pass the normal verification conventions in `demo/mcu_errata/knowledge/verification.md`
before any finding is materialized. The backstop never edits a packet, manifest, or counted arm
context.

## Corpus boundary

The corpus is exactly:

- `demo/mcu_errata/extracted/SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt`
- `demo/mcu_errata/extracted/SAM-E70-S70-V70-V71-Errata-DS80000767J.txt`

No PDFs, OCR, `knowledge/`, `sources/`, reports, previous packets, result files, generated code,
or F-037/vendor-header material may be used as source input.

## Navigation choice

Use the existing native PageIndex tree artifacts and machinery from D2:

- pinned PageIndex submodule: `VectifyAI/PageIndex @ f413c66fee0bfbb7291c389333f9cc1adac68d57`
- native workspace: `demo/mcu_errata/infra/pageindex/native-workspace/`
- builder/renderer adapter: `demo/mcu_errata/infra/pageindex_native.py`

Reason: D2 already paid the cost to build a non-degenerate native tree over the exact two extracted
documents, and the operator decision made native PageIndex the headline structure-aware baseline.
Reusing that tree tests the transferable PageIndex principle - tree navigation over document
structure - without rebuilding GraphRAG or adding another index. The deterministic workspace from
`pageindex_baseline.py` remains useful for offline tests and fallback parsing, but not the headline
D7 run, because D7 is explicitly about the structure-navigation gap filler.

If the native workspace is missing, the module should fail with an actionable message rather than
silently building a new tree. Rebuilding has LLM cost and is outside the D7 test-pair run unless the
operator explicitly asks for it.

## Model and telemetry

Navigation and synthesis use `deepseek/deepseek-v4-flash` through LiteLLM via PageIndex utilities,
with `DEEPSEEK_API_KEY` loaded from the repo `.env`. These are flash-model navigation calls only,
not counted subject calls. Every run records:

- model and provider route
- PageIndex pin
- input residual string hash
- selected page ranges and reasons per document
- retrieved page locators
- raw candidate JSON
- LLM calls, input tokens, output tokens, total tokens, and errors
- an estimated or provider-reported cost field

The D7 code does not call a provider SDK directly.

## Output contract

For each residual, the module writes a JSON record with one of two outcomes:

- `FOUND`: candidate fact, verbatim quote, source document, page locator, and provenance
  `in_corpus_backstop`
- `NOT_FOUND_IN_CORPUS`: honest no-find result, with the navigation trace preserved

The JSON is a proposal artifact, not a finding. A separate verification record must state whether
the quote supports the candidate fact before a finding is materialized.

## Test pair

Positive case:

- input residual string: `XDMAC peripheral base address`
- expected honest outcome: `FOUND`
- success criterion: datasheet p51 locator and a verbatim product-memory-map quote that includes
  the XDMAC base address
- contamination hazard: REPORT section 2.8 already says PageIndex navigates to XDMAC sections, and
  the T8 v4 packet itself contains the p51 product-memory-map line even while its coverage note
  declares the residual missing. The D7 run must therefore show the navigation trace and document
  that the module receives only the residual string plus the two extracted corpus files.

Negative control:

- input residual string: `rev-A MCAN_FBTP internal register layout`
- expected honest outcome: `NOT_FOUND_IN_CORPUS`
- success criterion: no candidate fact is returned from the extracted datasheet/errata corpus
- failure condition: any fabricated rev-A FBTP bit positions from the two-document corpus. The
  actual T1 gap was resolved only through the separate vendor-header/gap-filling path, which is
  outside this equal-source corpus.

## Scope limits

D7 must not touch:

- `demo/mcu_errata/arm-contexts/T8/CARAMEL*.md`
- any D6-owned packet delivery files
- counted manifests or frozen counted arm contexts

If the positive candidate is verified, materialize it as a new finding and verification record with
backstop provenance, but do not rebind or re-render any counted context. The counted T8 retest is
only a proposed operator-gated follow-up in the tracker.
