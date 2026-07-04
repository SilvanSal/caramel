# GraphRAG arm

This workspace is for the `GRAG` baseline arm in the SAME70 errata qualification screen.

- GraphRAG version: 3.1.0 from `C:\Users\Admin\Documents\System_PM\.venv`.
- Completion models: `deepseek-v4-flash` for default GraphRAG extraction/query calls and
  `deepseek-chat` for community report generation, both through the OpenAI-compatible DeepSeek
  endpoint `https://api.deepseek.com`.
- Embeddings: local OpenAI-compatible server at `http://127.0.0.1:8123/v1` wrapping
  `sentence-transformers/all-MiniLM-L6-v2` with 384-dimensional vectors.
- Query mode pre-registered for counted runs: `local` search. This is the competent-practitioner
  choice for "configure peripheral X per the docs" because it retrieves fine-grained local
  register and errata context rather than high-level community summaries.
- Corpus decision: full extracted corpus. The operator explicitly overrode the earlier
  subset-first cost-saving plan on 2026-07-04.

Run the embedding server before indexing or querying:

```powershell
& 'C:\Users\Admin\Documents\System_PM\.venv\Scripts\python.exe' local_embedding_server.py
```
