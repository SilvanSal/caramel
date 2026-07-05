# Step Spec: P5-S05 — external research rung (protocol layer, opt-in, BYOK)

_Phase P5 · Rigor: max · 2026-07-05_

## Outcome
A bounded, fresh-context research stage that, given a gap spec, searches the public record **down
the serious-source ladder** and emits a Source file (with a `reliability:` block **and a
rejected-source log**) + a **draft** claim with an excerpt hash — or an honest `NOT_FOUND` that
escalates to ask_expert (S04). It lives in the **protocol/demo layer** (`demo/_protocol/`, same
layer as `GAPFILL-PROMPT.md`), **off by default**, opt-in + user-supplied key (BYOK, never hardcode
a provider). It plugs into the S03 loop as a `resolver`.

**Containment — this is the rung most able to launder guesses, so the gate is unchanged and is the
only path to routable:**
- The researched claim is written **`status: draft` with no `entailment` verdict**. It is therefore
  a valid Tier-1 finding but **not verified-eligible** — it cannot route until an *independent*
  entailment verification (Tier-3 judge / S07 / human) confirms the quote entails the claim and
  promotes it. The research rung **never self-certifies**.
- A fabricated source cannot become knowledge: the S05 excerpt floor recomputes the hash from the
  **local** passage, so a claim citing a non-existent source (or a passage that does not match) is
  rejected (`missing_local_evidence` / `excerpt_hash_mismatch`) — no source file ⇒ no claim.
- The reliability tier stays visible forever (S01 cap + weak-source warning + S08 report); the
  rejected-source log records what the rung looked for and discarded (`gap-filling.md §Source
  reliability`, rule 1).

## Eval
- E-P5-05.1 `test_found_result_materializes_draft_claim_and_source` — a found result writes a
  researched Source (tier from the ladder, rejected-source log present) + a **draft** claim citing
  it with a matching excerpt hash.
- E-P5-05.2 `test_researched_draft_is_not_verified_eligible` — the draft is Tier-1-valid but the
  gate reports `entailment_not_all_support` (cannot route until entailment is independently verified).
- E-P5-05.3 `test_entailment_verification_promotes_to_routable` — adding `entailment: support` +
  `status: verified` (the independent gate step) makes it validate + gate-eligible.
- E-P5-05.4 `test_fabricated_source_rejected_by_excerpt_floor` — a claim citing an absent
  source/passage is rejected by `validate` (no source file ⇒ no claim).
- E-P5-05.5 `test_not_found_escalates_to_ask_expert` — `NOT_FOUND` writes an ask_expert escalation
  with the refined question; no claim is written.
- E-P5-05.6 `test_materialize_deterministic_and_offline` — byte-identical files across runs; the
  materialize/escalate path performs no network.

## Design — files (protocol/demo layer)
- `demo/_protocol/RESEARCH-PROMPT.md` (new) — the fixed research meta-prompt (serious-source
  ladder, rejected-source log, strict YAML output, "never answer from your own knowledge").
- `demo/_protocol/research_runner.py` (new) — `materialize_found(...)`, `escalate_not_found(...)`
  (pure, offline, gate-enforcing via `caramel.validate`/`verify_eligibility`) + a BYOK single-shot
  API caller (`--dry-run` writes bundle/attestation without a call; requires a key otherwise; off
  by default). Same BYOK/dotenv/attestation shape as `subject_api_runner.py`.
- `tests/test_research_rung.py` — imports the offline materialize/escalate helpers (no network).

## Scope guards / deferrals
No core (`src/caramel/`) change — the gate/validator are reused unchanged. **Deferred:** the live
D2 pre-registered rev-A FBTP smoke test needs the mcu_errata corpus (blocked by the concurrent
GRAG-v2 agent) — build the mechanism + fixtures here, defer the live run alongside D1/D2.
