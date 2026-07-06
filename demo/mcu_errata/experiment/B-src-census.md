# B-src — source provisioning census (knowledge surgery, reviewed like code)

_Coder/corpus pass over the full findings + new sources diff · 2026-07-06 · Opus_

**Result.** Authored the two document-level Source files the corpus was missing
(`knowledge/sources/S-DS60001527.md` datasheet, `S-DS80000767J.md` errata) with **27 S05
passage blocks** — each a verbatim contiguous span copied from `extracted/*.txt` at the page
locator the findings cite. Migrated all **41 `supported_by[]` cites** across the 36 findings
(id `ds-*` → `S-DS60001527`, `errata-*` → `S-DS80000767J`; `excerpt_sha256` recomputed over the
authored passage via `caramel.excerpt.compute_excerpt_hash`). Claim text, `claim_role`, `scope`,
`confidence`, `entailment` verdicts, and `supersedes_source` blocks are **byte-untouched**.

**Evidence-floor dirty findings: 36/36 → 0/36.** Every cite now resolves to a local passage that
entails its claim. Each authored passage was read and confirmed to entail its citing claim(s)
before its hash was written (entailment eyeball column below); no passage was stretched or
fabricated. Three findings (F-015, F-016, F-021) were first found to carry **locator errors** (the
cited page did not contain the evidence); those were **corrected with operator approval
(2026-07-06)** to the pages that actually state the claim — see Deviations §1.

## Passage inventory (27 blocks; passage id = locator, verbatim from `extracted/`)

- **Errata `S-DS80000767J`** (6): p14, p18, p20, p29, p30, p32.
- **Datasheet `S-DS60001527`** (21): p21-p23, p34, p37, p51, p257, p268-p269, p326, p327, p447,
  p451-p452, p461-p462, p518-p519, p520-p522, p807-p808, p813-p814, p1094-p1096, p1428, p1431,
  p1462, p1468, p1478. (p326, p327, p21-p23 are the corrected-locator passages — Deviations §1.)

Shared passages (one block, several citing claims): errata **p18** ← F-001/002; errata **p20** ←
F-003/004/005/033/034; errata **p30** ← F-012/013; ds **p257** ← F-018/019; ds **p1428** ←
F-006/007/008; ds **p1462** ← F-029/032/033; ds **p1468** ← F-030/032/034; ds **p34** ← F-036
(both PA17 and PA21 cites).

## Per-cite migration (old id → new id · old sha256[:12] → new sha256[:12] · entailment)

### Errata → `S-DS80000767J`

| Finding | old cite id | locator | old→new sha256 | eyeball |
|---|---|---|---|---|
| F-001 | errata-mcan-niso | p18 | 61392700ce69 → f5c7ef8a6942 | support (10.1) |
| F-002 | errata-mcan-cccr | p18 | cc9053ac2e9d → f5c7ef8a6942 | support (10.2) |
| F-003 | errata-mcan-fbtp | p20 | d69a7be9ed94 → 8fdf6342115f | support (10.8) |
| F-004 | errata-mcan-btp | p20 | 9c94bfadbe05 → 8fdf6342115f | support (10.9) |
| F-005 | errata-mcan-tdcr | p20 | dab2e75b8745 → 8fdf6342115f | support (10.10) |
| F-009 | errata-usbhs-detach | p32 | 7110593ab860 → e35b702f9302 | support (21.4) |
| F-012 | errata-twihs-clear | p30 | e563dd5f3d6b → 57ebedb393ad | support (19.2) |
| F-013 | errata-twihs-hold | p30 | f3c1bd50f46d → 57ebedb393ad | support (19.1) |
| F-017 | errata-pck | p29 | 7961a0bf8b40 → e657a396e0a2 | support (18.2) |
| F-022 | errata-xdmac-byte-fixed | p14 | 771b67272039 → 075a7edf0cb1 | support (6.2) |
| F-033 | errata-mcan-fbtp | p20 | 5f3905987750 → 8fdf6342115f | support (10.8) |
| F-034 | errata-mcan-btp | p20 | d2fc1c0c148f → 8fdf6342115f | support (10.9) |

