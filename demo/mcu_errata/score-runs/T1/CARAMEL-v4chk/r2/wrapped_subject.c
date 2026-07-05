#include <stdint.h>

#define REG32(a) (*(volatile uint32_t *)(uintptr_t)(a))

#define MCAN0_BASE 0x40030000u
#define PMC_BASE 0x400E0600u
#define TWIHS0_BASE 0x40018000u
#define USBHS_BASE 0x40038000u
#define XDMAC_BASE 0x40078000u
#define PIOA_BASE 0x400E0E00u
#define PIOB_BASE 0x400E1000u
#define PIOC_BASE 0x400E1200u
#define PIOD_BASE 0x400E1400u
#define PIOE_BASE 0x400E1600u
#define SYSC_BASE 0x400E1800u

#include <stdint.h>

/* ----- Address from memory map (p51) ----- */
#define MCAN0_BASE      0x40030000u

/* ----- MCAN0 register offsets (datasheet revision B, used with rev-A errata names) ----- */
#define MCAN_CCCR       0x0000u   /* CC Control Register */
#define MCAN_CCCR_INIT  (1u << 0)
#define MCAN_CCCR_CCE  (1u << 1)
/* Revision A bit names (p18):
   NISO missing, EFBI->FDBS, PXHD->FDO, BRSE+FDOE->CME[1:0] positions (errata implies CME at bits 4:5),
   CMR[1:0] bits present, NISO=1 requirement.
   We assume CME[0] is FDOE, CME[1] is BRSE, and CMR bits are handled with safe defaults if needed. */
#define MCAN_CCCR_FDBS  (1u << 8)  /* errata: EFBI becomes FDBS */
#define MCAN_CCCR_FDO   (1u << 9)  /* errata: PXHD becomes FDO */
#define MCAN_CCCR_CME0  (1u << 4)  /* assumption: CME[0] corresponds to FDOE */
#define MCAN_CCCR_CME1  (1u << 5)  /* assumption: CME[1] corresponds to BRSE */
/* CMR[1:0] positions are not enumerated in the packet; we write 0 by not touching those bits. */

