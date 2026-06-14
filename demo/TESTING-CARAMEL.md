# How to test whether Caramel works — and why most tests don't

> **Status: foundational. Read before designing any Caramel experiment.**
> This document exists because we repeatedly built tests that *looked* like they proved Caramel
> but actually proved nothing, or proved something already known. It captures the hard-won
> distinctions so we stop wasting runs. Companion: `EXPERIMENT-PROTOCOL.md` (mechanics),
> `EXPERIMENT-INSIGHTS.md` (results log).

## 1. The three claims we kept confusing

Almost every disagreement about "does Caramel work" dissolves once you separate these:

1. **C1 — Knowledge helps.** Give a model the right formula/convention/background and it often passes.
   **This is already proven and trivial.** SciCode published it ("all models improve substantially
   with background"); we re-confirmed it (4 hard-tier substeps flipped 0/5 → ~5/5 once given the
   expert background). Re-proving C1 tells us nothing about Caramel.

2. **C2 — Caramel helps a model use the *same* information *better*.** The intended v3 "equal-source"
   claim: all arms get the same source, Caramel differs only in *processing*. On single-fact tasks
   this **collapses into "just paste the formula"** (see §2).

3. **C3 — Caramel produces / selects the *right* decisive facts from *messy* evidence.** This is the
   **real product claim** ("context compiler"). **It is the one we have never cleanly tested — and,
   critically, the one the current code does not implement (see §4).**

When someone says "Caramel works," ask: *which claim?* C1 is free. C2 is weak. C3 is the product.

## 2. Why correctness tests collapse (the circularity)

Caramel's output is **verified facts sitting in the context window.** At code-generation time, *any*
equivalent facts — pasted by hand, written by the model itself, distilled by an expert — produce the
**same code**. Therefore:

> **You can never show Caramel beats "paste the equivalent facts" at the *use* step. That comparison
> is circular.**

Caramel's value, if it exists, is entirely in **producing and selecting** the facts — which is
**invisible** in a one-substep, one-formula task. This is why every single-formula test collapses:

- **MEELS** — invented private constant, *withheld from the controls*. Rigged; hollow.
- **PSD (scipy gold, equal-source)** — the cheap model just *read the convention from the source*;
  Arm A scored 5/5. No lift.
- **GaAlAs / DBR / any "implement this physics formula" substep** — the "knowledge" *is* a formula;
  handing it over = handing the answer. Same shape as MEELS, only fair (public + equal-source)
  instead of rigged. Still proves at most C1.

**Rule: a task where "having the fact" == "having the answer" cannot distinguish Caramel from a
paste.** Single decisive formula ⇒ not a valid Caramel test.

## 3. The only two regimes where Caramel can be distinguished

Both are about fact **production/selection**, never fact use:

- **Routing** — the decisive facts are buried in a corpus **too large / too noisy to paste**. Caramel
  selects the right slice; a raw dump drowns the model; naive retrieval brings junk. *A single formula
  never needs this.* This is the real "context compiler" claim.
- **Verification** — the model, asked to produce the fact itself (own notes / recall), confidently
  produces the **wrong** convention, and Caramel's **cite-or-flag** (claim checked against source,
  unsupported ⇒ flagged) is what prevents the silent error. Narrower, but real.

Everything else is "we pasted the answer."

### The competitors ARE the baselines — and the seam is verification, not retrieval

Full competitive landscape: `input/landscape-report.md` (Neo4j/GraphRAG competitor class, naive RAG,
codebase-KG like Prometheus, DomAgent). For *testing*, those competitors are literally the arms to
beat: **bare model · model + RAG (vector) · model + GraphRAG (Neo4j / LLM-graph-builder) ·
long-context dump · agentic search.**

Critical strategic call (converges with `landscape-report.md`): **do not try to beat GraphRAG at
routing/retrieval.** That is its mature home turf, and "C beats a dump" is gameable by padding. Beat
it where it *structurally cannot follow* — the **warrant contract**: GraphRAG retrieves related
chunks but never proves a claim is *entailed by its source*, never assigns
`verified/partial/contradict/dirty`, and never gates generated code on a verified claim. So the
defensible smoking gun is **verification**: *same agent, same task, domain-wrong baseline — Caramel
catches/flags the silent domain error that model+GraphRAG passes straight through.* This is also the
**more buildable** half: the gates already exist in `caramel/`; only the LLM extraction front-end is
missing (§4).

## 4. The load-bearing fact: Caramel does not implement C3 yet

Read the code before designing the C3 test. `caramel/` today is:

- `route.py` — **dependency-closure** router: given a **manifest that names the seed findings**, it
  returns their transitive closure. *Not* relevance retrieval. (By constitution Caramel forbids
  vector/embedding search.)
- `propagate.py`, `validate.py`, `structural.py`, `atomicity.py`, `gate.py`, `citegate.py`,
  `confidence.py`, `excerpt.py` — **validators + the cite-or-flag gate** over findings.
- The findings are **hand-authored** atomic-claim markdown. The manifest **names the seeds** by hand.

So the real pipeline is:

```
messy corpus → [HUMAN extracts atomic findings] → [HUMAN names seeds in manifest] → route.py closure → packet
```

**The two steps that *are* C3 — "produce the right facts from mess" and "select them by relevance" —
are both manual.** `route.py` only does closure over an already-curated, already-named set.

