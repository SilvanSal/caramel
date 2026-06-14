# Shipped: routing + staleness — the graph layer works

_2026-06-14 · Phase P2 complete · follows "Phase P1 complete"_

## What you can now do

- `caramel route --slice <manifest>` — give it the findings a coding task starts from, and it
  returns the **full set of verified claims that task depends on**, split into *generative* guidance
  and *invariant/constraint* checks, with anything not-yet-trustworthy pushed into a **flagged**
  list (never silently dropped).
- `caramel propagate` — when a finding is disputed, superseded, loses its source integrity, hits a
  confirmed contradiction, or its local evidence goes missing, this marks **every finding that
  depends on it as dirty** — so a "verified" claim can never quietly stand on retracted evidence.

Both are deterministic and offline, and run over 1000 findings in well under a second.

## Why it matters

P1 could check one finding. P2 understands the **web** of findings: what depends on what, and what
silently breaks when one link is retracted. That stale-evidence guarantee is the thing generic
knowledge tools miss — caramel won't hand a coding agent a claim whose support has rotted.

## Where we go next

P3 — **cite-or-flag**: a build gate that blocks domain-critical code which neither cites a verified
finding nor flags an honest assumption. P2 built the graph semantics P3 stands on (verified +
not-dirty). After P3, the MVP-viability proof in `MVP-VIABILITY.md` runs.

_Detail: `specs/knowledge-core/slices/P2-S01..03/handoff.md`._
