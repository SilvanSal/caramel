# Structure-aware extraction + layered contradiction sweep — design notes

_2026-07-05 · operator-requested capture ("the atomic findings extraction process … contradictions
each layer higher … preselection mechanism"). **Design notes, not approved-to-build** — companion
to `gap-filling.md` (loop/ladder) and `current-decisions.md` §5 (contradiction confirmation stays
human-adjudicated). Origin evidence: both major extraction failures on record in
`demo/mcu_errata/` came from structure-blind flat passes._

## 1. Structure-aware extraction (document → sections → atomic findings)

Operator sketch: understand the overall document structure first, then substructures
(chapters/sections), then extract atomic findings within each.

- **Pass 0 — structure map.** Capture the document's own hierarchy (TOC, chapter/section tree,
  register-block groupings, clause numbering) as a source-level artifact before any finding is
  extracted. Datasheets and contracts both carry explicit structure; this is nearly free.
- **Pass 1 — per-section extraction with ancestry in context.** Extract findings section by
  section, with the section's ancestry (chapter title, register block, applicability notes,
  "special conditions" headers) in the extraction context.

Why this earns its cost (measured failures it addresses):

1. **Table-split loss** — the GraphRAG diagnosis (`demo/mcu_errata/infra/graphrag/DIAGNOSIS.md`)
   found register bit-tables chunked apart from their per-field descriptions. Section-bounded
   extraction keeps a register's summary table and field descriptions in one context.
2. **T1-class extraction gaps** — the MCAN_DBTP/NBTP layout tables were in the corpus but a flat
   task-blind pass never extracted them (`REPORT.md` §2.3). A structure walk makes "every register
   section visited, every layout table either extracted or logged as skipped" checkable.
3. **Mis-scoping** — section-level applicability ("on revision A silicon", "special conditions
   override general") attaches mechanically to the `scope:` block of every finding extracted under
   that section, instead of being rediscovered per claim.

## 2. Contradiction sweep: blocking, not brute force

Operator sketch: check contradictions within a chapter, then each layer higher, then across
documents — with the combinatorial worry stated. The generalization: the document hierarchy is one
**blocking key** among several (record-linkage practice: block, then compare within blocks).

Candidate pair generation = union of blocks; never all-pairs (N²/2):

1. **Hierarchy block** — same section/chapter, then parent levels (the operator's ladder).
2. **Subject key block** — same register / peripheral / errata id / clause id / defined term.
   Cheap lexical + entity key; the highest-yield block for our corpora.
3. **Scope-overlap block** — only findings whose `scope:`/validity windows overlap can contradict;
   disjoint scopes (rev A vs rev B, different device family) are mechanically non-contradictions.
   (P5-S01 scope schema makes this filter free.)
4. **Quantity/unit block** — claims about the same quantity kind (an offset, a limit, a rate).

Within a block: pairwise check (mechanical where values are structured, LLM-proposed otherwise)
emitting draft `contradicts` edges; confirmation stays human-adjudicated (current-decisions §5),
authority resolution per the contradiction-authority ladder in `gap-filling.md`.

**Budget ordering by yield, not by layer:** within-section contradictions are rare (a section is
usually self-consistent); the flagship value is **cross-document, same-subject-key** (datasheet vs
errata — the entire SAME70 demo). Spend the sweep budget there first, then cross-section within a
document, then within-section as cheap hygiene.

## 3. "Around the corner" contradictions (multi-hop)

Operator worry: aspects may contradict only via one or two intermediate facts (A: X = 2Y; B: Y = 3;
C: X = 5 — no pair looks inconsistent). Corpus-wide joint-consistency checking is SAT-shaped; do
not attempt it globally. Two bounded answers:

1. **Materialize derivations.** When a derived claim is authored (`derived_from` parents +
   reviewed derivation), the hidden hop becomes an explicit finding — and the multi-hop
   contradiction becomes a *pairwise* one at the derived layer, caught by the normal sweep.
2. **Packet-scope joint check (the guarantee point).** At route time a packet holds ~5–30 claims.
   A joint-consistency pass over exactly the claims routed together is combinatorially trivial and
   catches precisely the contradictions that can hurt *this* slice of code. Corpus-wide sweeps are
   background hygiene; the packet-time check is where the guarantee lives — same philosophy as
   cite-or-flag (enforce at the point of use, not everywhere at once).

## 4. Payoff test (non-negotiable #5)

Structure map ≈ free; per-section extraction costs what flat extraction costs; blocked sweep is
O(Σ block²) ≪ O(N²); packet joint check is bounded per slice. Returns: fewer extraction gaps
(more correct), scope attached mechanically (more reviewable), contradiction proposals arriving
pre-blocked with their evidence (cheaper to verify).
