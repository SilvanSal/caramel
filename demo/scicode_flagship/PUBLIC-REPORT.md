# Can a verified knowledge packet, built without seeing the task, replace an expert briefing?

**A pre-registered test on SciCode's hard tier — with an honest negative result and a precise diagnosis.**

_2026-07-07. Single subject model: a capable, inexpensive code model (no tools, single-shot).
Independent gold. All artifacts, per-run outputs, and the frozen pre-registration are published
alongside this report._

---

## Summary for the busy reader

We asked a narrow, falsifiable question: on hard scientific-computing problems where a cheap model
silently fails for lack of a domain fact, can a **verified knowledge packet assembled from public
sources *without ever seeing the task*** give the same correctness lift as a **hand-written expert
briefing**?

On three such problems, pre-registered and frozen before the first run, the answer was **no**:

| Problem (SciCode hard tier) | Cheap model alone | + our task-blind packet | + expert briefing |
|---|---|---|---|
| Distributed Bragg reflector — transfer matrix | 0/5 | **0/5** | 5/5 |
| Optical-tweezer binding force | 0/5 | **0/5** | 5/5 |
| Radial Schrödinger reduction | 0/5 | **0/5** | 5/5 |
| *Control:* Lanczos iteration (reasoning-bound) | 0/5 | 0/5 | — |
| *Control:* FEM shape function (reasoning-bound) | 0/5 | 0/5 | — |

