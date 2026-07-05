# Code Review — P5-S05

_Code-Reviewer · 2026-07-05 · max (adversarial)_

**PASS.** This is the rung most able to launder a guess; the containment holds and is tested three
ways:

1. **No self-certification.** `build_research_claim` writes `status: draft` with a `supported_by`
   that carries **no** `entailment` verdict. `test_researched_draft_is_not_verified_eligible`
   confirms it is Tier-1-valid yet gate-ineligible (`entailment_not_all_support`) — it cannot route
   until an *independent* entailment verification promotes it
   (`test_entailment_verification_promotes_to_routable`). The gate is untouched and is the only path
   to routable.
2. **Fabrication caught by the floor.** `test_fabricated_source_rejected_by_excerpt_floor` shows a
   claim citing an absent source is rejected (`missing_local_evidence`) — no source file ⇒ no claim.
3. **Quality stays visible.** The researched source keeps its ladder tier (S01 cap + weak-source
   warning downstream) and the rejected-source log is written into the source body
   (`test_...materializes...` asserts both), satisfying "record what you rejected".

`materialize_found`/`escalate_not_found` are pure + offline (deterministic files, socket trap held).
The API caller is BYOK, off by default (missing key ⇒ exit 2 with guidance), `--dry-run` performs no
network, provider abstracted (openai/deepseek) — never hardcoded. No core (`src/caramel/`) change;
the runner *reuses* `validate`/`verify_eligibility` rather than reimplementing a gate.

No advisory. Correctly scoped to the protocol/demo layer; the live D2 run is deferred.
