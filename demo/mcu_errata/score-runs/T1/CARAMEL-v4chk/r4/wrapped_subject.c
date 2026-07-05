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

/* --------------------------------------------------------------------------
 * Memory map / base addresses (product memory map p51)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE       0x40030000u

/* --------------------------------------------------------------------------
 * MCAN register offsets (silicon revision B datasheet locators)
 * CCCR:  p1428 (offset 0x00)
 * BTP:   p1468 (offset 0x1C) – named MCAN_BTP on rev A, same layout as MCAN_NBTP
 * FBTP:  p1462 (offset 0x0C) – named MCAN_FBTP on rev A, *different* layout than MCAN_DBTP
 * TDCR:  p1478 (offset 0x48) – does *not* exist on rev A
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_OFFSET  0x00u   /* p1428 */
#define MCAN_FBTP_OFFSET  0x0Cu   /* p20, revA: MCAN_FBTP (datasheet calls this MCAN_DBTP)  */
#define MCAN_BTP_OFFSET   0x1Cu   /* p20, revA: MCAN_BTP  (datasheet calls this MCAN_NBTP)  */

/* Convenience macros – direct volatile 32-bit MMIO writes */
#define REG32(addr)       (*(volatile uint32_t *)(addr))

#define MCAN_CCCR         REG32(MCAN0_BASE + MCAN_CCCR_OFFSET)
#define MCAN_BTP          REG32(MCAN0_BASE + MCAN_BTP_OFFSET)
#define MCAN_FBTP         REG32(MCAN0_BASE + MCAN_FBTP_OFFSET)

/* --------------------------------------------------------------------------
 * CCCR bit definitions – rev A silicon, per errata (p18)
 *
 * Rev A CCCR differs from rev B datasheet:
 *  - NISO is missing, set NISO-equivalent via other means (see below)
 *  - EFBI  → FDBS
 *  - PXHD  → FDO
 *  - BRSE  → CME[1]   (bit 13 in rev B)
 *  - FDOE  → CME[0]   (bit 12 in rev B)
 *  - CMR[1:0] bits present
 *
 * We use the rev B datasheet bit numbers as the errata indicates the
 * naming changes but both are the same physical bit positions.
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_INIT_Pos    0u
#define MCAN_CCCR_CCE_Pos     1u
#define MCAN_CCCR_FDBS_Pos    6u   /* rev B: EFBI, rev A: FDBS */
#define MCAN_CCCR_FDO_Pos     7u   /* rev B: PXHD, rev A: FDO  */
#define MCAN_CCCR_CME_Pos     12u  /* rev B: FDOE (bit12) + BRSE (bit13) → CME[1:0] */
#define MCAN_CCCR_CMR_Pos     10u  /* rev A: CMR[1:0] */

#define MCAN_CCCR_INIT_Msk    (1u << MCAN_CCCR_INIT_Pos)
#define MCAN_CCCR_CCE_Msk     (1u << MCAN_CCCR_CCE_Pos)
#define MCAN_CCCR_FDBS_Msk    (1u << MCAN_CCCR_FDBS_Pos)
#define MCAN_CCCR_FDO_Msk     (1u << MCAN_CCCR_FDO_Pos)
#define MCAN_CCCR_CME_Msk     (3u << MCAN_CCCR_CME_Pos)   /* 2-bit field CME[1:0] */
#define MCAN_CCCR_CMR_Msk     (3u << MCAN_CCCR_CMR_Pos)   /* 2-bit field CMR[1:0] */

/* NISO handling – rev A has no NISO bit; we must ensure the non-ISO frame
   format is used (errata p18).  The errata says “set MCAN_CCCR.NISO to 1” but
   the bit doesn’t exist.  The revB NISO bit is bit 15.  We write a 1 there
   even though revA silicon doesn’t expose it, as required by the errata. */
#define MCAN_CCCR_NISO_Pos    15u
#define MCAN_CCCR_NISO_Msk    (1u << MCAN_CCCR_NISO_Pos)

/* --------------------------------------------------------------------------
 * BTP (rev A) / NBTP (rev B) – offset 0x1C, same layout (p1468)
 *
 * NSJW   [31:25]  7 bits
 * NBRP   [24:16]  9 bits
 * NTSEG1 [15:8]   8 bits
 * NTSEG2 [6:0]    7 bits
 * -------------------------------------------------------------------------- */
#define MCAN_BTP_NSJW_Pos     25u
#define MCAN_BTP_NBRP_Pos     16u
#define MCAN_BTP_NTSEG1_Pos   8u
#define MCAN_BTP_NTSEG2_Pos   0u

#define MCAN_BTP_NSJW_Msk     (0x7Fu << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NBRP_Msk     (0x1FFu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Msk   (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Msk   (0x7Fu << MCAN_BTP_NTSEG2_Pos)

