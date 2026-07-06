# B5 vendor-primary research pass — MCAN_FBTP (rev-A) bit-field layout

_2026-07-06 · research pass authorized by operator (BPOST-RUNBOOK.md §B5); read-only,
no subject-API calls made. Continues the W3 rung (`../README.md`, `../RESULT.yaml`),
which correctly rejected public-prose sources and identified "vendor HAL headers (not
public prose)" as the only remaining path._

## Verdict: **FOUND**

A quotable, vendor-primary source for the revision-A `MCAN_FBTP` (MCAN offset 0x0C)
internal bit-field layout exists: Microchip's own CMSIS Device Family Pack for the
SAM E70/S70/V70/V71 family, fetched directly from Microchip's pack distribution domain.

## The fact

**Register:** `MCAN_FBTP` — "Fast Bit Timing and Prescaler Register", MCAN offset 0x0C,
silicon revision A only (revision B renames it `MCAN_DBTP`, "Data Bit Timing and
Prescaler Register", same offset, different layout — corroborates errata DS80000767
§10.8, already in the corpus as F-same70-033).

| Field | Bit position | Width | Meaning |
|---|---|---|---|
| `FSJW`  | 0..1   | 2 bits | Fast (Re)Synchronization Jump Width |
| —       | 2..3   | 2 bits | Reserved |
| `FTSEG2`| 4..6   | 3 bits | Fast Time Segment After Sample Point |
| —       | 7      | 1 bit  | Reserved |
| `FTSEG1`| 8..11  | 4 bits | Fast Time Segment Before Sample Point |
| —       | 12..15 | 4 bits | Reserved |
| `FBRP`  | 16..20 | 5 bits | Fast Baud Rate Prescaler |
| —       | 21..22 | 2 bits | Reserved |
| `TDC`   | 23     | 1 bit  | Transceiver Delay Compensation (enable) |
| `TDCO`  | 24..28 | 5 bits | Transceiver Delay Compensation Offset |
| —       | 29..31 | 3 bits | Reserved |

Register mask: `0x1F9F0F73`. No documented reset value is given in this artifact (CMSIS
component headers define field positions/widths/masks, not POR reset content — SAME70
peripheral reset values are 0x00000000 for MCAN_FBTP per the datasheet's already-corpus
register-reset-value table, which is unaffected by this gap: the fix needed here was the
*field layout*, not the reset value).

## Source, exact version, and why it's rev-A-applicable

- **Artifact:** Microchip.SAME70_DFP (CMSIS Device Family Pack), **version 3.0.10**
  (released 2019-02-14, per its own `<release>` tag; "Succeeds Atmel.SAME70_DFP 2.3.98").
- **Fetched from:** `https://packs.download.microchip.com/Microchip.SAME70_DFP.3.0.10.atpack`
  — Microchip's own pack-distribution domain (`packs.download.microchip.com`); pack
  `<vendor>` tag = `Microchip`; pack `<url>` tag = `http://packs.download.atmel.com/`.
  Both are Microchip/Atmel-controlled domains. **This is a first-party download, not a
  GitHub mirror** — stronger than the Harmony/ASF GitHub sources the task brief also
  authorized (see "Sources considered and rejected" below).
- **Path inside the pack:** `same70a/include/component/mcan.h`, lines 69-116 (register
  definition) — see `snapshots/same70a_mcan_h_FBTP.txt` for the annotated excerpt and
  `snapshots/raw/same70a_component_mcan.h` for the full, unmodified file
  (sha256 `acfae4c2…f2e9c`).
- **Why `same70a` = revision A, not an assumption from folder naming:** the pack
  descriptor (`Microchip.SAME70_DFP.pdsc`) routes every **base** device part number
  (`ATSAME70J19`, `ATSAME70Q20`, `ATSAME70Q21`, `ATSAME70N19`, `ATSAME70J21`,
  `ATSAME70J20`, `ATSAME70Q19`, `ATSAME70N21`, `ATSAME70N20`) to `same70a/include/sam.h`,
  and every matching **"B"-suffixed** part (`ATSAME70Q21B`, `ATSAME70J21B`,
  `ATSAME70J20B`, `ATSAME70Q20B`, `ATSAME70J19B`, `ATSAME70N21B`, `ATSAME70N20B`,
  `ATSAME70N19B`, `ATSAME70Q19B`) to `same70b/include/sam.h`. The "B" suffix is
  Microchip's documented ordering-code convention for revision B silicon on this family
  — exactly the revision the errata (DS80000767) describes as the FBTP→DBTP rename
  point. See `snapshots/pdsc_device_revision_mapping.txt` for the full device list with
  line numbers, and `snapshots/raw/Microchip.SAME70_DFP.3.0.10.pdsc` for the raw file.
