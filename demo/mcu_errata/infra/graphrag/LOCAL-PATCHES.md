# Local GraphRAG runtime patch

GraphRAG 3.1.0 passes Pydantic response schemas through LiteLLM as API-level
`response_format` parameters. DeepSeek rejected that during `create_community_reports` with:

```text
OpenAIException - This response_format type is unavailable now
```

For this run, the local venv file below was patched so API-level `response_format` is not
forwarded to DeepSeek, while GraphRAG still performs local Pydantic parsing of the returned
JSON text:

```text
C:\Users\Admin\Documents\System_PM\.venv\Lib\site-packages\graphrag_llm\completion\lite_llm_completion.py
```

Patch summary:

```diff
+ kwargs.pop("response_format", None)
- if json_object and "response_format" not in new_args:
-     new_args["response_format"] = {"type": "json_object"}
+ if json_object and False:
+     new_args["response_format"] = {"type": "json_object"}
```

This is a runtime compatibility patch for DeepSeek's OpenAI-compatible endpoint, not a change
to subject execution.
