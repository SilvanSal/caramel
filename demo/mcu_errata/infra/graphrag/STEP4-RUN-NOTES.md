# Step 4 GraphRAG Run Notes

Date: 2026-07-04

## Corpus Decision

The runbook originally called for a subset-first index, but the operator explicitly overrode that
after cost review and requested the full corpus over DeepSeek. This run indexed both extracted
source texts:

- `SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt`
- `SAM-E70-S70-V70-V71-Errata-DS80000767J.txt`

The copied inputs and hashes are pinned in `full-corpus-manifest.json`.

## Settings That Worked

- GraphRAG: 3.1.0 from `C:\Users\Admin\Documents\System_PM\.venv`
- Default completion model: `deepseek-v4-flash`
- Community report model: `deepseek-chat`
- DeepSeek API base: `https://api.deepseek.com`
- Embedding model: `sentence-transformers/all-MiniLM-L6-v2`
- Embedding endpoint: local OpenAI-compatible server at `http://127.0.0.1:8123/v1`
- Vector size: 384
- Concurrent requests: 16
- Counted-run GraphRAG query mode choice: `local`

The final index output is committed under `output/`. Transient `cache/` and `logs/` are ignored.

## Runtime Compatibility Patch

DeepSeek rejected GraphRAG/LiteLLM API-level `response_format` parameters during
`create_community_reports`. The local venv was patched so `response_format` is not forwarded to
DeepSeek while GraphRAG continues to parse JSON locally. Details are in `LOCAL-PATCHES.md`.

This patch affects GraphRAG indexing/querying only. It is not subject-runner logic and does not
change the counted subject model discipline.

## Final Index Stats

`output/stats.json` reports:

- Documents: 2
- Total runtime: 804.468 seconds
- `create_base_text_units`: 4.227 seconds
- `extract_graph`: 458.953 seconds
- `create_community_reports`: 190.938 seconds
- `generate_text_embeddings`: 148.012 seconds

Final log metrics from the successful run:

- `openai/deepseek-v4-flash`: 2,265 attempted, 2,265 successful, 0 failed, 6,133,358 prompt
  tokens, 2,620,421 completion tokens, 8,753,779 total tokens. Cache hit rate 0.999558 on the
  successful replay because extraction results were reused after the DeepSeek response-format
  patch.
- `openai/deepseek-chat`: 180 attempted, 180 successful, 0 failed, 531,950 prompt tokens,
  183,206 completion tokens, 715,156 total tokens.
- `openai/sentence-transformers/all-MiniLM-L6-v2`: 245 attempted, 245 successful, 0 failed,
  722,184 prompt/input tokens.

GraphRAG recorded `cost_per_response: 0.0` for these providers, so this artifact reports token
usage rather than an inferred dollar cost.

## Sanity Queries

Query:

```text
For SAME70 revision A, what workaround is required when configuring MCAN nominal/data bit timing, including the TDCR/TDCF/TDCO handling?
```

Saved outputs:

- `queries/mcan-local.txt`: sane. It identified `MCAN_FBTP`/`MCAN_BTP` naming and that `MCAN_TDCR`
  with `TDCF`/`TDCO` does not exist on revision A, so TDC must not be configured.
- `queries/mcan-global.txt`: degenerate. Default global search said it could not answer from the
  provided data.
- `queries/mcan-global-level0.txt`: degenerate. Global search at community level 0 also could not
  answer.

Conclusion: use `local` GraphRAG search for counted GRAG contexts. Global search is too coarse for
these peripheral-register tasks in this index.
