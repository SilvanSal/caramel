# Design: Knowledge-Core (FINDINGS-SPEC v0.2 + Validator + Router + Gate)

_Feature ID: `knowledge-core` · Created: 2026-06-13_

> Designed against the concept's **Problem model** (concept §1), not the example domains.
> Scope = the **domain-semantic** sub-class via generative claims; the **numerical**
> sub-class is handled by **invariant-findings → tests** (concept Q5), not a separate engine.
> This design turns `verification-mechanism.md` §4 (the v0.2 delta table) into a concrete
> data model + tiered validators. Canonical operator overrides: `specs/current-decisions.md`.

## Architecture candidates considered

The hard architectural question is **where the symbolic spine lives and how the three tiers
(deterministic / propagation / semantic-judge) compose** over files-and-git with no database.
Three candidates were evaluated end-to-end.

### Candidate 1: Flat per-file validation, grep-style routing (the v1-shaped path)

**Description:** Each finding is validated in isolation by reading its single file; routing is
a keyword/tag grep over `claim:` fields and `id` tags (v1's actual mechanism, domain.md §3).
No assembled graph; closure is approximated by repeated greps.
**Tradeoffs:**
| Dimension | Assessment |
|---|---|
| Latency | Lowest per-file; but multi-hop closure needs N greps → re-reads, worse at scale |
| Cost | Zero LLM for structure; trivially offline |
| Operational complexity | Low to start; **cannot express transitive closure or JTMS propagation** — those are inherently graph operations |
| Team skill fit | Trivial (Python + regex) |
| Scalability ceiling | Breaks exactly where v2 must improve on v1: dependency-closure routing and dirty-propagation are not expressible as greps |

**Verdict:** Rejected — it cannot implement US-03 (closure) or US-05 (JTMS) at all; it *is* the v1 limitation v2 exists to fix (domain.md §3, RF-2026-06-12-005).

### Candidate 2: In-memory typed graph rebuilt from frontmatter each run; three tiers as layered passes (SELECTED)

**Description:** On each invocation the system parses all finding/source frontmatter into an
**in-memory directed multigraph** (NetworkX-class) keyed by node id, with typed edges; the
three tiers run as ordered passes over that graph — Tier-1 deterministic field/atomicity
checks, Tier-2 JTMS propagation + closure routing, Tier-3 semantic-judge proposers that write
draft verdicts back into frontmatter. Files-and-git remain the single source of truth; the
graph is a derived, disposable index rebuilt every run.
**Tradeoffs:**
| Dimension | Assessment |
|---|---|
| Latency | Rebuild is O(N) parse + O(V+E) traversal — milliseconds at 10²–10³ nodes; well within interactive budget |
| Cost | Tier-1/2 zero-LLM offline; Tier-3 is the only LLM cost, off the deterministic gate's critical path and free on local Ollama |
| Operational complexity | Moderate: one graph builder, three pass modules, one backend abstraction. No DB, no server, no persistence layer to manage |
| Team skill fit | Strong: Python library core + thin CLI (intake Q6=D), NetworkX is the named Graphify substrate, JTMS is a textbook algorithm |
| Scalability ceiling | Comfortable to 10³–10⁴ nodes in memory; beyond that the deferred Graphify/graph-engine path (Appendix A) is the upgrade, not a rewrite |

**Verdict:** Selected — it is the *only* candidate that expresses closure routing **and** JTMS propagation while honoring no-DB, state-in-files, and free-for-everyone; the graph-as-derived-index keeps git the source of truth (non-negotiable #1).

### Candidate 3: Persisted graph index (SQLite/JSON sidecar) with incremental updates

**Description:** Same typed graph as Candidate 2, but persisted to a `graph.json`/SQLite sidecar
and updated incrementally on each finding change, to avoid full rebuilds.
**Tradeoffs:**
| Dimension | Assessment |
|---|---|
| Latency | Faster on huge corpora (no full rebuild); negligible win at 10²–10³ nodes |
| Cost | Zero LLM, but adds a persistence + invalidation layer |
| Operational complexity | **High**: incremental invalidation is a cache-coherence problem; the sidecar can diverge from files — reintroducing the exact "two sources of truth" failure the inline-`contradicts` decision rejected (Implication 9) |
| Team skill fit | Adds a stateful subsystem to maintain and test |
| Scalability ceiling | Highest, but a SQLite sidecar is a database in spirit — brushes the constitution's no-DB lock and the "git is the only time index" principle |

**Verdict:** Rejected for v1 — the rebuild it optimizes is not a bottleneck at target scale, and the persisted index risks divergence from files (non-negotiable #1) and the no-DB lock. `graph/graph.json` stays a deferred Graphify *emit* (current-decisions §1), never a mandatory store.

**Selected: Candidate 2** — in-memory typed graph rebuilt per run, three tiers as ordered passes.

---

## Landscape constraints added after competitor deep-read

Claude's first architecture pass predated the `input/landscape-report.md` deep-read of
`grainulation/wheat`, `kage-core/Kage`, and `ether-moon/knowledge-distillery`. Those projects
do not overturn Candidate 2, but they sharpen what this feature must and must not become:

- **Against wheat:** do not position or design this as a generic AI research-brief compiler.
  The differentiator is narrower: source-entailment-checked domain claims that become code/test
  obligations through routing and cite-or-flag.
- **Borrow from Kage:** every route/gate invocation must re-check that cited sources, locators,
  excerpt material, and implemented-by references still exist. The graph is rebuilt every run
  specifically so stale evidence is suppressed at use-time, not only at author-time.
- **Against knowledge-distillery:** no SQLite vault, no curated "facts only" store, and no
  architecture that erases uncertainty. `draft`, `partial`, `neutral`, `assumption`, `disputed`,
  and `contradicts` are product-critical states, not UX noise.

This addendum strengthens, rather than changes, the selected architecture: files remain the
source of truth; the graph remains disposable; the moat remains the knowledge-code ontology.

---

## Architecture overview

```mermaid
%% Component diagram — knowledge-core, files-and-git only, no DB.
graph TD
    subgraph Inputs["Knowledge state (git-versioned markdown + YAML frontmatter)"]
        F["knowledge/findings/F-*.md<br/>(claims + typed edges)"]
        S["knowledge/sources/S-*.md"]
        D["knowledge/decisions/D-*.md"]
        SM["slice manifest<br/>(inputs/outputs/affected-node-types)"]
    end

    subgraph Core["caramel knowledge-core (Python library)"]
        P["Frontmatter parser<br/>→ in-memory typed multigraph"]
        T1["Tier-1: deterministic validators<br/>(schema, atomicity, verifiable,<br/>hash floor, non-vacuity)"]
        T2["Tier-2: JTMS engine<br/>(closure routing + dirty propagation,<br/>confidence-floor)"]
        T3["Tier-3: semantic-judge proposers<br/>(passage→claim, synthesis→derivation,<br/>contradiction) — writes DRAFT verdicts"]
        CB["confidence_basis deriver<br/>(evidence-record → confidence)"]
        G["Cite-or-flag gate<br/>(verified-eligibility checklist,<br/>implemented_by honor-assist)"]
    end

    subgraph Backend["Abstracted LLM backend (BYOK / local — non-negotiable #8)"]
        LL["LiteLLM-class adapter"]
        OL["Ollama (local NLI, default-free)"]
        CL["Claude API (BYOK, optional)"]
    end

    subgraph Consumers
        CLI["thin CLI: validate / route / gate / propagate"]
        CODER["Coder stage<br/>(cite-or-flag consumer)"]
        REV["Code-Reviewer (Stage 08)"]
    end

    F --> P
    S --> P
    D --> P
    P --> T1
    T1 --> T2
    T2 --> T3
    T3 -->|draft entailment/contradicts edges| F
    T1 --> CB
    CB --> G
    T2 --> G
    SM --> T2
    T3 -.NLI calls.-> LL
    LL --> OL
    LL --> CL
    CLI --> T1
    CLI --> T2
    CLI --> G
    T2 -->|verified + flagged claim sets| CODER
    G -->|deterministic verdict file| REV
```

The boxes on the left are the **only source of truth**: plain markdown files with typed YAML
frontmatter, versioned by git. On every run the **parser** reads those files into a throwaway
in-memory graph. Three passes then run over it: **Tier-1** checks each claim's shape (is it
one atomic, verifiable predicate? does the cited quote's hash match? is an invariant test
non-vacuous?); **Tier-2** is the symbolic "truth-maintenance" engine that walks the typed
edges to compute *exactly which verified claims a code slice depends on* (routing) and to mark
any claim **dirty** when a thing it rested on is retracted (propagation); **Tier-3** is the
optional neural layer that asks a local or BYOK model "does this source actually support this
claim?" and writes the answer back as a *draft* a human can override. The **gate** combines
these into a single computed pass/fail verdict. Every LLM call goes through one abstracted
backend so a user with only a local Ollama model — and no paid key — runs the whole thing.

```mermaid
%% Sequence — a finding being authored, validated, and routed to a coder, with the gate.
sequenceDiagram
    participant R as Domain-Researcher
    participant FS as Files+git
    participant V as Tier-1 Validator
    participant J as Tier-3 Judge (local/BYOK)
    participant CB as confidence deriver
    participant G as JTMS + Gate (Tier-2)
    participant C as Coder

    R->>FS: write F-017 (claim, supported_by, excerpt_sha256)
    R->>V: caramel validate F-017
    V->>V: atomicity + verifiable + hash + structure
    alt Tier-1 fails
        V-->>R: error list (split-required / unverifiable / missing field) → stays draft
    else Tier-1 passes
        V->>J: propose passage→claim entailment
        J->>J: NLI(premise=passage, hypothesis=claim)
        J-->>FS: write supported_by[].entailment = {verdict, method, model, checked_at}
        J->>CB: entailment verdict
        CB->>FS: derive confidence from confidence_basis
        V->>G: request verified-eligibility
        G->>G: checklist: atomic ∧ verifiable ∧ support ∧ basis ∧ no confirmed-contradiction ∧ (synthesis⇒derivation support)
        alt all pass
            G-->>FS: status: verified
        else any fail
            G-->>R: failing checklist items → draft/disputed
        end
    end
    C->>G: caramel route --slice manifest
    G->>G: closure over derived_from/supported_by/constrains, exclude dirty/unverified
    G-->>C: {generative claims (ground code), invariant claims (ground tests), flagged set}
    C->>G: caramel gate cite-or-flag <diff>
    G-->>C: verdict (implemented_by → verified? else assumption? honor_verdict surfaced for review)
```

When a researcher writes a finding, `validate` first runs the cheap deterministic checks; if
the claim is two claims in a trenchcoat, or unverifiable, or its quoted excerpt doesn't hash-
match, it is told exactly why and the finding stays a draft. Only if those pass does the
optional judge ask whether the source actually *supports* the claim and record its verdict.
Confidence is then computed from that evidence record — never from the model's own swagger.
The gate grants `verified` only when the whole checklist passes. Later, when a coder asks for
a slice's context, the router returns precisely the verified claims that slice depends on —
split into "claims that ground your code" and "claims that ground your tests" — plus a visible
list of anything excluded so nothing is silently dropped. Finally the cite-or-flag gate
confirms every domain-critical symbol either cites a verified finding or flags an assumption.

## Tech-stack choices

| Concern | Choice | Version | Reason |
|---|---|---|---|
| Language | Python (CPython) | **3.13** floor (3.14 allowed); see `tech-stack-research.md` | Constitution lock; NetworkX-native; Claude/Ollama clients; testable library + thin CLI (intake Q6=D). _Corrected from 3.11 by the tech-stack research phase (3.14.6 latest 2026-06; 3.13 = mature floor)._ |
| Package manager | `uv` | pin at first install | Fast, lockfile-producing, reproducible (tech-stack policy); single-tool resolve+run |
| Graph traversal | `networkx` | pin (BSD-3) | Named Graphify substrate; in-memory closure + JTMS; **no graph DB** |
| Frontmatter parsing | `python-frontmatter` + `PyYAML` (safe_load) | pin (MIT) | Thin typed YAML frontmatter; markdown-over-RDF (RF-010) |
| Schema validation | `pydantic` v2 | pin (MIT) | Declarative Tier-1 field/type contracts; deterministic, fast; clear error lists |
| CLI | `typer` | pin (MIT) | Thin wrapper over the library; no server framework |
| LLM backend abstraction | `litellm` | pin (MIT) | BYOK Claude default + Ollama local first-class; **never hardcode a provider** (non-negotiable #8) |
| Local NLI (Tier-3 default) | Ollama-served instruct model used in **NLI-verdict prompt mode** (entailment classification), swappable | model id pinned at Stage 02 | Free/local default; a dedicated small NLI checkpoint is a later optimization (verification-mechanism §6 open thread). The *interface* is fixed here; the *model* is a config value |
| Test runner | `pytest` | pin | Domain-specific assertions; golden-case harness |
| Lint / format / types | `ruff` + `ruff format` + `mypy` | pin | Type hints required on public funcs; mechanical pre-commit gates |
| Database | **None** | — | Constitution-locked; files + git + in-memory graph only |

> The Tier-3 *interface* (an `EntailmentJudge` returning `{verdict, method, model, checked_at}`)
> is fixed now; the concrete local NLI model choice is a tech-stack/Stage-02 tuning decision and
> is deliberately swappable behind the LiteLLM-class backend. Graceful degradation (US-07): if no
> judge is configured, Tier-3 is skipped and findings needing entailment stay `draft`.

## Data model — FINDINGS-SPEC v0.2

The model keeps v0.1's hard caps (**6 node types, 6 edge types, 5 provenance kinds**) and its
status vocabulary, adding the v0.2 fields from `verification-mechanism.md` §4. Each new field is
tagged **[schema-now] / [validator-now] / [judge-later] / [human-only]** per the brief.

### Node types (6, unchanged): `finding` · `source` · `decision` · `assumption` · `artifact` · `trap`
### Edge types (6, unchanged): `supported_by` · `derived_from` · `contradicts` · `implements` · `supersedes` · `constrains`
### Provenance kinds (5, unchanged): `evidence` · `synthesis` · `decision` · `assumption` · `convention`

> Edge directionality (current-decisions §4): `supported_by` finding→source; `derived_from`/
> `contradicts`/`supersedes` finding→finding; `constrains` finding→artifact/test; `implements`
> artifact→finding with the reverse `implemented_by` stored on finding frontmatter.

### Entity: `finding` (F-*.md frontmatter)

| Field | Type | Constraints | Tier tag · Notes |
|---|---|---|---|
| `id` | str | PK, immutable, `F-*` | [schema-now] |
| `type` | enum | `finding` \| `assumption` | [schema-now] |
| `kind` | enum | `evidence`\|`synthesis`\|`decision`\|`assumption`\|`convention` (the 5 provenance kinds) | [schema-now] |
| `claim_role` | enum | `generative`\|`invariant`\|`constraint` | **[schema-now]** — *generative* grounds code; *invariant/constraint* grounds tests (concept Q5) |
| `claim` | str | one independently-checkable predicate + required qualifiers; reject bare conjunctions | **[validator-now]** (RF-017) |
| `verifiable` | bool | `false` ⇒ cannot be `kind: evidence` | **[validator-now]** (RF-017) |
| `status` | enum | `draft`\|`verified`\|`disputed`\|`superseded`\|`retired` | [validator-now] — `verified` bound to checklist (US-02) |
| `confidence` | enum | `high`\|`medium`\|`low`\|`contested` — **derived**, must equal value computed from `confidence_basis` | **[validator-now]** (RF-018). `low` added to v0.1's set; `contested` retained but primarily driven by contradiction facet (see open-Q resolution) |
| `confidence_basis` | object | see sub-table; required for any non-`draft` finding | **[schema-now]** (RF-018) |
| `supported_by[]` | list(object) | required & non-empty when `kind: evidence` | see sub-table |
| `derived_from[]` | list(id) | required & non-empty when `kind: synthesis`; no cycles | [validator-now] |
| `derivation_entailment` | object\|null | `{verdict, method, checked_at}`; required for `kind: synthesis` to be `verified` | **[judge-later]** (RF-019) |
| `contradicts[]` | list(object) | `{id, status: draft\|confirmed\|rejected, proposed_by}` | **[schema-now] + [human-only] confirm** (RF-020) |
| `constrains[]` | list(ref) | finding→artifact/test refs (invariant claims) | [schema-now] |
| `implemented_by[]` | list(object) | `{path, symbol, relation, honor_verdict}` | see sub-table |
| `supersedes` | id\|null | finding→finding; no cycles | [validator-now] |
| `non_vacuity_check` | object\|null | result of mutation/counterexample run | **[validator-now where feasible]** (RF-021) |
| `non_vacuity_rationale` | str\|null | allowed only when a mechanical check is not feasible; rationale-only invariants are marked `review_required` and must not be used as proof-claim evidence | **[validator-now]** (RF-021) |
| `decision_ref` | id\|null | required when `kind: decision` | [validator-now] |
| `assumption_risk` | str\|null | required when `type: assumption`; `supported_by` must be empty | [validator-now] |
| `namespace` | enum | `build` \| `product` | [schema-now] — build-vs-product tag (intake Q5=C); single schema, explicit boundary |
| `created_at_graph` | str | git pin at creation, `git:<sha>` | [schema-now] — git is the only time index |
| `last_reviewed` | date | | [schema-now] |

**`supported_by[]` entry:**

| Field | Type | Constraints | Tier tag |
|---|---|---|---|
| `id` | str | resolves to a real `source` | [validator-now] |
| `locator` | str | passage pointer (`§3.2, Table 2`) | [validator-now] |
| `excerpt_sha256` | str | **required for HTML/arXiv sources**, optional for paywalled PDF (RF-005/Impl.10); recomputed from locally stored source excerpt/full-text material, never from the hash alone | [validator-now] — tamper/existence floor |
| `entailment` | object | `{verdict: support\|partial\|neutral\|contradict, method, model, checked_at}` | **[judge-now, proposer] + [human-only] on `partial`/contested** (RF-016) |

**`confidence_basis` object (RF-018):**

| Field | Type | Notes |
|---|---|---|
| `aggregate_entailment` | enum | `support`\|`partial`\|`neutral`\|`contradict` — deterministic fold over all `supported_by[].entailment` verdicts; any `contradict` wins, then `neutral`, then `partial`, otherwise `support` |
| `source_integrity` | enum | `green`\|`yellow`\|`red` |
| `evidence_count` | int | distinct supporting sources; `high` needs `≥ K_high` |
| `contradiction_scan` | enum | `none_found`\|`draft`\|`confirmed` |
| `parent_confidence_floor` | enum\|null | required for `kind: synthesis` |
| `human_signoff` | bool | optional expert tier (current-decisions §3) |

**`implemented_by[]` entry (RF-021):**

| Field | Type | Notes |
|---|---|---|
| `path` | str | file path (module/function granularity; no line-level provenance) |
| `symbol` | str | function/class name |
| `relation` | enum | `implements`\|`constrains`\|`tests`\|`assumes` |
| `honor_verdict` | enum\|null | `support`\|`partial`\|`neutral`\|`contradict` — **[judge-later, review-assist only, NOT a hard gate in v1]** |

### Entity: `source` (S-*.md frontmatter) — unchanged from v0.1

| Field | Type | Notes |
|---|---|---|
| `id` | str | `S-*` |
| `citation` | str | |
| `doi` | str\|null | |
| `retrieved_at` | date | |
| `integrity` | enum | `green`\|`yellow`\|`red` — `red` dirties every finding `supported_by` it (US-05) |
| `full_text_ingested` | bool | claim-level locators require `true` |

The deterministic hash check requires a local evidence body: either the relevant passage appears
in the source markdown body under the locator, or the source file points to a git-versioned local
extract. The validator must not fetch the web during Tier-1/Tier-2 validation.

### Confidence derivation rule (deterministic — US-04)

`confidence` is a pure function of `confidence_basis`. It may be stored for readability, but
the validator recomputes it and treats any mismatch as an error:

```
contested  if contradiction_scan == confirmed
low        if aggregate_entailment in {neutral, contradict} OR source_integrity == red
high       if aggregate_entailment == support AND source_integrity == green
              AND evidence_count >= K_high AND contradiction_scan == none_found
              AND (kind != synthesis OR parent_confidence_floor == high)
medium      otherwise
```
`K_high` is a config default (proposed **2**; conservative for high-risk domains, tunable —
verification-mechanism §6 open thread). Single-source `support` → `medium`, not `high`. The
validator recomputes and rejects any finding whose stored `confidence` disagrees.

### `verifiable:false` routing (resolves RF-017 open thread)

A `verifiable:false` claim cannot be `kind: evidence`. It is routed by intent: a build/process
choice → `kind: decision`; a project naming/style norm → `kind: convention`; an unevidenced
belief the build proceeds on → `type: assumption` (with `assumption_risk`). The validator
rejects `verifiable:false` + `kind:evidence` and surfaces the three legal targets.

## Tiered validator architecture (the v0.2 §4 delta, made concrete)

### Tier 1 — deterministic, now (no LLM, offline, byte-reproducible)
- Schema/field/enum/required-field validation (pydantic v2) including the v0.1 Level-1 rules.
- **Atomicity heuristic** (RF-017): reject bare conjunctions / multiple top-level predicates;
  require qualifiers (unit/threshold/population/method/scope) be present in-claim. Borderline
  cases flagged `split-required`, escalatable to a Tier-3 atomicity judge.
- **`verifiable` enforcement** and `verifiable:false`→non-evidence routing.
- **`excerpt_sha256`** tamper/existence floor (HTML required / PDF optional split).
- **`non_vacuity_check`** for invariant/constraint claims: where a mutation/counterexample run
  is feasible, the bound test must fail on a violating mutant. If that is not feasible,
  `non_vacuity_rationale` is allowed as an explicit escape hatch, but it marks the invariant
  `review_required` and cannot support a flagship "mechanically non-vacuous" product claim.
  (RF-021 — deterministic where feasible; rationale fallback is disclosed weakness, not moat.)
- **`confidence` derivation check** (the rule above).

### Tier 2 — JTMS graph propagation, now (deterministic NetworkX, offline)
- Treat `supported_by`/`derived_from`/`implements`/`constrains` as **justifications** (RF-020).
- **Closure routing** (US-03): transitive closure over those edges from a slice's seed set;
  exclude non-`verified` and `dirty`; return generative vs invariant sets separately + flagged.
- **Dirty propagation:** `disputed`/`superseded`/`integrity:red`/confirmed-`contradicts`
  invalidate every transitive dependent → **no `verified` survives a retracted justification.**
- `confidence(synthesis) ≤ min(parent confidences)` enforced as an extra constraint.
- Cycle detection on `derived_from`/`supersedes`.

### Tier 3 — semantic judges as proposers, local/BYOK (off the deterministic critical path)
- **passage→claim** entailment verdict (RF-016) — judge-now proposer; human on `partial`.
- **claim→claim** derivation entailment for synthesis (RF-019) — judge-later proposer.
- **contradiction / duplicate** detection — proposer only; **human confirms** (RF-020); the
  reliable engine is deferred (concept D4).
- **claim→code** honor verdict (RF-021) — review-assist mini-eval, **never a hard gate in v1**.
- All via the abstracted backend; **graceful degradation** if no judge is configured (US-07).

## How each architectural-impact finding is addressed

| RF id | Disposition in this design |
|---|---|
| RF-2026-06-12-001 | **Out of scope here (research engine is a separate feature).** The RCS-before-`supported_by` *process* constraint lands as the Tier-1 requirement that `supported_by[]` carry a `locator` + (Tier-3) entailment verdict before `verified`. Dynamic-tool-ordering belongs to Stage-01. |
| RF-2026-06-12-002 | `contradicts` is an inline lifecycle object; a `confirmed` edge between routed claims is gate-blocking; detection deferred, schema present now (US-02, US-05). |
| RF-2026-06-12-003 | Routing is **per-slice dependency-closure** (US-03), not per-session. Domain-specific *test cases* are the coder's job via invariant claims (Q5); benchmark harness is a separate feature. |
| RF-2026-06-12-004 | Calibrated abstention is first-class: `entailment: neutral` → stays `draft`; `type: assumption` carries `assumption_risk` (US-04, data model). |
| RF-2026-06-12-005 | `excerpt_sha256` required for HTML/arXiv evidence; cite-or-flag enforced at the **gate** not by convention; full status lifecycle in v0.2 schema (US-01, US-02, US-06). |
| RF-2026-06-12-006 | popPK plausibility bounds = `claim_role: invariant` claims with numerical bounds → coder tests (Q5). No popPK-specific engine in core. |
| RF-2026-06-12-007 | Benchmark domain selection — **out of scope** (deferred benchmark feature). Noted, no schema impact. |
| RF-2026-06-12-008 | Two-kind provenance honored: `kind: evidence` (source-backed) vs `synthesis` (computed, confidence-capped at `≤ min(parents)`); `contradicts` facet is additive over SOTA stores. |
| RF-2026-06-12-009 | Moat language is positioning, not schema; the **HC/CP error-vs-warning split** maps onto **gate-blocking `verified` (HC)** vs **review-assist `honor_verdict` / `convention`-kind warnings (CP)**. |
| RF-2026-06-12-010 | Markdown-over-RDF stated explicitly (NFR + below); assertion/provenance/identity/contested-ness kept as **separated facets** (`claim` / `supported_by` / `id`+`created_at_graph` / `contradicts`); nanopub versioning/retraction → status lifecycle. |
| RF-2026-06-12-011 | Benchmark/positioning — out of scope for this feature; no schema impact. |
| RF-2026-06-12-012 | CFL/numerical traps = the **numerical sub-class** → `claim_role: invariant` + `non_vacuity_check` → coder tests (Q5, RF-021). No numerical engine. |
| RF-2026-06-12-013 | Positioning (semantic grounding *complementary to* numerical validation) — recorded; design ships **no** numerical engine, leaving external validators as optional complements. |
| RF-2026-06-12-014 | Relay-loop vs shared-store is a Stage-01 concern; this feature's on-disk findings corpus *is* the world-model. No impact beyond honoring the manifest contract. |
| RF-2026-06-12-015 | **Build-only-the-knowledge-layer** is exactly this feature's scope; PaperQA2/FutureHouse/nanopub/Kosmos/SciCode are integrate/borrow, not built here. |
| RF-2026-06-13-016 | `supported_by[].entailment` verdict; `support` required for `verified`; hash kept as floor; local-NLI proposer + human on `partial` (Tier-1 floor + Tier-3 judge). |
| RF-2026-06-13-017 | `claim` = one decontextualized checkable predicate + qualifiers; `verifiable` flag; `verifiable:false`≠evidence (Tier-1). |
| RF-2026-06-13-018 | `confidence` derived from `confidence_basis`; never self-report; conformal deferred (US-04, derivation rule). |
| RF-2026-06-13-019 | `derivation_entailment` verdict for synthesis; neutral/contradict blocks `verified`; `confidence ≤ min(parents)` kept (Tier-2/3). |
| RF-2026-06-13-020 | Tier-2 **named a JTMS**; retraction dirties dependents; inline `contradicts {id,status,proposed_by}`, **human-only** confirm. |
| RF-2026-06-13-021 | `implemented_by[].honor_verdict` optional, **review-assist only**; `claim_role: invariant`⇒`non_vacuity_check` or rationale; sources indirect, so concern-not-mechanism. |

## Difficult-source / human-check boundary

Knowledge-core must represent uncertainty about source extraction separately from uncertainty
about the claim itself. A complex Excel workbook, nested PDF table, scan/OCR artifact, diagram,
or ambiguous locator can make the evidence material unreliable even when the downstream claim
is syntactically valid and otherwise well-formed.

V1 does not build a universal document parser. It consumes local excerpts/extracts plus
metadata produced by a research or ingestion stage. If that metadata marks the source material
as extraction-difficult, low-confidence, or locator-ambiguous, validation should surface a
`review_required` / human-check-required warning and preserve it into route/gate audit output.
This warning is not the same as `confidence: low`: claim confidence is derived from evidence
and entailment; extraction reliability records whether the local material is safe to trust
without a human checking the underlying file.

Recommended optional source/extraction metadata for v0.2+:

| Field | Type | Notes |
|---|---|---|
| `source_format` | enum/string | `html`, `arxiv`, `pdf`, `excel`, `ocr`, `diagram`, `other` |
| `extraction_method` | string | parser/tool/manual process that produced the local excerpt |
| `extraction_confidence` | enum | `high`\|`medium`\|`low`\|`unknown`; low/unknown can trigger review-required |
| `locator_ambiguity` | enum | `none`\|`possible`\|`ambiguous` |
| `human_checked` | bool | whether a human verified the excerpt/locator against the original material |
| `human_check_reason` | string|null | why review is needed or what was checked |

Gate behavior: do not silently promote hard-source evidence into flagship "mechanically
verified" product claims unless extraction reliability is clean or human-checked. The system
may still validate unrelated schema/hash/atomicity rules, but the audit trail must show the
human-check requirement.

## Constitution check (no non-negotiable violated)

- #1 state-in-files: graph is a derived per-run index; files+git are sole truth. ✓
- #2 cite-or-flag: enforced mechanically at the gate (US-06). ✓
- #3 mechanical gates: Tier-1/Tier-2 are deterministic, byte-reproducible verdicts. ✓
- #6 measured-correctness: benchmark is a *separate* feature; this builds the thin core it needs. ✓
- #8 free/BYOK/local: all LLM via LiteLLM-class; Tier-1/2 zero-LLM; Tier-3 runs on local Ollama; no paid dependency. ✓
- No DB / no RDF / no server / no line-level provenance / fixed ontology caps. ✓

_No choice in this design violated a non-negotiable; the Q&A gate did not fire._

## Open questions deferred to Slice-Planner

- Exact module decomposition (parser / tier1 / tier2-jtms / tier3-judge / gate / cli) into slices, and which slice owns the slice-manifest reader (shared with the deferred Mode-B router).
- Whether the Tier-3 `EntailmentJudge` ships as one slice with an Ollama default model pinned, or as an interface-stub slice + a model-selection slice (verification-mechanism §6 model choice).
- Concrete `non_vacuity_check` mutation harness scope vs `non_vacuity_rationale`-only for v1 (RF-021 open thread) — how much mutation is feasible before it becomes a domain-specific testing engine (which is out of scope).
- `K_high` default confirmation and per-domain override mechanism.

## Links

- Requirements: `specs/knowledge-core/requirements.md`
- Eval spec: `specs/knowledge-core/eval-spec.md`
- Verification mechanism: `specs/research/verification-mechanism.md`
- Baseline schema: `input/FINDINGS-SPEC.md`
- Slice plan: `specs/knowledge-core/slice-plan.md` (Stage 05)