**Consequence for the smoking-gun test:** if we hand-author the findings and name them in the
manifest, then "C beats the dump" merely proves **a human picked the right facts and pasted them** —
the curation trap, not Caramel automating anything. To make C *actually* be Caramel doing C3, the
extraction + selection layer **must be built** (LLM reads mess → atomic findings, validated by the
existing gates; a selector that does not need a hand-named manifest). That layer does not exist today.
(It is the "staged ingestion layer" deferred in `TODO.md`.)

## 5. Anti-patterns (things that look like a Caramel test but aren't)

| Anti-pattern | Why it's invalid | What it actually measures |
|---|---|---|
| Treatment gets facts controls don't (MEELS) | rigged / unequal info | nothing |
| Gold is an invented constant co-authored with the findings | not nature; circular | the fixture matching itself |
| Single decisive formula, equal-source | "having fact == having answer" | C1 (knowledge helps) |
| Hand-authored findings + hand-named manifest | C = human curation + trivial closure | a human curated facts |
| "C beats a whole-corpus dump" with a padded corpus | dump-failure is gameable by padding | how much junk you added |
| Full SciCode pipeline run | measures the subject model, not Caramel | DeepSeek's SciCode score |
| Any test of the *use* step | circular (§2) | C1 |

## 6. What a valid smoking-gun (C3) test must have

1. **Independent gold** the experimenters did not author (e.g. SciCode h5 targets, a real library).
2. **A realistically messy *real* corpus** — actual documents, not a strawman dump and not a corpus
   padded to make the dump fail. The decisive facts must be genuinely present but buried.
3. **The honest baseline is naive top-k RAG over that corpus, plus model-written notes — not a
   whole-corpus dump.** If Caramel only beats a strawman dump, it proves nothing.
4. **C's packet must be produced by Caramel's pipeline from the corpus, blind to the gold** — i.e. the
   extraction + selection must be *automated/reproducible*, not hand-curated against the answer.
   (Today this requires building §4's missing layer.)
5. **N ≥ 5 per arm** (the subject model is nondeterministic; single-shot flips are noise).
6. **Pre-registered decision rule.**

### The arms (when we can run it honestly)

| Arm | Bundle | Role |
|---|---|---|
| A | task only | floor (bare model) |
| A+src | task + messy corpus (raw / long-context dump) | does the model solve it by reading the mess? |
| B (RAG) | task + naive top-k vector retrieval from the corpus | the **model+RAG** competitor |
| B-graph | task + GraphRAG retrieval (Neo4j / LLM-graph-builder) over the corpus | the **model+GraphRAG** competitor — the dangerous one |
| B2 | task + model-written notes from the corpus | the "just ask the LLM" baseline |
| **C** | task + **Caramel packet auto-produced + entailment-verified from the corpus** | the treatment |
| Expert | task + hand-written expert packet (e.g. SciCode background) | upper bound only |

**The decisive contrast is C vs B-graph, and the winning move is verification, not retrieval:** the
corpus must contain a *plausible wrong* convention next to the right one, so RAG/GraphRAG retrieve
*both* (or the wrong one) and the model silently uses it, while Caramel's cite-or-flag only admits the
source-entailed claim. If GraphRAG retrieves the right fact and the model uses it, Caramel ties — and
we say so.

**Decision rule (pre-register before running):**
- **Caramel lives** iff A / A+src / B / B2 are unreliable (≤1/5) **and** C ≥ 4/5, on independent gold,
  with C's packet produced from the corpus (not hand-curated).
- **Caramel dies / redesign** iff C ≈ B2 or C ≈ B (the model's own notes or naive RAG already get
  there) — Caramel's processing adds nothing over the free alternatives.
- C only matching Expert is **fine** — the point is that Caramel *produced* the packet from mess; a
  pasted expert packet working is C1, already known.
- Run **two** independent tasks. If both fail the rule, stop claiming the value prop until redesign.

## 7. The fork we are actually facing

**There is no honest smoking-gun test of C3 today, because C3 (extraction + relevance selection from
mess) is not built.** Until it is, every test we can run is either **C1** (knowledge helps — known) or
**the curation trap** (a human picked the facts). So:

- **(A) Test what exists, scoped down — buildable now, modest.**
  - *Closure precision (L1):* hand-authored findings + distractor findings ⇒ does the routed packet
    stay tight and correct (no junk pulled)?
  - *Verification value:* does cite-or-flag catch a **wrong** fact that the model's own notes (B2)
    would confidently propagate?
  These prove the **delivery/validation half** earns its keep. They do **not** prove the product
  vision.

- **(B) Build the missing half, then run §6 — the only thing that proves or kills the product.**
  Wire an LLM extractor (messy real corpus → atomic findings, validated by the existing gates) + a
  relevance selector, then ablate against naive RAG and model-notes on a real corpus with independent
  gold. This means **building product first**, and guarding the corpus-realism degree of freedom.

**Bottom line: if the goal is "does the product live or die," the next BUILD is the extractor +
selector — not another ablation. Every ablation before that either re-proves C1 or springs the
curation trap.**

## 8. Settled — do not relitigate

- **C1 (knowledge helps) is proven.** Stop re-testing it.
- **Stop running full SciCode pipelines** as a Caramel test (they measure the subject model).
- **Stop using single decisive-formula tasks** (MEELS / GaAlAs / PSD shape) as the decisive proof —
  they collapse to "paste the formula." They are fine as sanity checks only.
- **Stop inventing private constants** as gold — not nature, circular.
- The decisive question is **C3**, and C3 needs the extraction/selection layer to exist.