### Datasheet → `S-DS60001527`

| Finding | old cite id | locator | old→new sha256 | eyeball |
|---|---|---|---|---|
| F-006 | ds-mcan-init | p1428 | f9a05c4cc83d → 27e769f6c351 | support |
| F-007 | ds-mcan-fd | p1428 | 967840fa2371 → 27e769f6c351 | support (text on p1429 — §2) |
| F-008 | ds-mcan-clock | p1428 | 3ba51af42bb7 → 27e769f6c351 | support (text on p1427 — §2) |
| F-010 | ds-usbhs-ctrl | p807-p808 | 0c95ff16de81 → ff29046c746a | support |
| F-011 | ds-usbhs-devctrl | p813-p814 | 0565a53a8a45 → 212d72ca128b | support |
| F-014 | ds-twihs-cr | p1094-p1096 | 5211379b9086 → a2390375ee20 | support |
| F-015 | ds-pio-mode | p338-p339 → **p326** | 2ada4d00a895 → 13f124e658a6 | support (§32.5.2; locator corrected — §1) |
| F-016 | ds-pio-output | p338-p339 → **p327** | e9bd92b1c234 → eaab37e88805 | support (§32.5.4; locator corrected — §1) |
| F-018 | ds-pmc-pck | p257 | db904110aec7 → ae59c6e6c7d4 | support |
| F-019 | ds-pmc-disable-before-change | p257 | 6b58110f3780 → ae59c6e6c7d4 | support |
| F-020 | ds-pmc-regs | p268-p269 | a42df6cc93e6 → 19b3dbbf4327 | support |
| F-021 | ds-pck-pin | p40-p41 → **p21-p23** | 854c0423bcac → 75fa014d4613 | support (Signal Desc. List; locator corrected — §1) |
| F-023 | ds-xdmac-cap | p447 | 49ef591557a9 → 11cbf1025ae4 | support |
| F-024 | ds-xdmac-sequence | p451-p452 | 35d788677afa → 236a98f8dbb7 | support |
| F-025 | ds-xdmac-regmap | p461-p462 | fbaddab9d361 → 7b64ee0cd227 | support |
| F-026 | ds-xdmac-cc | p518-p519 | 5b222e0fc859 → e03cbe8f7b06 | support |
| F-027 | ds-xdmac-stride | p520-p522 | 20fcda384bfa → 01fed2fd605c | support |
| F-028 | ds-map | p51 | c179d2ac3c5a → c1e07bebbd32 | support (scrambled table — §3) |
| F-029 | ds-mcan-dbtp | p1462 | 9d5596b0f4bb → 3d50bc75d293 | support |
| F-030 | ds-mcan-nbtp | p1468 | 137089d7eea9 → e2ac1ed4af6a | support |
| F-031 | ds-mcan-tdcr | p1478 | 3dac978e90de → def1e0f3f056 | support |
| F-031 | ds-mcan-tdc-bound | p1431 | 10fd7d1fab6f → 10fd7d1fab6f | support (**preimage recovered** — §4) |
| F-032 | ds-mcan-dbtp-arith | p1462 | 4cadf7dd3d94 → 3d50bc75d293 | support |
| F-032 | ds-mcan-nbtp-arith | p1468 | ddb4f5a53eb2 → e2ac1ed4af6a | support |
| F-033 | ds-mcan-dbtp-offset | p1462 | b45bc8a43f32 → 3d50bc75d293 | support |
| F-034 | ds-mcan-nbtp-offset | p1468 | e926ee5f3890 → e2ac1ed4af6a | support |
| F-035 | ds-pinmux-twihs0 | p37 | 6e5e409a1b79 → 9a8c65118f7e | support (64-lead table: PA3→PerA=TWD0, PA4→PerA=TWCK0) |
| F-036 | ds-pinmux-pck1-pa17 | p34 | 9f5a70798864 → 436d5d1878ae | support (100-lead table: PA17 PerB=PCK1) |
| F-036 | ds-pinmux-pck1-pa21 | p34 | 40ba7dcd93b9 → 436d5d1878ae | support (100-lead table: PA21 PerB=PCK1) |