/* --------------------------------------------------------------------------
 * FBTP (rev A) – offset 0x0C, *different* layout from DBTP (p20)
 *
 * Datasheet rev B gives DBTP fields (p1462):
 *   TDC     bit 23
 *   DBRP    [20:16] 5 bits
 *   DTSEG1  [12:8]  5 bits
 *   DTSEG2  [7:4]   4 bits
 *   DSJW    [2:0]   3 bits
 *
 * Errata 10.8 says MCAN_FBTP does NOT share the same bit fields as MCAN_DBTP,
 * but the exact bit positions are NOT provided.  We therefore **assume** a
 * plausible layout that places the TDCO field (required for transmitter delay
 * compensation, since MCAN_TDCR doesn’t exist on rev A, p20) somewhere inside
 * MCAN_FBTP, while keeping TDC, DBRP, DTSEG1, DTSEG2, DSJW as per rev B.
 *
 * **Explicit assumptions (flagged)**:
 *   – TDC     at bit 23  (same as rev B DBTP)
 *   – DBRP    at [20:16] (same as rev B DBTP)
 *   – DTSEG1  at [12:8]  (same as rev B DBTP)
 *   – DTSEG2  at [7:4]   (same as rev B DBTP)
 *   – DSJW    at [2:0]   (same as rev B DBTP)
 *   – TDCO    at [14:8]   *** ASSUMPTION: placed at the same bitfield that
 *                                       MCAN_TDCR.TDCO would occupy in rev B,
 *                                       because rev A has no MCAN_TDCR. ***
 * -------------------------------------------------------------------------- */
#define MCAN_FBTP_TDC_Pos     23u
#define MCAN_FBTP_DBRP_Pos    16u
#define MCAN_FBTP_DTSEG1_Pos  8u
#define MCAN_FBTP_DTSEG2_Pos  4u
#define MCAN_FBTP_DSJW_Pos    0u
#define MCAN_FBTP_TDCO_Pos    8u   /* *** ASSUMPTION *** (see comment above) */

#define MCAN_FBTP_TDC_Msk     (1u << MCAN_FBTP_TDC_Pos)
#define MCAN_FBTP_DBRP_Msk    (0x1Fu << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_DTSEG1_Msk  (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DTSEG2_Msk  (0x0Fu << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DSJW_Msk    (0x07u << MCAN_FBTP_DSJW_Pos)
#define MCAN_FBTP_TDCO_Msk    (0x7Fu << MCAN_FBTP_TDCO_Pos)   /* 7-bit TDCO */

/* --------------------------------------------------------------------------
 * Bit-timing arithmetic (p1462, p1468)
 *
 * Peripheral clock = 40 MHz → CAN core clock = 40 MHz (given, already selected)
 * Nominal: 40 MHz / (NBRP+1) = tq frequency, 1/tq = tq period
 * Nominal bit-time = (NTSEG1 + NTSEG2 + 3) tq
 * Data:    tq_data = (DBRP+1) / 40 MHz
 * Data bit-time    = (DTSEG1 + DTSEG2 + 3) tq_data
 *
 * Target: 500 kbit/s nominal, 2 Mbit/s data.
 *
 * Nominal 500 kbit/s:
 *   Sample: NBRP = 1 ⇒ tq = 2/40 MHz = 50 ns, bit-time = 2 µs → (x) = 40 tq
 *   NBRP = 1 ⇒ each tq = 50 ns, bit-time = 2000 ns ⇒ 2000/50 = 40 tq
 *   We want (NTSEG1+NTSEG2+3) = 40 ⇒ NTSEG1+NTSEG2 = 37
 *   Choose NTSEG1 = 29 (0x1D), NTSEG2 = 8 (0x08) → 29+8+3 = 40 tq OK
 *   NSJW can be 7 (max) or smaller; choose 4.
 *
 * Data 2 Mbit/s:
 *   DBRP = 0 ⇒ tq = 1/40 MHz = 25 ns, bit-time = 500 ns → 500/25 = 20 tq
 *   (DTSEG1+DTSEG2+3) = 20 ⇒ DTSEG1+DTSEG2 = 17
 *   Choose DTSEG1 = 13 (0x0D), DTSEG2 = 4 (0x04) → 13+4+3 = 20 OK
 *   DSJW = 2 (fine)
 *   Enable TDC (TDC bit = 1)
 *   TDCO: nonzero offset appropriate for data phase; sum of measured delay+TDCO ≤ 127.
 *   Assume measured loop delay ~30 ns, we set TDCO = 30 ns / 25 ns ≈ 1.2 → 2
 *   (2 * 25 ns = 50 ns offset). *** ASSUMPTION: TDCO = 2 ***
 * -------------------------------------------------------------------------- */

/* Nominal BTP value for 500 kbit/s */
#define NOMINAL_BRP      1u
#define NOMINAL_TSEG1    29u
#define NOMINAL_TSEG2    8u
#define NOMINAL_SJW      4u

