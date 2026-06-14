# Five-minute demo — 2D Ising critical temperature (the silent residual)

_Built 2026-06-14. A worked, end-to-end magic-demo corpus on SciCode's 2D Ising / Metropolis domain
(§8.14 of the preprocessing memo names it the recommended first domain). Everything below runs
against the deterministic P1–P3 core — no LLM, offline._

> **How this corpus was produced.** It was atomised by an agent (Claude) acting as the staged
> ingestion engine, then validated by the deterministic core — not hand-authored by the operator
> and not produced by an automated `caramel ingest` tool (that tool is a separate, future feature;
> see "Atomisation note" below). This is the memo's Milestone 2 "manual benchmark corpus", with the
> agent as the atomiser.

## The trap

`critical_temperature()` returns **2.0** — a plausible-looking number for `kT_c/J`. The exact
Onsager value is **2/ln(1+√2) ≈ 2.2692**. Wrong code compiles, runs, and looks fine; the error is
silent. Caramel catches it three ways: an invariant test derived from the finding, a routed packet
that hands the agent the correct value, and a cite-or-flag gate that blocks the symbol when its
evidence is retracted.

## The corpus

- **Sources** (`sources/`, with hashed passage blocks): `S-onsager-1944` (exact T_c, order
  parameter), `S-scicode-ising` (Metropolis rule, finite-size effect), `S-ising-scan` (a
  low-confidence OCR source — deliberately difficult).
- **Findings** (`findings/`, atomic, v0.2 schema): `F-ising-tc` (invariant — the T_c value),
  `F-ising-metropolis` (generative — the acceptance rule), `F-ising-finite-size` (constraint —
  finite-size caveat), `F-ising-coupling` (from the messy scan → `review_required`).
- **Code** (`code/`): `critical_temp.py` (wrong `2.0` + a `_fixed` correct version),
  `test_invariant.py` (the bound test derived from `F-ising-tc`).
- **Manifests** (`manifests/`): `ising-slice.md` (route seeds), `symbols.md` (the domain-critical
  symbol for cite-or-flag).

## The five-minute script

```bash
S=demo/ising/sources ; F=demo/ising/findings

# 1. Every finding is well-formed AND verified-eligible (hashes match the local passages, offline).
caramel validate --sources-dir $S $F/F-ising-tc.md          # tier1=ok  gate=eligible  PASS

# 2. Route the coding task → the agent gets exactly the checked claims it needs.
caramel route --slice demo/ising/manifests/ising-slice.md --findings-dir $F --sources-dir $S
#   generative: [F-ising-metropolis]      (guidance)
#   invariant:  [F-ising-finite-size, F-ising-tc]   (checks)
#   flagged:    []

# 3. THE TRAP — the invariant derived from F-ising-tc fails on the wrong code, passes on the fix.
#   wrong  critical_temperature()       = 2.000000  -> invariant FAILS
#   fixed  critical_temperature_fixed() = 2.269185  -> invariant PASSES

# 4. Cite-or-flag: the symbol cites the verified F-ising-tc → pass.
caramel gate cite-or-flag --manifest demo/ising/manifests/symbols.md --findings-dir $F --sources-dir $S   # pass

# 5. A difficult (OCR, low-confidence, unchecked) source is surfaced, not green-washed.
caramel validate --sources-dir $S $F/F-ising-coupling.md
#   ! review_required: source S-ising-scan needs human check (difficult format 'ocr'; extraction_confidence 'low'; locator ambiguous)

# 6. STALENESS — retract the Onsager source (integrity: red); propagate dirties F-ising-tc;
#    cite-or-flag then BLOCKS the symbol (it now implements a dirty finding).
caramel propagate --findings-dir $F --sources-dir <retracted-sources>     # dirty=['F-ising-tc']
caramel gate cite-or-flag --manifest demo/ising/manifests/symbols.md ...  # FAIL (blocked) exit 1
```

(Replace `caramel` with `.venv/Scripts/python.exe -c "import sys; sys.argv=[...]; from caramel.cli import app; app()"` until the console-script entry is installed.)

## What this proves (MVP-VIABILITY #2)

✅ one hard-domain trap · ✅ 5 local source excerpts w/ locators+hashes · ✅ 4 atomic findings
(≥1 generative, ≥1 invariant/constraint) · ✅ wrong + corrected implementation · ✅ an invariant
that fails on wrong / passes on corrected · ✅ a difficult source escalated to `review_required`.
Bonus: ✅ the staleness path (retraction → dirty → cite-or-flag block).

## Atomisation note (the open question)

These findings came out clean — none tripped `split-required` — because this domain has crisp
facts and the agent atomised carefully. That is **not** yet proof that automated atomisation is
reliable on messier domains. Strengthening, per the preprocessing memo, would mean: (a) a
candidate→verified lifecycle (extract candidate claims, then check atomicity + source faithfulness
before promoting to `verified`); (b) the Tier-3 atomicity judge (P4) to catch *prose* conjunctions
the deterministic `split-required` heuristic intentionally doesn't; (c) paper-clustering to avoid
false contradiction edges. The productized `caramel ingest` (LLM-backed, BYOK) that would let this
"run by itself" is a **separate future feature** — it needs the P4 LLM-backend abstraction and the
memo's RQ-01..RQ-10 research, and must keep FINDINGS-SPEC stable.

The next real test is the **Phase-0 experiment** (memo §9): does this routed atomic packet beat a
strong prose briefing on silent-error rate? That, not more infrastructure, is the decisive signal.
