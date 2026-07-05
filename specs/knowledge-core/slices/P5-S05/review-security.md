# Security Review — P5-S05

_Security-Reviewer · 2026-07-05 · max_

**PASS** (no findings). This is the only S1–S8 piece that touches the network, and it is correctly
fenced:
- **Opt-in + BYOK.** The API path runs only with a user-supplied `OPENAI_API_KEY`/`DEEPSEEK_API_KEY`;
  absent a key it exits 2 with guidance. `--dry-run` writes the bundle and makes **no** call. The
  provider is abstracted (URL/payload chosen by `--provider`), never hardcoded — matches the
  constitution's BYOK-only rule and the `subject_api_runner.py` precedent.
- **Core stays offline.** The tested surface (`materialize_found`/`escalate_not_found`) performs no
  network — `test_materialize_deterministic_and_offline` installs a socket trap and it holds. The
  research output is *materialized into files and gated*; it never enters the corpus as trusted text.
- **Path safety.** `slug` is matched against the filename-safe allow-list before `S-research-<slug>`
  / `F-<slug>` are built. YAML is emitted via `safe_dump` and read back via SafeLoader frontmatter.
  The model's returned quote/citation are treated as untrusted data — written into a passage/body,
  never executed, and the claim built from them must still clear the excerpt floor + entailment gate.

The threat this rung poses — laundering a hallucinated fact into routable knowledge — is closed by
the draft-only + entailment-gate + excerpt-floor triad, verified in the code review. No key or
secret is logged.