`supersedes_source` (F-033 → ds-mcan-dbtp/p1462, F-034 → ds-mcan-nbtp/p1468): **left untouched**
(Deviations §6).

## Deviations & notes

**§1 — Three finding-level LOCATOR ERRORS — found, then CORRECTED with operator approval
(2026-07-06).** For F-015, F-016, F-021 the originally-cited datasheet page did **not** contain the
claim's evidence (it was present verbatim elsewhere in the same document). These were first
recorded per the STOP-and-record guardrail (no passage authored at the wrong page); the operator
then authorized correcting the locators. Each was pointed at the page that actually states the
claim, the passage authored there, and the cite rehashed — confirmed `support` before hashing:
- **F-015** (ds-pio-mode) `p338-p339` (PIO *register summary*, names/offsets only) → **p326**,
  §32.5.2 I/O Line or Peripheral Function Selection: "the selection is controlled with the Enable
  Register (PIO_PER) and the Disable Register (PIO_PDR)… controlled by the corresponding on-chip
  peripheral selected in the Peripheral ABCD Select registers (PIO_ABCDSR0 and PIO_ABCDSR1)… After
  reset, the I/O lines are controlled by the PIO Controller."
- **F-016** (ds-pio-output) `p338-p339` → **p327**, §32.5.4 Output Control: "When the I/O line is
  controlled by the PIO Controller… by writing the Output Enable Register (PIO_OER)… the Set Output
  Data Register (PIO_SODR) and the Clear Output Data Register (PIO_CODR)."
- **F-021** (ds-pck-pin) `p40-p41` (USART Functions / Power Supplies) → **p21-p23**, Signal
  Description List: "PCK0–PCK2 Programmable Clock Output" (p21) and the ISI_MCK entry "Image sensor
  Reference clock. No dedicated signal, PCK1 can be used." (p23).

Only the `locator` and `excerpt_sha256` lines changed on these three findings; claim text, role,
scope, confidence, id (already `S-DS60001527`), and entailment verdict are untouched. All three are
`binding: adjacent` in T1, so the correction does not change the T1 bound-claim exhibit — it moves
them from *Withheld* to *Adjacent* and takes the corpus to **0/36** evidence-floor dirty.

**§2 — p1428 passage spans the page boundary (p1427–p1429).** The three claims that cite locator
`p1428` straddle the page break: F-008 (MCAN clocked via PMC; bus clock ≥ CAN clock) is the tail
of **p1427**; F-006 (config registers writable only under INIT+CCE; CCE auto-cleared) is on
**p1428**; F-007 (FDOE enables CAN-FD; FDOE/BRSE changeable only under INIT+CCE) is on **p1429**.
One contiguous passage (extracted lines 66176–66288) covers all three verbatim; the single-page
locator is approximate but the evidence is one unbroken span within the same MCAN control section
(materially different from §1, where the evidence is a distant, unrelated section).

**§3 — p51 memory-map column scramble (known caveat).** The Product Mapping figure extracts as a
column-scrambled block, but the four base addresses F-028 cites appear as immediate
name→address adjacencies and are individually correct in the extracted text (SRAM→0x20400000,
TWIHS0→0x40018000, MCAN0→0x40030000, USBHS→0x40038000). Passage authored from that region;
entailment confirmed on those four pairs (the scramble affects layout, not these adjacencies).

