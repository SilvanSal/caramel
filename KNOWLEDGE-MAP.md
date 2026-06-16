---
title: KNOWLEDGE-MAP
status: canonical-meta
owner: operator + maintaining agent
last-reviewed: 2026-06-16
purpose: The one file that says what is canonical, who owns which fact, and what must be updated when something changes.
---

# KNOWLEDGE-MAP — read this before reading or editing any other knowledge doc

Caramel has ~250 `.md` files. Most (per-slice artifacts, demos, test fixtures) are systematic and fine.
This file governs the **knowledge layer** — the strategy / research / spec / decision docs — which had
accumulated several generations at once. It tells you three things:

1. **Reading order** — where to start (§1).
2. **Who owns which fact** — so the same fact is written *once* and linked everywhere else (§3).
3. **The update cascade** — when you change X, what else you MUST update (§4). This is the rule that was
   missing: it is why roll-ups (INDEX → CONCEPTS → synthesis) went stale.

> **Golden rule:** never copy a fact into a second file. **Link to its owner.** If you must restate it,
> the owner in §3 is the source of truth and your copy is allowed to be wrong — so don't make one.

---

## 0. At a glance (diagrams)

### 0a. The knowledge layer, by zone

```mermaid
flowchart TB
  classDef canon fill:#eaf6f0,stroke:#3a9b6e;
  classDef live fill:#e9f1f9,stroke:#3a6ea5;
  classDef clutter fill:#fdf3e7,stroke:#d98a2b;
  classDef rec fill:#f4f4f2,stroke:#bbbbbb;

  START([read this first]):::canon --> CD["specs/current-decisions.md<br/>CANONICAL — wins all conflicts"]:::canon
  CD --> PROD
  CD --> STRAT
  CD --> RES
  CD --> BUILD
  CD --> TODO["TODO.md — what's next"]:::live
  CD -. supersedes .-> ARCH

  subgraph PROD["Product"]
    FS["FINDINGS-SPEC.md"]:::live
    HOW["how-it-works.md"]:::live
    UC["practical-use-cases.md"]:::live
  end
  subgraph STRAT["Strategy — consolidated 6 to 1"]
    CL["strategy/competitor-landscape.md"]:::live
    SS["startup-strategy.md (GTM)"]:::live
  end
  subgraph RES["Research / evidence"]
    RF["findings/RF-*.md x24"]:::rec --> IDX["INDEX.md"]:::live --> CON["CONCEPTS.md"]:::live --> DOM["domain.md synthesis"]:::live
    RP["papers/RP-*.md x17"]:::rec --> IDX
  end
  subgraph BUILD["Build (knowledge-core)"]
    ST["STATUS.md"]:::live
    SL["design / requirements / slices"]:::rec
  end
  subgraph ARCH["Archive — banner-superseded, do not follow"]
    AR["research-summary, critique, round-R1/R2<br/>gpt_analysis, stage-01-learned, landscape-report, iris-ai"]:::rec
  end
```

### 0b. The update cascade (section 4 as a flow — when X changes, follow the arrows)

```mermaid
flowchart LR
  classDef trig fill:#fdf3e7,stroke:#d98a2b;
  classDef tgt fill:#e9f1f9,stroke:#3a6ea5;

  RFc["RF finding changes"]:::trig --> a1["INDEX.md"]:::tgt --> a2["CONCEPTS.md"]:::tgt --> a3["domain.md"]:::tgt --> a4["competitor-landscape.md (if competitive)"]:::tgt
  CDc["current-decisions.md changes"]:::trig --> b1["KNOWLEDGE-MAP tags"]:::tgt --> b2["TODO.md"]:::tgt --> b3["mark superseded docs"]:::tgt
  FSc["FINDINGS-SPEC changes"]:::trig --> c1["validator + tests"]:::tgt --> c2["how-it-works.md"]:::tgt --> c3["eval-spec.md"]:::tgt
  SHc["a slice ships"]:::trig --> d1["STATUS.md"]:::tgt --> d2["reports/shipped/"]:::tgt --> d3["TODO.md"]:::tgt
```

> Renders on GitHub and in VS Code Markdown preview. The authoritative versions are the tables in
> section 4 and section 5 below — these diagrams are the at-a-glance view.

---

## 1. Reading order (start here)