- **Corroboration:** `same70b/include/component/mcan.h` (same pack, same download) shows
  `MCAN_DBTP` at the same 0x0C offset with a genuinely different layout (`DSJW` 3 bits
  vs `FSJW` 2 bits, `DTSEG1` 5 bits vs `FTSEG1` 4 bits, and — the clearest fingerprint —
  bits 24-31 are **reserved** in `DBTP` where `FBTP` has `TDCO`, i.e. TDCO's disappearance
  from the bit-field is directly visible in the vendor's own rev-B header). See
  `snapshots/same70b_mcan_h_DBTP_corroboration.txt`.

## Currency caveat (read before citing)

The `same70a` device tree (and this FBTP header) is present in Microchip.SAME70_DFP
versions **3.0.10 through at least 4.4.78** (2019-02-14 – 2020-09-24, both fetched and
checked in this pass). It is **no longer shipped** starting somewhere before version
4.9.129 (2022-05-18) — checked and confirmed absent in 4.9.129, 4.10.248, 4.11.257, and
the current 4.13.292 (2026-01-31), which contain only `same70b/`. **Any claim materialized
from this fact must cite the specific historical pack version (3.0.10), not "the current
SAME70_DFP pack"** — Microchip has since dropped rev-A device support from the DFP
entirely (consistent with rev-A silicon reaching end-of-availability).

## MANDATORY gold-adjacency caveat

Per BPOST-RUNBOOK.md §B5: **this source is gold-adjacent.** The experiment's reference
traces (`reference-src/T1-hal.c` etc.) derive from vendor HAL/ASF code, and this fact
comes from the same vendor's CMSIS pack family (a sibling artifact to the ASF driver
sources, both authored by Atmel/Microchip and both present in the local
`demo/mcu_errata/vendor/microchip/` mirrors). This is **fine for grounding the product's
gap** — Microchip's own register header is about as authoritative as a fact can get for
a hardware register layout — but any claim entering the corpus from this source must be
flagged with this adjacency in its reliability block, and any experiment writeup citing
it must disclose that the source and the reference trace share a vendor lineage. This
is not circular (the header defines field positions; the reference trace exercises the
peripheral driver logic — they are not the same claim), but it is not independent
either, and must not be presented as if it were.

## Sources considered and rejected (before landing on the CMSIS pack)

Continuing the W3 ladder (`../RESULT.yaml`) into HAL/pack territory, per the task's
"where to look" list:

1. **`demo/mcu_errata/vendor/microchip/harmony-csp`** (local mirror,
   `github.com/Microchip-MPLAB-Harmony/csp.git`, commit `7eff5d0`) — **primary_vendor by
   domain** (official Microchip GitHub org), but `mcan_11273/templates/plib_mcan*.ftl`
   and `config/mcan.py` only *reference* the `MCAN_FBTP_FSJW/FTSEG1/FTSEG2/FBRP` macro
   names (used to detect rev-A via `mcanReg[index].getAttribute("name") == "MCAN_FBTP"`
   against an ATDF file) — they do **not** define the macros' bit positions themselves;
   Harmony CSP consumes the CMSIS pack rather than shipping its own register header.
   Confirms the fact exists and is named consistently, but is not itself the quotable
   layout. Not rejected, just insufficient alone — superseded by the CMSIS pack finding.
2. **`demo/mcu_errata/vendor/microchip/harmony-csp-apps-same70`**
   (`github.com/Microchip-MPLAB-Harmony/csp_apps_sam_e70_s70_v70_v71.git`) — same
   situation: generated example code calls the PLIB, does not define the register.
3. **`demo/mcu_errata/vendor/microchip/asf3-sam-mirror`**
   (`github.com/avrxml/asf.git`) — **does** contain the full FBTP layout verbatim
   (`sam/utils/cmsis/same70/include/component/mcan.h`, byte-identical field positions
   to the CMSIS pack finding — expected, since ASF3 ships the same CMSIS component
   headers). **Capped at `reputable_secondary`, not `primary_vendor`, despite being a
   verbatim copy of Atmel-authored content** — verified via WebFetch that
   `github.com/avrxml` is a community-run mirror ("merry christmas, have some asf
   without registration" — its own repo description), not a Microchip/Atmel-controlled
   GitHub org or domain. The project's own vendor README
   (`demo/mcu_errata/vendor/microchip/README.md`) already flagged this. Mechanically
   capped exactly as W3's `datasheetarchive.com` mirror was (RESULT.yaml rule 2/3):
   content authenticity does not override hosting-domain control. Useful only as
   corroboration that the CMSIS pack finding is consistent across distribution channels.
4. **`packs.download.microchip.com` root index** — checked for a direct SAME70/S70/V70/V71
   DFP listing; the top-level browse page doesn't surface it directly (paginated/
   alphabetical), but the exact download URL pattern
   (`Microchip.<PACKNAME>.<version>.atpack`) resolved directly and is the artifact used
   above — this **is** the primary_vendor source, no GitHub intermediary at all.
5. **Keil pack-version listing** (`keil.arm.com/packs/same70_dfp-microchip/versions/`) —
   used *only* to enumerate historical version numbers/dates (per the task brief,
   "keil.com may corroborate, never be primary"); no field-layout fact was taken from
   it, only version metadata used to pick which official-domain download to fetch.

No community/forum source was re-consulted (W3 already logged can-wiki.info/manualzz/TI
E2E/Infineon KBA as `community`-tier and not authoritative for a register map; that
verdict stands and is superseded by the CMSIS pack finding regardless).

## Effect on the escalation and T1

The `ask_expert` escalation (`../escalation-fbtp-revA.json`) can now be answered from a
grounded, citable vendor-primary source instead of remaining open. This does **not**
itself constitute the T1 v4 counted retest — per the operator's B5 gate, the retest is a
separate, explicitly-authorized step with its own pre-registration and freeze-lock. This
research pass only supplies the fact; it does not draft or bind the Finding, and no
subject-API calls were made.

## Deliverable checklist

- [x] `vendor-primary/snapshots/same70a_mcan_h_FBTP.txt` — annotated FBTP excerpt
- [x] `vendor-primary/snapshots/same70b_mcan_h_DBTP_corroboration.txt` — annotated DBTP excerpt
- [x] `vendor-primary/snapshots/pdsc_device_revision_mapping.txt` — annotated device-mapping excerpt
- [x] `vendor-primary/snapshots/raw/` — full unmodified vendor files + sha256 manifest
- [x] This REPORT.md — verdict, field layout, artifact/version, rev-A applicability,
      currency caveat, mandatory gold-adjacency caveat, rejected-source log
- [x] `specs/EXECUTION-TRACKER.md` §B B5 updated (see tracker; this commit)
