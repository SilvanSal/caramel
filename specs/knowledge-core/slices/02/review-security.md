# Security Review — Slice S02

_Reviewer: Security-Reviewer · 2026-06-13 · Rigor: max_

**Why a security review for this slice:** S02 is a **correctness/enforcement path** on the trust
signal (`confidence`) that downstream `verified`-eligibility depends on. A bypass here would let
a self-reported `high` confidence survive into the gate. Reviewed for: input-trust handling,
offline guarantee, resource bounds, and enforcement-bypass.

## Verdict: **PASS** (1 advisory, none blocking)

## Trust boundary

- `check_confidence`, `derive_confidence`, and `fold_aggregate_entailment` perform **pure
  computation** over an already-parsed, schema-validated `Finding`. No file reads, no network,
  no subprocess, no `eval`/`exec`, no deserialization. The frontmatter parse (the actual
  untrusted-input boundary) is upstream in the CLI and already uses `SafeLoader` (S01
  best-practice). ✅
- **Offline guarantee upheld** (non-negotiable; design.md: "validator must not fetch the web").
  S02 adds zero I/O. The no-network assertion test belongs to S07's performance/golden harness;
  nothing in S02 introduces a network path to assert against. ✅

## Enforcement-bypass analysis (the real risk for this slice)

- Can a crafted finding self-report `high` and pass? No — derivation ignores the stored
  `confidence` for computing the licensed value and compares; a mismatch yields
  `confidence_not_derivable` (G-08 proves it). ✅
- Can a crafted finding self-report a favorable `aggregate_entailment` to manufacture `high`?
  No — when `supported_by[].entailment` verdicts exist they are **recomputed** and a disagreeing
  stored basis is itself flagged. The stored basis aggregate is only trusted when there are no
  per-source verdicts to fold (e.g. synthesis), where it is bounded by the parent-floor gate. ✅
- First-match-wins ordering cannot be gamed to skip the `contested`/`low` floors: `contested`
  and the `low` floor are evaluated **before** the `high` gate. ✅

## Resource / DoS

- `evidence_count` is an untrusted int from frontmatter, used only in a constant-time `>=`
  comparison — no allocation, no loop bound derived from it. A huge value cannot cause a DoS. ✅
- The fold is O(n) over `supported_by`, bounded by the finding file; no recursion, no
  backtracking. ✅

## Advisory (non-blocking)

1. **`evidence_count` is unconstrained in the schema.** A negative `evidence_count` is
   nonsensical but harmless to S02 (it simply fails the `>= K_high` test, never granting `high`).
   Recommend a `ge=0` constraint on `ConfidenceBasis.evidence_count` — but that is a **schema
   field constraint owned by S01/S03**, not S02 logic. Logged here, not fixed here, to respect
   slice ownership.

## Conclusion

No blocking security findings. The enforcement path is sound and the offline guarantee holds.