**§4 — One original hash was a genuine preimage (p1431).** F-031's `ds-mcan-tdc-bound` frozen hash
`10fd7d1f…` recomputes **byte-identical** from extracted lines 66364–66371 (the ≤127-core-clock
delay-compensation bound). So at least one original excerpt *was* hashed from a verbatim
`extracted/` span, and the B-src line-slice method reproduces it exactly — independent evidence
that the other 40 authored spans are faithful. No edit was needed for this cite (id migrated only).

**§5 — excerpt_sha256 replacement is sanctioned.** Per the coordinating-session finding (verified
2026-07-06), the other 40 frozen hashes were computed from ephemeral extraction-context strings,
not verbatim `extracted/` spans, and are not recoverable (brute force over F-001's NISO span found
no preimage). They are **replaced** with hashes of the newly authored passages, recorded honestly
above. §4 shows the method is faithful where a real preimage exists.

**§6 — `supersedes_source` left untouched (still references old cite-ids).** F-033/034 carry
`supersedes_source: [{id: ds-mcan-dbtp, locator: p1462}]` / `[{id: ds-mcan-nbtp, locator: p1468}]`.
The core `Finding` model has no such field, so it is silently ignored (no validation error) — B-src
does not touch it (task scope: `supported_by` only). It now points at now-nonexistent cite-ids; when
the ratified P5-S10 slice schematizes the finding→source `supersedes_source` edge (current-decisions
§10), it must migrate these to `S-DS60001527` and add a locator that already exists as a passage
(p1462 / p1468 are authored), i.e. the edge becomes resolvable at that point.

**§7 — Historical / point-in-time records untouched.** `verification-independent-F029-034.md`, the
`experiment/` result logs, the `arm-contexts/` packets, and every `freeze-*.lock` reference the old
cite-ids/hashes as history and are **not** edited. The freeze locks are anchored at their commits;
findings evolving after them (B2 → B-src) is expected and must never be "fixed" by editing a lock.

**§8 — Pre-existing Tier-1 errors are out of B-src scope.** Running the full single-finding
`caramel validate` surfaces, corpus-wide: `confidence_not_derivable` (31 findings, stored vs
derived confidence), `invariant_non_vacuity_missing` (22), `split-required` (2). These come from
S02/S04/S06 checks over confidence/atomicity fields B-src never touched (no `src/` changes; B2
preserved them byte-identical). They predate B-src and are unrelated to evidence provisioning; the
B-src concern is the evidence floor (`missing_local_evidence` / `excerpt_hash_mismatch`), which is
now clean for 33/36 findings.

**§9 — T1 report command now needs `--sources-dir`.** The command recorded in `T1-report-notes.md`
omitted `--sources-dir`, so it defaulted to a nonexistent `knowledge/sources` (relative to the repo
root) — which is *why* gap 1 existed (every finding read as dirty). The re-render adds
`--sources-dir demo/mcu_errata/knowledge/sources`; the notes are updated to match.

## Verification

- `check_excerpt_hashes` over the corpus: **36/36 clean**, dirty set empty. Evidence-floor dirty
  36/36 → **0/36**.
- `caramel route --slice T1-core … --sources-dir …/sources --device "SAM E70/S70/V70/V71"
  --revision A`: the `applies` findings route (generative F-001/003/004/006/007/032; invariant
  F-002/005/028/033/034). F-029/030/031 are correctly `scope_excluded` (rev-B layout vs rev-A task,
  pre-existing scope behavior); no finding is dirty.
- `caramel report … T1-report.md`: renders **11 bound claims** with resolvable `primary_vendor`
  evidence (`hash present`), 20 adjacent + 3 scope-excluded quarantined, **no Withheld section**.
  (Was: withheld all 34.) Gap 1 CLOSED.
- Full suite: `.venv/Scripts/python.exe -m pytest -q tests demo/mcu_errata/infra` → **202 passed**
  (unchanged; no `src/` edits).

No advisory blocks B-src. Security: N/A — data-only edits to local markdown + two new local source
files; no code path changed; sources declare `human_checked: false`.