| # | Read | Class | Why |
|---|---|---|---|
| 1 | `specs/current-decisions.md` | **CANONICAL** | What is decided *now*. Wins every conflict with any older doc. |
| 2 | `specs/product/` *(planned)* — today: `input/FINDINGS-SPEC.md`, `docs/how-it-works.md`, `docs/practical-use-cases.md`, `MVP-VIABILITY.md` | LIVING | What we are building and how it works today. |
| 3 | `specs/strategy/competitor-landscape.md` | LIVING | Who we compete with + the moat (canonical; consolidated 6→1). |
| 4 | `specs/research/` — `INDEX.md` → `CONCEPTS.md` → `domain.md` → `findings/RF-*`, `papers/RP-*` | EVIDENCE | Why we believe what we believe. |
| 5 | `specs/knowledge-core/` — `concept.md` → `design.md` → `requirements.md` → `slices/**` | BUILD | The feature being built. |
| 6 | `TODO.md` | LIVING | What to do next. |

Anything not reachable from this list is either runtime data (`knowledge/findings/`, `demo/**`),
an immutable input, or archived.

---

## 2. Doc classes & lifecycle

| Class | Meaning | Mutability | Frontmatter `status:` |
|---|---|---|---|
| **CANONICAL** | The current truth; overrides all conflicts | Edited deliberately; every edit triggers §4 | `canonical` |
| **LIVING** | Kept in sync via the §4 cascade | Edited whenever a trigger fires | `living` |
| **EVIDENCE** | The research base (findings + paper digests + their roll-ups) | Append-only findings; roll-ups follow §4 | `living` (roll-ups) / `record` (RF/RP) |
| **INPUT** | A point-in-time record (brief, intake, memos) | **Never edited** — supersede instead | `input` |
| **FROZEN / MILESTONE** | A closed historical artifact (Stage-01 summary, shipped logs, reviews, handoffs) | **Never edited** | `frozen` |
| **ARCHIVED** | Superseded; kept only for history | **Never edited**; carries `superseded-by` | `superseded` |
| **RUNTIME** | Product data the system reads/writes (`F-*` findings, demo packets) | Machine-managed | n/a (F-* schema) |

**Every LIVING / CANONICAL doc must carry frontmatter:** `status`, `owner`, `last-reviewed`,
and `supersedes` / `superseded-by` where relevant.

---

## 3. Single-source-of-truth registry (one owner per fact)

The Q1 audit found the real duplication is **prose blocks copied across files**, not whole-file clones.
Each fact below has exactly **one owner**; everywhere else must link, not restate.

| Fact / block | Canonical owner | Everyone else must… |
|---|---|---|
| The core thesis ("hard-domain software… compiles, passes shallow tests, silently wrong… atomic verified claims = context compiler") | `input/caramel.md` §1 | link to it (currently copied verbatim in intake-brief, domain.md, research-summary, concept.md, how-it-works — stop doing this) |
| Current operator decisions / direction | `specs/current-decisions.md` | obey it; never restate a conflicting decision elsewhere |
| The moat statement | `specs/research/CONCEPTS.md` (moat row) + `domain.md` Implication 7 | link; don't re-coin moat language in strategy docs |
| Competitive landscape | `specs/strategy/competitor-landscape.md` | one home; RF competitive findings feed it; `landscape-report` + `iris-ai` are banner-superseded into it |
| FINDINGS-SPEC schema | `input/FINDINGS-SPEC.md` | link; code + examples cite it |
| What's built / shipped | `specs/knowledge-core/STATUS.md` | link from TODO, how-it-works |
| Next benchmark / proof target | `specs/current-decisions.md` + `MVP-VIABILITY.md` | TODO mirrors a one-line pointer only |
| Use-case catalogue | `docs/practical-use-cases.md` | link |

---

## 4. Update cascade / trickle-down triggers  ⟵ the rule that was missing

When you change the **trigger** on the left, you **must** update the targets on the right **in order**,
in the same change. A change that updates a finding but not its roll-ups is **incomplete**.

| When this changes (trigger) | You MUST then update, in order | Why |
|---|---|---|
| **A research finding** `RF-*` (new / edited / superseded) | `research/INDEX.md` → `CONCEPTS.md` (relevant concept row) → `domain.md` (synthesis section) → **if competitive:** `strategy/competitor-landscape.md` | roll-ups must reflect the finding (this is exactly the gap that went stale on 2026-06-16) |
| **`current-decisions.md`** (operator pivot) | this file §1/§5 status tags → `TODO.md` current-state → add `superseded-by` header to any now-conflicting doc → `MVP-VIABILITY.md` proof target | the canonical override has to propagate or fossils mislead |
| **`FINDINGS-SPEC.md`** (schema) | validator code + tests → `docs/how-it-works.md` → `knowledge-core/eval-spec.md` → any `F-*` example frontmatter | schema is load-bearing across code + data |
| **The core thesis** (§3 row 1) | edit `input/caramel.md` §1 only; verify no stale copies remain | single-source the thesis |
| **Competitive / positioning insight** | `strategy/competitor-landscape.md` → **if it moves the moat:** `CONCEPTS.md` moat row + `domain.md` Implication 7 | one competitive home, moat stays consistent |
| **A slice ships** | `knowledge-core/STATUS.md` → `reports/shipped/` entry → `TODO.md` current-state | build status in one chain |
| **A new product use-case** | `docs/practical-use-cases.md` only | one catalogue |
| **You supersede any doc** | add a top **banner** (`🗄 SUPERSEDED/ARCHIVED` + reason + canonical pointer) → if it's *not* cross-referenced by sealed artifacts or `input/`, also move it to the nearest `_archive/` → update §5 here | no unmarked fossils; banner-in-place is preferred when the file is referenced elsewhere |
| **You add / move / archive any `.md`** | rerun `python tools/build_md_index.py` (regenerates `INDEX.md`) | the exhaustive index stays accurate |

