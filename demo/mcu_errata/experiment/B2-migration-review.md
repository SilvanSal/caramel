# B-post B2 — corpus→core migration review (knowledge surgery, reviewed like code)

_Reviewer pass over the full findings diff · 2026-07-05 · Opus_

**PASS.** All 36 findings construct under the core `Finding` model (was 15/36); the three schema
failure classes are cleared in one commit each. Verified across the per-class diffs:

- **Semantic-preservation held.** No `claim:` line, `supported_by` entry, `locator`, or
  `excerpt_sha256` was modified in any of the 21 touched files (grepped the diff for `-claim:`,
  `excerpt_sha256`, `locator`, `supported_by` deletions — none). Every change is confined to
  `claim_role`, `contradiction_scan`, an additive `steps:` block, and appended body notes.
- **`contradiction_scan` → `none_found` (not `confirmed`)** is the behaviour-preserving map:
  `confidence.py`/`gate.py` treat `confirmed` as contested-forcing + eligibility-dropping, which
  would silently downgrade these verified/high findings. The original free-text tag is retained
  verbatim in a body note, so nothing is lost from the file.
- **`procedure` fix.** The three stepped findings (009/019/024) have `steps[]` whose text is a
  faithful decomposition of the finding's own claim clauses — no new register names, values, or
  ordering not already in the claim. The eight re-roled findings go to `generative`, which routes
  into the same bundle `procedure` used (route.py), so routing is unchanged.
- **`override` re-role.** Register-state/limitation facts → `constraint`, imperative directives →
  `generative`; both are valid core roles that render in packets. Applicability is carried by the
  pre-existing `scope.silicon_revisions`. Confirmed no `supersedes` finding→finding edge is
  warranted (the "superseded" datasheet facts coexist under scope by silicon revision, or are not
  separate findings).
- **`supersedes_source` (033/034)** is left intact; core ignores it (extra field). This is inert
  today but documents the finding→source supersession that B3 must decide whether to schematize.

**Honest gap flagged, not fixed:** the corpus still fails `caramel validate` and routes `dirty`
under the CLI because `knowledge/sources/` was never committed — `compute_dirty` cannot resolve the
frozen `excerpt_sha256` values. This is evidence provisioning, orthogonal to schema migration, and
cannot be satisfied without the original passage text (a sha256 cannot be reverse-engineered).
Recorded in results-followup §Census and carried to B4.

No advisory blocks B2. Security: N/A — data-only edits to local markdown; no code path changed.
