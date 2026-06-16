# What I Learned About Your Field — Stage 01, in plain language

> 🟡 **FROZEN — Stage-01 explainer (2026-06).** Historical plain-language summary. Current direction: [current-decisions.md](../specs/current-decisions.md). Do not edit.

_For the operator · 2026-06-13 · the non-jargon companion to `specs/research/research-summary.md`_

You don't need the citations to make the call; here's the whole stage in human terms.

## 1. The problem you're attacking is real — but I had to update the story for 2026

The old pitch ("LLMs catastrophically fail at hard-domain code") is **no longer true**, and leaning on it would have made caramel look naïve. Today's frontier models score ~58% on SciCode (the scientific-coding benchmark) — up from under 5% two years ago. They're genuinely good now.

That's exactly what makes them **dangerous**. The honest 2026 thesis is:

> Frontier models are now good enough to be *trusted* — and therefore dangerous. They're silently wrong on the residual ~40%, and those failures *compile, run, look like they converged, and pass generic tests.*

The hard numbers that make this vivid:
- A 2026 study found **42% of LLM-generated scientific-simulation code is silently wrong** across 12 domains. One example: a stability-condition (CFL) violation made stress predictions wrong by **3×** — with no error, no crash, no warning.
- A clinical one: a pharmacokinetics model produced a volume of **149 L** where the right answer is ~13 L — roughly 10× off — and it **passed the solver's convergence check.** Nothing flagged it.

This is your whole reason to exist: the failures that *don't* announce themselves.

## 2. The big surprise: most of the "research engine" already exists — you don't build it, you drive it

I went in expecting we'd build a sophisticated literature-research system. We shouldn't. **PaperQA2** (open-source, Apache-2.0, runs on Claude) already does the hard parts — reads full papers, reranks for relevance, traces citations, refuses to answer when it shouldn't. Rebuilding that would be months of work to recreate something we can `pip install`.

So caramel **integrates** the best-in-class tools and builds **only the one piece nobody else has.** After checking every component for "build it / use it / copy the idea":

- **Use as-is:** PaperQA2 (research), SciCode (the numerical test harness), Semantic Scholar + arXiv (free paper search).
- **Copy the design only:** nanopublications (how to structure a claim + its evidence) and Kosmos (a big multi-agent research system) — good ideas, but their actual machinery is overkill/expensive for one project at a time.
- **Build ourselves — the irreducible core:** the **verified-knowledge layer.** That's atomic claims with a status lifecycle (nothing is allowed to build on a *disputed* claim), a faithfulness check (does the cited sentence actually say this?), per-slice routing (each chunk of code gets exactly the verified facts it needs), and the **cite-or-flag gate** (the coder must cite a verified claim or raise a visible assumption — no silent guessing).

## 3. Your moat got narrower — and that's fine, because it got *true*

I killed an overclaim. The first-draft pitch said "nobody else does cite-or-flag / atomic claims." False — several 2026 systems do pieces of it (GROUNDING.md, nanopublications, Kosmos). The defensible claim is narrower and survives scrutiny:

> caramel is the **first to bundle** [atomic + verified + faithfulness-hashed + per-slice-routed + cite-or-flag-gated] claims for **build-time grounding of code** against verified domain facts.

Counter-intuitively, leaning on other people's tools **sharpens** this moat rather than diluting it: once the borrowable machinery is delegated, what's left is *exactly* the un-delegatable bundle that nothing else integrates. One honest boundary: caramel's *semantic* grounding (catching the wrong threshold/variant) is **complementary to** automated numerical validation, not a replacement for it.

## 4. Your "free for everyone" rule — what it really costs, and how we honor it

You set a hard rule: **caramel must be free for every user.** I have to be straight about one thing — "self-host PaperQA2" is *cheaper*, not *free*. The research step is real AI inference (~$4–5 per deep question on a strong model). Somebody's tokens get spent.

So "free" resolves cleanly to: **the software is free and open-source, and it runs on the user's own AI key (BYOK).** caramel charges nothing and requires no paid service. We also design the AI backend so a **local-model option (Ollama) drops in later** for users who want literally $0 — you're right that it's not hard; we just don't block v1 on it.

And per your call, **FutureHouse stays available** — but as an opt-in: at research time caramel asks *"got a FutureHouse API key?"* or *"are you an academic?"* (academics get a free tier), and turns it on only if so. Everyone else gets the free Semantic Scholar / arXiv path. No user is ever forced to pay, and the life-science power-users still get the superhuman tool.

## 5. Where we are now

Stage 01 is **closed and committed.** The research is deep, current (2025–26), integrity-checked (I fixed several miscited numbers and a fabricated source along the way), and architecturally decided. The thesis is honest, the moat is real-but-narrow, and the cost rule is baked into the constitution.

**Next (Stage 02):** lock the Python project conventions + tech stack, then stand up the build scaffolding — the first actual code.