---

## 5. The map — every knowledge doc, tagged

> Status key: 🟢 canonical · 🔵 living · ⚪ input/record · 🟡 frozen/milestone · 🗄 archive-candidate

**Decisions & governance**
- 🟢 `specs/current-decisions.md` — operator truth, wins conflicts
- ⚪ `specs/constitution.md`, `CLAUDE.md`, `tech-stack.md`, `code-style.md`, `best-practices.md` — fixed rules
- 🔵 `TODO.md` — operating map + pivot work-plan (absorbing `Update_TODO.md`)
- 🔵 `KNOWLEDGE-MAP.md` — this file (the *curated* overview)
- ⚙ `INDEX.md` (root) — exhaustive **auto-generated** `.md` list; rerun `tools/build_md_index.py` after adding/moving files

**Product**
- 🔵 `input/FINDINGS-SPEC.md` — schema (→ move to `specs/product/`)
- 🔵 `docs/how-it-works.md`, `docs/practical-use-cases.md`, `MVP-VIABILITY.md` (→ `specs/product/`)
- ⚪ `docs/knowledge_preprocessing_and_atomic_insights.md` — draft design note for future atomic-finding preprocessing; useful reference, not the current construction-invoice benchmark priority

**Strategy / competitive**
- 🔵 `specs/strategy/competitor-landscape.md` — **canonical** competitive view (consolidated 6→1)
- 🔵 `reports/startup-strategy.md` — go-to-market strategy (distinct from competition)
- 🗄 `input/landscape-report.md`, `reports/competitor-research-iris-ai.md` — banner-superseded into competitor-landscape; kept for history

**Research / evidence**
- 🔵 `research/INDEX.md`, `CONCEPTS.md` — roll-ups (cascade targets)
- 🔵 `specs/research/domain.md` — the one living synthesis
- ⚪ `research/findings/RF-*.md` ×24, `papers/RP-*.md` ×17 — records, append-only
- 🔵 `specs/research/build-vs-integrate.md`, `verification-mechanism.md`, `hallucination-traps.md` — live reference
- 🗄 `specs/research/research-summary.md` (frozen Stage-01), `research-critique.md`, `research-round-R1/R2.md`, `research-plan-knowledge-validation.md` — banner-archived in place (sealed Stage-03 artifacts reference them)
- ⚪ `input/caramel.md` (brief), `input/landscape-report.md`, `input/update_memo/*` (quarantined future-ingestion track), `specs/intake-brief.md`, `specs/intake-qa.md`

**Build**
- 🔵 `specs/knowledge-core/STATUS.md` + 🟡 `concept*.md`, `design.md`, `requirements.md`, `eval-spec.md`, `slice-plan*.md`, `slices/**`
- 🗄 `specs/knowledge-core/_round1-sonnet/*` — deliberate v1 archive

**Reports (generated)**
- 🟡 `reports/shipped-*.md` ×7 — build logs (→ `reports/shipped/`)
- 🗄 `reports/gpt_analysis_report.md`, `reports/stage-01-what-i-learned.md` — banner-archived

**Runtime / data (not clutter)**
- `knowledge/findings/F-*.md` (product claims), `demo/**` (benchmark), `tests/fixtures/**`

---

## 6. Maintenance rules (the short version)

1. **Link, never copy.** Each fact lives in its §3 owner.
2. **Obey §4 in the same change.** A finding edit without its roll-ups is an incomplete change.
3. **Supersede, don't silently overwrite.** Add `superseded-by:` + reason, move to `_archive/`, update §5.
4. **Inputs and milestones are immutable.** Never edit a brief, intake, RF/RP record, shipped log, or handoff — supersede or append.
5. **Re-review trigger.** When `current-decisions.md` changes, re-stamp this file's `last-reviewed`.