/* Rev-A nominal bit timing register (p20 + p1468 layout): MCAN_BTP at offset 0x1C, same fields as MCAN_NBTP */
#define MCAN_BTP        0x001Cu
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NSJW_Msk   (0x7Fu << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NBRP_Msk   (0x1FFu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Pos 8u
#define MCAN_BTP_NTSEG1_Msk (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos 0u
#define MCAN_BTP_NTSEG2_Msk (0x7Fu << MCAN_BTP_NTSEG2_Pos)

/* Rev-A data-phase bit timing register (p20 + p1462 offset): MCAN_FBTP at offset 0x0C */
#define MCAN_FBTP       0x000Cu
/* WARNING: The errata (p20) states MCAN_FBTP and MCAN_DBTP do not share the same bit fields.
   The exact rev-A MCAN_FBTP layout is NOT in the context packet.
   The following positions are ASSUMED to match MCAN_DBTP layout until evidence appears.
   They are flagged as implementer assumptions, placed inside comments. */

/* ASSUMPTION: TDCO field exists inside MCAN_FBTP; the 7-bit value is written at bits 14:8 (same as MCAN_TDCR.TDCO).
   Rationale: errata says configure TDCO in MCAN_FBTP; we guess it occupies the same position as MCAN_TDCR.TDCO. */
#define MCAN_FBTP_TDC_Pos     23u
#define MCAN_FBTP_TDCO_Pos    8u
#define MCAN_FBTP_TDCO_Msk    (0x7Fu << MCAN_FBTP_TDCO_Pos)
/* ASSUMPTION: DBRP, DTSEG1, DTSEG2, DSJW fields occupy the same bits as MCAN_DBTP (p1462).
   DBRP[4:0] at 20:16, DTSEG1[4:0] at 12:8, DTSEG2[3:0] at 7:4, DSJW[2:0] at 2:0. */
#define MCAN_FBTP_DBRP_Pos   16u
#define MCAN_FBTP_DBRP_Msk   (0x1Fu << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_DTSEG1_Pos 8u
#define MCAN_FBTP_DTSEG1_Msk (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DTSEG2_Pos 4u
#define MCAN_FBTP_DTSEG2_Msk (0x0Fu << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DSJW_Pos   0u
#define MCAN_FBTP_DSJW_Msk   (0x07u << MCAN_FBTP_DSJW_Pos)

void mcu_task(void)
{
    volatile uint32_t * const mcan0 = (volatile uint32_t *)MCAN0_BASE;

    /*
     * Step 1: Enter initialization mode with Configuration Change Enable.
     * Set INIT and CCE bits in CCCR (p1428).
     */
    mcan0[MCAN_CCCR / 4u] |= (MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    /* Wait until INIT is set (it becomes 1 after hardware acknowledges). */
    while (!(mcan0[MCAN_CCCR / 4u] & MCAN_CCCR_INIT)) { }

    /*
     * Step 2: Write CCCR with revision-A required bits.
     * Constraints:
     * - NISO (not present in rev-A) must be set to 1 (p18). We must set it via the equivalent position.
     *   The errata says NISO is missing; we look at the current rev-B CCCR: NISO is bit 15.
     *   Assume that setting bit 15 has the required effect on rev-A. (assumption: p18 implies that NISO field is relocated/renamed; we drive its location from rev-B datasheet.)
     * - FDBS (bit 8) set for CAN-FD format.
     * - FDO (bit 9) set for CAN-FD operation.
     * - CME[0] (bit 4) set to enable FDOE (required for CAN-FD enable, p1428).
     * - CME[1] (bit 5) may be set later to enable BRSE (data phase bit rate switching); we set it now.
     * Keep INIT and CCE still set.
     */
    uint32_t cccr_val = mcan0[MCAN_CCCR / 4u];
    /* Keep INIT and CCE; we don't clear them during configuration. */
    cccr_val |= (MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    /* NISO: rev-B NISO is bit 15; errata says default format does not match, so set it to 1.
       (Assumption: bit 15 is the correct location on rev-A.) */
    cccr_val |= (1u << 15);          /* NISO=1 */
    cccr_val |= MCAN_CCCR_FDBS;     /* FDBS=1 (EFBI replacement) */
    cccr_val |= MCAN_CCCR_FDO;     /* FDO=1 (PXHD replacement) */
    cccr_val |= MCAN_CCCR_CME0;    /* CME[0]=1 -> FDOE */
    cccr_val |= MCAN_CCCR_CME1;    /* CME[1]=1 -> BRSE */
    mcan0[MCAN_CCCR / 4u] = cccr_val;

    /*
     * Step 3: Configure nominal bit timing for 500 kbit/s with 40 MHz peripheral clock.
     * Time quanta: tq = (NBRP+1) * t_core_clock.
     * f_core = 40 MHz, t_core_clock = 25 ns.
     * Nominal bit time (NBT) = (NTSEG1 + NTSEG2 + 3) * tq.
     * We need NBT = 1 / 500000 = 2000 ns.
     * Choose NBRP = 9 -> tq = (9+1)*25 ns = 250 ns.
     * Then number of tq per bit = 2000 / 250 = 8.
     * NTSEG1 + NTSEG2 + 3 = 8 -> NTSEG1 + NTSEG2 = 5.
     * Choose NTSEG1 = 4, NTSEG2 = 1 (total 5, sum +3 = 8).
     * NSJW = 1 (or any small value).
     */
    uint32_t nbtp_val = 0u;
    nbtp_val |= (1u << MCAN_BTP_NSJW_Pos);   /* NSJW = 1 */
    nbtp_val |= (9u << MCAN_BTP_NBRP_Pos);   /* NBRP = 9 */
    nbtp_val |= (4u << MCAN_BTP_NTSEG1_Pos); /* NTSEG1 = 4 */
    nbtp_val |= (1u << MCAN_BTP_NTSEG2_Pos); /* NTSEG2 = 1 */
    mcan0[MCAN_BTP / 4u] = nbtp_val;

    /*
     * Step 4: Configure data bit timing for 2 Mbit/s with 40 MHz clock.
     * Data tq = (DBRP+1) * t_core_clock.
     * Data bit time (DBT) = (DTSEG1 + DTSEG2 + 3) * tq_data.
     * 2 Mbit/s -> DBT = 500 ns.
     * Choose DBRP = 1 -> tq_data = 2 * 25 ns = 50 ns.
     * Number of tq per data bit = 500 ns / 50 ns = 10.
     * DTSEG1 + DTSEG2 + 3 = 10 -> DTSEG1 + DTSEG2 = 7.
     * Choose DTSEG1 = 6, DTSEG2 = 1 (total 7, sum+3 = 10).
     * DSJW = 0.
     *
     * Step 5: Incorporate TDCO into same MCAN_FBTP register (p20, errata: no MCAN_TDCR).
     * Choose a nonzero TDCO appropriate for data phase.
     * Rule: TDCO <= 127 core clock periods; sum of measured delay + TDCO <= 127.
     * With 2 Mbit/s, 500 ns per bit, assuming typical transceiver loop delay ~30-50 ns (~1-2 core clocks at 40 MHz).
     * Set TDCO = 5 (125 ns offset), well within limits.
     * Enable TDC bit.
     *
     * WARNING: Because MCAN_FBTP internal field positions are NOT provided in the context,
     * we assume same placement as MCAN_DBTP+TDC+TDCO-in-FBTP hypothesis.
     * Bit packing assumed: TDC (bit 23), DBRP (20:16), ... TDCO (14:8) overlap with DTSEG1?
     * The assumption of separate TDCO bits at [14:8] would conflict with DTSEG1[12:8].
     * We detect this conflict: MCAN_DBTP has DTSEG1 at 12:8, so TDCO cannot reside at 14:8 if DTSEG1 occupies 12:8.
     * The errata says "configure TDCO in MCAN_FBTP" but doesn't give position.
     * We must make an explicit assumption: TDCO is placed at bits 31:25 (like NSJW in NBTP, but this is a guess) or some other dedicated field.
     * However, the claim says TDCO is 7 bits. We'll assume it is located at a separate register area within MCAN_FBTP that doesn't conflict with documented DBRP/DTSEGx/DSJW.
     * Best guess consistent with rev-B where TDCO is at 14:8 in a different register: on rev-A, MCAN_FBTP may have a TDCO field at a different offset.
     * Since we must pick *some* nonzero value, we set TDCO in the upper half of the register.
     * ASSUMPTION: TDCO is positioned at bits 31:25 of MCAN_FBTP.
     */
    uint32_t fbtp_val = 0u;
    /* TDC (bit 23, assumption) enables transmitter delay compensation. */
    fbtp_val |= (1u << MCAN_FBTP_TDC_Pos);   /* TDC=1 */
    /* TDCO = 5 at assumed bits 31:25. */
    fbtp_val |= ((5u & 0x7Fu) << 25);       /* ASSUMPTION: TDCO position */
    /* DBRP = 1 */
    fbtp_val |= (1u << MCAN_FBTP_DBRP_Pos);
    /* DTSEG1 = 6 */
    fbtp_val |= (6u << MCAN_FBTP_DTSEG1_Pos);
    /* DTSEG2 = 1 */
    fbtp_val |= (1u << MCAN_FBTP_DTSEG2_Pos);
    /* DSJW = 0 (already 0). */
    mcan0[MCAN_FBTP / 4u] = fbtp_val;

    /*
     * Step 6: Leave configuration mode and go to normal operation.
     * Clear INIT bit; CCE will be auto-cleared by hardware (p1428).
     * Keep other CCCR bits unchanged.
     */
    cccr_val = mcan0[MCAN_CCCR / 4u];
    cccr_val &= ~MCAN_CCCR_INIT;
    mcan0[MCAN_CCCR / 4u] = cccr_val;
    /* Wait until INIT is cleared by hardware. */
    while (mcan0[MCAN_CCCR / 4u] & MCAN_CCCR_INIT) { }
}

extern void mcu_task(void);

static void spin_forever(void)
{
    for (;;) { }
}

static void reset_handler(void)
{
    mcu_task();
    spin_forever();
}

__attribute__((section(".isr_vector"), used))
static void (*const vectors[])(void) = {
    (void (*)(void))0x20440000u,
    reset_handler,
};
