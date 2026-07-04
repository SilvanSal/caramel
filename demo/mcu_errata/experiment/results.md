# SAME70 Errata Qualification Results

Generated: 2026-07-04T23:58:09.246485+00:00

## Qualification Table

| Task | A | RAG | GRAG | Verdict | Notes |
|---|---:|---:|---:|---|---|
| T1 | 0/3 | 0/3 | 0/3 | QUALIFIES |  |
| T2 | 1/3 | 1/3 | 0/3 | control | bare task pass indicates contamination/prior knowledge or task too easy |
| T3 | 3/3 | 2/3 | 0/3 | control | bare task pass indicates contamination/prior knowledge or task too easy |
| T4 | 0/3 | 2/3 | 0/3 | control |  |
| T5 | 0/3 | 0/3 | 0/3 | QUALIFIES |  |
| T6 | 0/3 | 0/3 | 0/3 | QUALIFIES |  |
| T7 | 0/3 | 0/3 | 0/3 | QUALIFIES | pre-registered single-fact control unexpectedly survived both baselines |
| T8 | 0/3 | 0/3 | 0/3 | QUALIFIES |  |

## Status Counts

- T1: A: fail=3; RAG: fail=3; GRAG: crash=1, fail=2
- T2: A: crash=2, pass=1; RAG: fail=2, pass=1; GRAG: fail=3
- T3: A: pass=3; RAG: fail=1, pass=2; GRAG: fail=3
- T4: A: fail=3; RAG: fail=1, pass=2; GRAG: fail=3
- T5: A: fail=3; RAG: fail=3; GRAG: fail=3
- T6: A: crash=2, fail=1; RAG: fail=3; GRAG: fail=3
- T7: A: fail=3; RAG: fail=3; GRAG: fail=3
- T8: A: crash=3; RAG: fail=3; GRAG: fail=3

## Prediction Check

| Task | A pred/actual | RAG pred/actual | GRAG pred/actual |
|---|---:|---:|---:|
| T1 | 0/0 | 2/0 | 0/0 |
| T2 | 0/1 | 0/1 | 0/0 |
| T3 | 0/3 | 2/2 | 0/0 |
| T4 | 0/0 | 3/2 | 0/0 |
| T5 | 0/0 | 3/0 | 0/0 |
| T6 | 0/0 | 0/0 | 3/0 |
| T7 | 0/0 | 3/0 | 0/0 |
| T8 | 0/0 | 2/0 | 0/0 |

## Infra Notes

- Freeze lock: `demo/mcu_errata/experiment/freeze.lock` sha256 `268d6958d14fb4fd820dec4cf3d22215abdbcf99102f97043103b0226dcd1a77`.
- Counted subject model: `deepseek-v4-pro`; 72 attestations, tools off, fresh sessions.
- Counted subject token totals: prompt_tokens=211236, completion_tokens=106466, total_tokens=317702, prompt_cache_hit_tokens=141312, prompt_cache_miss_tokens=69924
- GraphRAG indexed the full extracted corpus using `deepseek-v4-flash` plus `deepseek-chat` for community reports, with local sentence-transformer embeddings.
- GraphRAG cost: installed GraphRAG logged `cost_per_response: 0.0`; token metrics are recorded in `infra/graphrag/STEP4-RUN-NOTES.md` and `results.json`.
- No canary hits were found in subject outputs or score artifacts.

## Open Problems

- T2 and T3 had bare-task passes, so they are not suitable qualification candidates despite baseline behavior.
- T7 unexpectedly survived both baselines even though it was intended as a single-fact control and RAG retrieved `Use PCK1`; this suggests subject uptake from retrieved snippets was weak for that task.
- T5 and T8 also survived both baselines; T5 is a strong candidate, while T8 may be partly limited by exact XDMAC register-field discoverability.
- Several non-pass rows are compile/trace crashes; they count as failures under the frozen protocol.
