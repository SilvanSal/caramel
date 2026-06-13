# Security Review — Slice S05

_Reviewer: Security-Reviewer · 2026-06-13 · Rigor: max (trust boundary)_

**Why max:** the `excerpt_sha256` floor is the tamper/existence proof that cited evidence is real
and local. A bypass enables supply-chain attacks (swap a source after the finding was written) and
path-based disclosure. Reviewed for: path traversal, network egress, untrusted deserialization,
ReDoS, and enforcement bypass.

## Verdict: **PASS** (1 fix applied during review; 2 advisories)

## Path traversal — guarded ✅

- `id` is matched against `^S-[A-Za-z0-9._-]+$` **before** any path is built; `/`, `\`, `:` are
  outside the charset, so an id can never contain a path separator or drive prefix. The path is
  `sources_dir / f"{id}.md"` — always a single filename inside `sources_dir`.
- `test_bad_source_id_does_not_escape_sources_dir` confirms `S-../../etc/passwd` is rejected.
- Edge noted: `S-..` *matches* the charset but resolves to the literal filename `S-...md` (not a
  directory traversal); `is_file()` is false → treated as missing. Harmless.
- The **locator is never joined into a path** — it only indexes a passage block inside the loaded
  body. No locator-based traversal surface.

## Network egress — none ✅

- `excerpt.py` imports only `hashlib`, `re`, `pathlib`, `frontmatter`. No `requests`/`urllib`/
  `socket`. `test_excerpt_hash_requires_local_evidence_material` monkeypatches `socket.socket` to
  raise and the floor still works — the offline guarantee (non-negotiable; design.md "must not
  fetch the web") holds. E-01.10. ✅

## Untrusted deserialization ✅

- Source files are parsed via `frontmatter.load`, which uses YAML `SafeLoader` by default (S01
  best-practice — no `Loader=` override). A malicious source frontmatter cannot execute code.

## ReDoS / resource ✅

- The passage regex `…passage: id …-->(.*?)<!-- /passage -->` is non-greedy with a literal
  terminator — linear, no catastrophic backtracking. File size bounds the work; no recursion.

## Enforcement bypass ✅

- A finding cannot self-certify: the hash is **recomputed** from the local passage and compared.
  A tampered passage → `excerpt_hash_mismatch` (G-02); removed material with a claimed hash →
  `missing_local_evidence` (G-13). A non-PDF source without a hash is rejected
  (`excerpt_hash_required`); only paywalled PDF is allowed to omit the hash (E-01.4) — the narrow,
  documented exception.

## Fix applied during review

- **Case-sensitive hash compare** → a finding storing an upper-case digest would read as a false
  `excerpt_hash_mismatch` (a false tamper signal on the trust boundary). Fixed to compare
  `stored.strip().lower()` against the lowercase `hexdigest()`; regression test added
  (`test_uppercase_stored_hash_is_not_a_false_mismatch`).

## Advisories (non-blocking)

1. **First-passage-wins / source authorship.** `extract_passage` returns the first block with a
   matching id; and the floor proves *existence + tamper*, not *truth* of the passage. An attacker
   with write access to the source file controls the evidence by definition — that is the design's
   scope (Tier-1 floor), with truth deferred to Tier-3 judges. Worth a one-line doc note; not a
   code change.
2. **Symlink following.** `is_file()` follows symlinks; a symlinked `S-*.md` could point outside
   `sources_dir`. Requires repo write access to exploit (already game-over). Acceptable for v1;
   revisit if sources become externally writable.

No blocking security findings.