We are reporting the negative result straight, because **why** it failed is the useful part, and
because a benchmark you can only pass is not a benchmark. The packets were read and used (24 of 25
packet-run solutions cite the packet's own sources), contained no unsourced invention, and the
audit machinery behaved exactly as designed. They failed for one specific, repeatable reason:
**they carried a standard convention, but not the *particular* convention each problem's answer key
assumes.**

If you are evaluating this pipeline for regulated or safety-critical engineering work, that
distinction is the whole point, and we spell it out below.

---

## What the test was

**The benchmark.** [SciCode](https://scicode-bench.github.io/) is a public suite of research-level
scientific-computing problems. Its hard "test" tier ships its numerical answer keys **withheld** (in
a separate data file), so a model cannot have memorised the target values from the problem text. We
verified our copy of that answer-key file against SciCode's own reference computations: **137 of 137
checks matched**, byte-for-byte, before any scoring.

**Finding the honest targets.** A knowledge layer can only help where the deciding fact is genuinely
missing. We first screened the cheap model, with no domain briefing, on the first sub-step of each of
the 65 hard-tier problems and scored against the withheld gold. **22 of 64 were "silent residuals"**:
the model ran, returned plausible numbers, and was *wrong* — the failure mode that matters, because
nothing flags it. Replicating five times each and re-running with SciCode's own expert "background"
text isolated the ones where the missing content is a **fact/convention** (the briefing fixes them)
rather than a **multi-step derivation** (the briefing does not). The three problems above are
fact-bound; the two controls are derivation-bound and were included precisely so a spurious "the
packet helps everything" effect would show up. It did not.

**The three arms.** For each problem the same model, same harness, same single-shot setting, received
one of three things appended to the identical task:

1. **nothing** (the baseline / contamination control),
2. **our packet** — a worked, cited recipe our pipeline built *without ever seeing the task, its
   tests, its answer key, or SciCode's expert background*, or
3. **SciCode's expert background** — the human-written briefing that ships with the problem (the
   upper bound we are trying to match).

Five independent runs per cell, gold withheld from every arm, scored afterward by the verified
scorer. 65 runs total. The pre-registration (what we predicted, and the exact rule for calling it a
win or a loss) and a content hash of every packet were **committed to version control before the
first run**.

## How the packet is built — and what "task-blind" means

The pipeline never sees the problem while building knowledge. Concretely, for each problem:

1. **Public sources only, chosen by topic words from the problem statement.** For the Bragg-reflector
   problem, the words "distributed Bragg reflector," "refractive index," "quarter-wavelength,"
   "phase shift," "propagation matrix" — nothing else — select standard optics references (the
   transfer-matrix method, the Abelès characteristic matrix, the quarter-wave stack). No SciCode
   solution, no answer-key value, and none of SciCode's own briefing text is ever admitted.
2. **Extraction is blind to the task.** A model reads *only* those sources and emits atomic, verbatim-
   quoted claims. It is not shown the function to be written.
3. **Every claim is pinned to its evidence.** Each claim carries a hash of the exact source passage it
   came from; a claim whose quote does not match its source is dropped automatically.
4. **The packet is a worked recipe with delivered evidence.** A single render step turns the bound
   claims into an ordered, cited recipe, and a **mechanical gate rejects any number, symbol, or
   citation that is not traceable to a source or explicitly flagged as an assumption** — no model is
   in that gate. Twice during this study the gate caught the render inventing a citation or a value;
   the pipeline was fixed and re-run, never hand-edited.
5. **Coverage is stated honestly.** If a needed fact is not in the corpus, the packet says
   `coverage: incomplete` and names what is missing — but only after a backstop re-reads the sources
   to confirm the fact really is absent.

A representative packet line, from the Bragg-reflector packet:

```
1. Compute the phase shift phi for the quarter-wave layer using phi = pi * lambda_b / (2 * lambda_in).
   -- cite: [S-002#p2]
```

with the cited evidence delivered verbatim in the same packet:

```
### S-002#p2
Because the phase thickness is delta = 2*pi*n*d/lambda, substituting the quarter-wave thickness
d = lambda_b/(4 n) makes the layer index n cancel, giving ... phi = pi * lambda_b / (2 * lambda_in).
```

Every value the subject uses can be traced to a real, quoted source line or an explicit assumption.
That property held perfectly in this study. It is not what failed.

## What actually happened, problem by problem

The packets were **used** — 24 of 25 packet-arm solutions cite the packet's source locators in their
code comments — and they were **wrong in a specific way**: each carried a legitimate, standard
convention that was *not the one this particular problem's answer key was generated with*.

- **Radial Schrödinger reduction.** The answer key uses **Rydberg-scaled dimensionless units**, in
  which the reduced equation is `f = l(l+1)/x² − 2Z/x − ε` (energy coefficient **1**). Our public
  corpus supplied the equally-standard **Hartree atomic units**, giving `f = l(l+1)/r² − 2·E − 2/r`
  (energy coefficient **2**). Both are correct textbook conventions. The entire miss is one factor of
  two on the energy term — precisely the kind of unit-scaling slip that compiles, runs, and returns
  plausible numbers. The expert briefing states the exact scaling; the topic-word corpus supplied the
  more common one.
- **Distributed Bragg reflector.** The subject correctly followed the delivered evidence and assembled
  the two-layer period matrix — but in the **Abelès field (E, H) basis** that our optics sources
  describe. The answer key uses the **wave-amplitude / Fresnel-coefficient basis**
  (`A = (n1+n2)²/4n1n2 · e^{−2iφ} − …`). Same physics, different matrix, different numbers.
- **Optical-tweezer binding force.** Here the packet was honestly **incomplete**: our re-read backstop
  confirmed that three of four load-bearing facts (the exact geometry, the dyadic Green's-function
  propagator, the field-phase assumption) are simply **not present** in the public corpus we
  assembled. The expert briefing states them in closed form. The packet said so, up front, rather than
  bluffing.

The expert briefing wins all three because it is **task-specific by construction**: it states the
exact scaling, basis, and closed form the answer key was built from. Topic-word source selection, by
design, retrieves the *most standard* treatment of a field — which is frequently a *different*
legitimate convention than the one a given problem fixes.

## What this does and does not say

**It does not say the pipeline is broken.** The opposite: the parts we would ask you to trust in a
regulated setting all held. No unsourced value entered any packet. Every delivered value is traceable
to a quoted source or a flagged assumption. The one genuinely incomplete corpus was *labelled*
incomplete, with the gap named, instead of being papered over. The reasoning-bound controls were not
spuriously "helped." Nothing leaked the answer.

**It does say where the real work is.** The scarce, valuable asset is not a *fact-delivery* mechanism
— capable models already know the general method. It is a **verified corpus that carries the specific
convention a task requires**, plus the audit trail that lets a reviewer *check* which convention was
used and where it came from. Building such a corpus is task-specific expert work. This result makes
that concrete: assembling public references by keyword gives you a standard convention; matching a
particular answer key needs the corpus to encode *that* problem's convention, which is exactly what a
domain expert (or the task's own specification) provides.

For an engineering organisation, that is arguably the more relevant finding. The failure mode we
reproduced — code that is grounded in a real, cited, standard formula and still wrong because it is
the wrong *convention* for this system — is a faithful miniature of the errors that hurt in
practice. A pipeline that (a) forces every domain value to cite its source or flag an assumption and
(b) states when its knowledge is incomplete is doing the reviewable, honest thing even when — as
here — the underlying corpus is not yet convention-correct.

## Honesty section (please read this part)

- **Contamination.** SciCode is public, so a contaminated model could in principle recall answers.
  The baseline arm is the control: a model that had memorised these answers would not fail the
  no-briefing arm 0/5. It did fail, on every headline problem. So the lift we measured in the expert-
  briefing arm is real knowledge transfer, not recall.
- **The corpus builder is not perfectly blind.** Source *selection* used only problem-statement topic
  words, and extraction never saw the task. But the human running the study had read an internal note
  that paraphrases one standard result (the Bragg phase formula). That formula is standard public
  physics and the corpus derives it transparently from public building blocks — but we log it as a
  real human-layer caveat rather than claim perfect isolation.
- **Nondeterminism.** The subject model is nondeterministic; we used five runs per cell to damp
  single-sample noise. The headline signal is strong (0/5 packet vs 5/5 briefing on all three), but
  five runs on one model is not a proof that *no* task-blind corpus could ever pass — only that this
  topic-word one did not.
- **Scope: reasoning-bound problems are out of scope by design.** A knowledge layer cannot supply a
  multi-step derivation. The two controls are there to keep us honest about that boundary, and they
  showed no packet effect.
- **One earlier, related result is deliberately excluded.** A fourth problem in this family produced a
  positive packet result in prior work, but that packet was authored with knowledge of the answer
  (oracle-informed) and is honestly labelled as such; it is **excluded** from every headline claim
  here.
- **Everything is reproducible.** The frozen pre-registration, the packet hashes, the verified scorer,
  the answer-key verification, and all 65 per-run inputs and outputs are published. You can re-score
  any run against the independent gold yourself.

### Follow-up (2026-07-08): was "wrong convention" a *selection* mistake, or is the task under-specified?

The negative result above stands. But it prompted a sharper question we then answered, on the task
text alone (still no gold, tests, or expert briefing): for each problem, does **the problem statement
itself pin the deciding convention** — so that re-selecting among the *same already-extracted facts*,
now allowed to read the task's declared units and function signature, could reach it?

- **Two of the three are genuinely under-specified by the task.** The Bragg problem never names which
  standard 2×2 matrix formalism it wants; the Schrödinger problem declares no unit for its energy
  input. In both, the *most literal* reading of the task actually matches the convention our packet
  already used (and that scored 0/5) — the answer key silently commits to the *other* standard
  convention. No amount of task-aware re-selection can recover these, because the corpus (correctly,
  for public sources) carries only the standard convention, and the task does not point to the other
  one. **This is a property of the benchmark's design, not of the pipeline**: on these two, a
  faithful, honest system cannot tie the task-specific briefing without being handed that briefing.
- **One of the three was a real selection mistake, and task-awareness fixes it.** The optical-tweezer
  function takes the polarization angle as a *free input* — so the solution must be general in the
  geometry. Our task-blind packet had quietly specialized to the perpendicular case. When we let
  selection read that signature and instead bind the **general** dipole-field law our corpus already
  contained (no new sources, a one-line recorded rationale), re-ran the same audited render, and
  re-tested under the same frozen, pre-registered discipline (5 fresh runs), the result went from
  **0/5 to 3/5 correct** — and *every run whose code parsed cleanly returned the correct answer*; the
  two that didn't were code-formatting crashes, not physics errors. The convention was the whole
  blocker, and binding it *from the task* removed it.

The lesson sharpens rather than reverses the headline. Delivering standard public knowledge is not
enough when a task fixes a specific convention — but **when the task itself declares that convention,
binding it at knowledge-compile time recovers correctness**, and when the task *doesn't*, an honest
system should say so rather than guess. Both behaviors are what you want in a reviewable pipeline for
regulated work. (Follow-up artifacts: `experiment/ADJUDICATION.md`, `predictions-tc.json`,
`results-tc.json`, `runs-tc/` — same publication standard as the main run.)

---

*Prepared as a public credential. The claim we can stand behind is not "task-blind public knowledge
matches an expert." It is: a mechanically-audited pipeline that cites or flags every domain value and
declares its own coverage gaps — and, when that machinery meets a corpus that does not yet carry a
problem's specific convention, fails **visibly and diagnosably** rather than silently.*
