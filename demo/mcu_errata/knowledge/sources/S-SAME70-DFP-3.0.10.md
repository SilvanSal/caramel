---
id: S-SAME70-DFP-3.0.10
citation: "Microchip SAME70 CMSIS Device Family Pack (Microchip.SAME70_DFP), historical version 3.0.10 (released 2019-02-14), downloaded from packs.download.microchip.com/Microchip.SAME70_DFP.3.0.10.atpack; file same70a/include/component/mcan.h (rev-A device tree)."
integrity: green
source_format: other
extraction_confidence: high
locator_ambiguity: unambiguous
human_checked: false
human_check_reason: "GOLD-ADJACENT (BPOST-RUNBOOK.md B5; REPORT.md MANDATORY gold-adjacency caveat): this Microchip CMSIS register header shares vendor lineage (Atmel/Microchip) with the experiment's reference traces (reference-src/*, derived from vendor HAL/ASF). It is authoritative for the register field layout but is NOT independent of the gold; any experiment writeup citing a claim backed by this source MUST disclose the adjacency. human_checked stays false pending an independent (non-vendor-HAL) corroboration of the rev-A MCAN_FBTP field positions."
reliability:
  tier: primary_vendor
notes: "Currency caveat (REPORT.md Currency caveat): the same70a device tree (and this MCAN_FBTP header) ships in Microchip.SAME70_DFP versions 3.0.10 through at least 4.4.78; Microchip dropped rev-A device support from later DFPs (confirmed absent by 4.9.129 and later). Any claim MUST cite the historical 3.0.10 pack explicitly, never 'the current SAME70_DFP'. source_format 'other' = C-preprocessor header (not a PDF); the passage is a verbatim contiguous span of the MCAN_FBTP field-definition #define block. Gold-adjacency: see human_check_reason."
---

Source: Microchip SAME70 CMSIS Device Family Pack (Microchip.SAME70_DFP) **version 3.0.10** (released 2019-02-14), downloaded from `packs.download.microchip.com/Microchip.SAME70_DFP.3.0.10.atpack`. The passage below is a **verbatim contiguous span** (lines 91-116) of `same70a/include/component/mcan.h` from the raw snapshot `experiment/followup/research-fbtp/vendor-primary/snapshots/raw/same70a_component_mcan.h`. `same70a` = revision-A silicon per the pack `.pdsc` device to directory mapping (see `experiment/followup/research-fbtp/vendor-primary/REPORT.md`). It defines the `MCAN_FBTP` "Fast Bit Timing and Prescaler Register" (MCAN offset 0x0C) field positions, widths (via masks), and the register mask 0x1F9F0F73. **Gold-adjacent** and **rev-A-historical** - read the frontmatter `human_check_reason` and `notes` before citing.

<!-- passage: same70a-mcan.h-L91-L116 -->
#define MCAN_FBTP_OFFSET                    (0x0C)                                        /**<  (MCAN_FBTP) Fast Bit Timing and Prescaler Register  Offset */

#define MCAN_FBTP_FSJW_Pos                  0                                              /**< (MCAN_FBTP) Fast (Re) Synchronization Jump Width Position */
#define MCAN_FBTP_FSJW_Msk                  (_U_(0x3) << MCAN_FBTP_FSJW_Pos)               /**< (MCAN_FBTP) Fast (Re) Synchronization Jump Width Mask */
#define MCAN_FBTP_FSJW(value)               (MCAN_FBTP_FSJW_Msk & ((value) << MCAN_FBTP_FSJW_Pos))
#define MCAN_FBTP_FTSEG2_Pos                4                                              /**< (MCAN_FBTP) Fast Time Segment After Sample Point Position */
#define MCAN_FBTP_FTSEG2_Msk                (_U_(0x7) << MCAN_FBTP_FTSEG2_Pos)             /**< (MCAN_FBTP) Fast Time Segment After Sample Point Mask */
#define MCAN_FBTP_FTSEG2(value)             (MCAN_FBTP_FTSEG2_Msk & ((value) << MCAN_FBTP_FTSEG2_Pos))
#define MCAN_FBTP_FTSEG1_Pos                8                                              /**< (MCAN_FBTP) Fast Time Segment Before Sample Point Position */
#define MCAN_FBTP_FTSEG1_Msk                (_U_(0xF) << MCAN_FBTP_FTSEG1_Pos)             /**< (MCAN_FBTP) Fast Time Segment Before Sample Point Mask */
#define MCAN_FBTP_FTSEG1(value)             (MCAN_FBTP_FTSEG1_Msk & ((value) << MCAN_FBTP_FTSEG1_Pos))
#define MCAN_FBTP_FBRP_Pos                  16                                             /**< (MCAN_FBTP) Fast Baud Rate Prescaler Position */
#define MCAN_FBTP_FBRP_Msk                  (_U_(0x1F) << MCAN_FBTP_FBRP_Pos)              /**< (MCAN_FBTP) Fast Baud Rate Prescaler Mask */
#define MCAN_FBTP_FBRP(value)               (MCAN_FBTP_FBRP_Msk & ((value) << MCAN_FBTP_FBRP_Pos))
#define MCAN_FBTP_TDC_Pos                   23                                             /**< (MCAN_FBTP) Transceiver Delay Compensation Position */
#define MCAN_FBTP_TDC_Msk                   (_U_(0x1) << MCAN_FBTP_TDC_Pos)                /**< (MCAN_FBTP) Transceiver Delay Compensation Mask */
#define MCAN_FBTP_TDC                       MCAN_FBTP_TDC_Msk                              /**< \deprecated Old style mask definition for 1 bit bitfield. Use MCAN_FBTP_TDC_Msk instead */
#define   MCAN_FBTP_TDC_DISABLED_Val        _U_(0x0)                                       /**< (MCAN_FBTP) Transceiver Delay Compensation disabled.  */
#define   MCAN_FBTP_TDC_ENABLED_Val         _U_(0x1)                                       /**< (MCAN_FBTP) Transceiver Delay Compensation enabled.  */
#define MCAN_FBTP_TDC_DISABLED              (MCAN_FBTP_TDC_DISABLED_Val << MCAN_FBTP_TDC_Pos)  /**< (MCAN_FBTP) Transceiver Delay Compensation disabled. Position  */
#define MCAN_FBTP_TDC_ENABLED               (MCAN_FBTP_TDC_ENABLED_Val << MCAN_FBTP_TDC_Pos)  /**< (MCAN_FBTP) Transceiver Delay Compensation enabled. Position  */
#define MCAN_FBTP_TDCO_Pos                  24                                             /**< (MCAN_FBTP) Transceiver Delay Compensation Offset Position */
#define MCAN_FBTP_TDCO_Msk                  (_U_(0x1F) << MCAN_FBTP_TDCO_Pos)              /**< (MCAN_FBTP) Transceiver Delay Compensation Offset Mask */
#define MCAN_FBTP_TDCO(value)               (MCAN_FBTP_TDCO_Msk & ((value) << MCAN_FBTP_TDCO_Pos))
#define MCAN_FBTP_MASK                      _U_(0x1F9F0F73)                                /**< \deprecated (MCAN_FBTP) Register MASK  (Use MCAN_FBTP_Msk instead)  */
#define MCAN_FBTP_Msk                       _U_(0x1F9F0F73)                                /**< (MCAN_FBTP) Register Mask  */
<!-- /passage -->
