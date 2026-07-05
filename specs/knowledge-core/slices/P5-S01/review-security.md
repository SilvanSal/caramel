# Security Review — P5-S01

_Security-Reviewer · 2026-07-05 · max_

**PASS** (no findings). `reliability.py` performs only local reads: `frontmatter.load`
(SafeLoader by default — no `Loader=` override, per best-practices) and dict lookups. **No
network, ever** — the no-socket assertion (`test_no_network_in_deterministic_path`) still holds
since `validate` gained only offline file reads.

Path-traversal guard reused verbatim from `excerpt.py`: a cited `sb.id` is matched against
`^S-[A-Za-z0-9._-]+$` **before** any path is built, so a malicious source id cannot escape
`sources_dir`; a non-matching id yields `None` (no cap), never a filesystem escape. The
`reliability` block is read declaratively — caramel never parses the underlying document, so a
hostile source file cannot trigger code execution.

Enforcement direction is safe: the cap only *lowers* the ceiling a source can license and only
*adds* the `confidence_exceeds_source_reliability` error / `review_required` warning. It cannot be
coerced into laundering a weak source into `high` — a stored `high` over a `community` source is
always an error. An absent/omitted reliability block fails safe to "no cap" (backward compat), which
is acceptable: it is the pre-v0.3 behavior, and S08's report still surfaces the missing tier.
