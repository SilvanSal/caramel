# Handoff — P5-S04 → P5-S05

_Phase P5 · 2026-07-05 · Rigor: standard_

## Delivered
ask_expert capture path. New `src/caramel/askexpert.py`: `capture_answer(slug, answer, *, by, at,
findings_dir, sources_dir, claim_text?, question?, role?, rationale?) -> CaptureResult`. Writes an
attestation Source (`reliability.tier: expert_attestation`, `human_checked: true`, the answer as
its `p1` passage) + a claim citing it with the passage's real `excerpt_sha256`. The claim is
written `verified` iff `verify_eligibility` passes, else `draft` — the gate decides, not the
command. CLI `caramel gaps answer` (exit 0 verified / 1 draft).

**168/168 green** (162 + 6). Deterministic, offline. Reviews PASS. Golden: capture →
re-adjudicated manifest → `gaps run` fixpoint with the answered claim routed.

## For P5-S05 (external research rung — max rigor, protocol/demo layer, opt-in + BYOK)
- **Lives in `demo/_protocol/`** (same layer as `GAPFILL-PROMPT.md`), NOT in `src/caramel/` — it is
  the LLM-touching rung. Off by default; runs only with operator opt-in + user key. Never hardcode
  a provider (BYOK abstraction).
- Shape: a bounded, fresh-context research stage. Input = a gap spec. It searches the public record
  **down the serious-source ladder** and must record what it looked for and **rejected**, not only
  what it kept (`gap-filling.md §Source reliability`, rule 1). Output = a Source file (with the
  `reliability:` block incl. a rejected-source log) + a draft claim with an excerpt hash — **or**
  honest `NOT_FOUND` → escalate to ask_expert (S04).
- **Containment (the whole point):** the S01 validator + the gate are unchanged and are the ONLY
  path to routable. A fabricated source (no local `S-*.md` file / no matching passage) is rejected
  by the excerpt floor ⇒ no claim. Reliability tier stays visible forever (cap + warning + report).
- Reuse: the same file shapes `askexpert.py` emits (attestation Source + gated claim) are the
  template — the research rung emits the same two artifacts but with a *researched* source tier
  (`primary_vendor`/`standard_body`/… or `community`/`uncorroborated`), never `expert_attestation`.
- It plugs into S03 as a `resolver`: given the queue, it drops the researched Source + draft claim,
  and the next `gaps run` gates + routes them. The core stays offline; the rung is the injected
  side-effect.
- **Eval:** a prompt/protocol doc + a runner skeleton behind the abstraction; a fabricated-source
  fixture is rejected by the gate; the NOT_FOUND path escalates cleanly. The live D2 rev-A FBTP
  smoke test is **deferred** (needs the mcu_errata corpus, blocked by the concurrent agent) — note
  it, build the mechanism + fixtures.

## Carried advisories
- (S03) stalemate labels `budget_exhausted`. (S01) reliability cap scoped to direct sources.

## Next: P5-S05 — external research rung (max, protocol layer).