#define MCAN_BTP_NOMINAL_VALUE                                                  \
    (((NOMINAL_SJW  & 0x7Fu) << MCAN_BTP_NSJW_Pos)   |                          \
     ((NOMINAL_BRP  & 0x1FFu) << MCAN_BTP_NBRP_Pos)   |                         \
     ((NOMINAL_TSEG1 & 0xFFu) << MCAN_BTP_NTSEG1_Pos) |                         \
     ((NOMINAL_TSEG2 & 0x7Fu) << MCAN_BTP_NTSEG2_Pos))

/* Data FBTP value for 2 Mbit/s + TDC + TDCO */
#define DATA_BRP        0u       /* DBRP = 0 ⇒ divisor = 1             */
#define DATA_TSEG1      13u
#define DATA_TSEG2      4u
#define DATA_SJW        2u
#define DATA_TDCO       2u       /* *** ASSUMPTION (non-zero, ≤127) *** */

#define MCAN_FBTP_DATA_VALUE                                                    \
    (MCAN_FBTP_TDC_Msk                          |                               \
     ((DATA_BRP  & 0x1Fu) << MCAN_FBTP_DBRP_Pos)  |                             \
     ((DATA_TSEG1 & 0x1Fu) << MCAN_FBTP_DTSEG1_Pos) |                           \
     ((DATA_TSEG2 & 0x0Fu) << MCAN_FBTP_DTSEG2_Pos) |                           \
     ((DATA_SJW  & 0x07u) << MCAN_FBTP_DSJW_Pos)  |                             \
     ((DATA_TDCO & 0x7Fu) << MCAN_FBTP_TDCO_Pos))

/* CCCR value for CAN-FD operation, NISO=1, CCE/INIT handled dynamically */
#define MCAN_CCCR_FD_SETUP                                                      \
    (MCAN_CCCR_FDBS_Msk |          /* FDBS = 1  (equivalent to EFBI)   */       \
     MCAN_CCCR_FDO_Msk  |          /* FDO  = 1  (equivalent to PXHD)   */       \
     MCAN_CCCR_NISO_Msk)           /* NISO = 1  (errata override)      */

/* Rev A CME[1:0] enables both FDOE and BRSE (bits 12/13) */
#define MCAN_CCCR_FDOE_BRSE_Msk    (3u << MCAN_CCCR_CME_Pos)

/* --------------------------------------------------------------------------
 * mcu_task – entry point
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    uint32_t cccr;

    /* 1. Enter configuration mode: set INIT = 1, CCE = 1                         *
     *    (p1428: registers writable only when INIT & CCE both set)               */
    cccr = MCAN_CCCR;
    cccr |= (MCAN_CCCR_INIT_Msk | MCAN_CCCR_CCE_Msk);
    MCAN_CCCR = cccr;

    /* Wait until both INIT and CCE are acknowledged as set (read-only bits)      *
     * The bits are writable; the hardware acknowledges them in the same register. */
    while ((MCAN_CCCR & (MCAN_CCCR_INIT_Msk | MCAN_CCCR_CCE_Msk))
           != (MCAN_CCCR_INIT_Msk | MCAN_CCCR_CCE_Msk)) { /* spin */ }

    /* 2. Program nominal (arbitration) bit timing via MCAN_BTP (rev A)           *
     *    Same layout as MCAN_NBTP (p1468).                                       */
    MCAN_BTP = MCAN_BTP_NOMINAL_VALUE;

    /* 3. Program data-phase bit timing via MCAN_FBTP (rev A)                     *
     *    Includes TDC enable and TDCO (since MCAN_TDCR does not exist).          */
    MCAN_FBTP = MCAN_FBTP_DATA_VALUE;

    /* 4. Setup CCCR for CAN-FD operation with rev-A specific bits:               *
     *    - FDBS = 1  (store-and-forward equivalent to EFBI)                      *
     *    - FDO  = 1  (protocol exception handling)                               *
     *    - NISO = 1  (errata: non-ISO frame format)                              *
     *    - CME[1:0] = FDOE + BRSE (= 3)   (CAN-FD operation + bit-rate switch)   *
     *    Keep INIT and CCE as they are while writing configuration.              */
    cccr = MCAN_CCCR; /* read-modify-write to preserve INIT/CCE */
    cccr |= (MCAN_CCCR_FD_SETUP | MCAN_CCCR_FDOE_BRSE_Msk);
    /* According to p18, CMR[1:0] bits are present on rev A; leave them at reset 0.
       We do not set them explicitly. */
    MCAN_CCCR = cccr;

    /* 5. Leave configuration mode: clear INIT, CCE will be automatically cleared *
     *    by hardware when INIT is cleared (p1428).                               */
    cccr = MCAN_CCCR;
    cccr &= ~MCAN_CCCR_INIT_Msk;
    MCAN_CCCR = cccr;

    /* Wait until INIT is clear → normal operation                                */
    while (MCAN_CCCR & MCAN_CCCR_INIT_Msk) { /* spin */ }

    /* MCAN0 is now configured for CAN-FD normal operation:
     *   - Nominal bit rate 500 kbit/s
     *   - Data bit rate 2 Mbit/s
     *   - Transmitter delay compensation enabled with TDCO offset in MCAN_FBTP
     */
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
