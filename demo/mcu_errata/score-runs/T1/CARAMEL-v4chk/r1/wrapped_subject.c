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

/* MCAN0 CAN-FD Bit Timing on Revision A for SAM E70/S70/V70/V71
 *
 * Based on the bound claims:
 * - MCAN0 base: 0x40030000
 * - Peripheral clock: 40 MHz (already selected)
 * - Revision A register names: MCAN_BTP (offset 0x1C) for nominal timing,
 *   MCAN_FBTP (offset 0x0C) for data phase timing, MCAN_TDCR does not exist.
 * - MCAN_CCCR differs from rev B: bit-field names change; but the task can set
 *   INIT, CCE, FDOE (FD operation enable), BRSE (bit rate switch enable) and
 *   NISO (default frame format override) using the documented rev A mapping.
 *
 * Residual gap explicitly flagged:
 *   The internal field positions within MCAN_FBTP on revision A are not
 *   enumerated in the bound claims.  The claims state that MCAN_FBTP and
 *   MCAN_DBTP do NOT share the same bit fields.  THEREFORE this implementation
 *   MAKES AN EXPLICIT ASSUMPTION: we assume the MCAN_FBTP layout is identical
 *   to the MCAN_DBTP layout documented for rev B, because no alternative layout
 *   is provided and the errata text only mentions a name difference for
 *   MCAN_BTP / MCAN_NBTP.  This assumption is flagged in the register packing
 *   comments below.
 *
 * Transmitter delay compensation: enabled in MCAN_FBTP.TDC (assumed bit 23),
 * offset programmed in MCAN_FBTP.TDCO (assumed same field as MCAN_TDCR.TDCO,
 * i.e. 7-bit field).  A nonzero offset appropriate for 2 Mbit/s data phase is
 * used, respecting the <=127 core clock period bound.
 */

/* ---- Base and offsets (from bound claims) ---- */
#define MCAN0_BASE        0x40030000u

#define MCAN_CCCR_OFFSET  0x00u
#define MCAN_FBTP_OFFSET  0x0Cu   /* rev A data-phase timing register */
#define MCAN_BTP_OFFSET   0x1Cu   /* rev A nominal timing register */

/* ---- Helper macro to form MMIO pointers ---- */
#define REG32(addr)       (*(volatile unsigned int *)(addr))

/* ---- MCAN_CCCR bits (rev A mapping from bound claims) ----
 * CCE:   bit  1
 * INIT:  bit  0
 * FDOE:  FD operation enable; rev A: FDOE is named CME[0] (see bound claim)
 * BRSE:  bit rate switch enable; rev A: BRSE is named CME[1]
 * NISO:  non-ISO frame format override; rev A: bit 15 (based on errata p18)
 * The bound claims say NISO is missing from datasheet but must be set to 1.
 * We assume NISO is at bit 15 of CCCR (a common position in M_CAN IP).
 */
#define CCCR_INIT    (1u << 0)
#define CCCR_CCE     (1u << 1)
#define CCCR_CME0    (1u << 8)   /* rev A FDOE (CME[0]) */
#define CCCR_CME1    (1u << 9)   /* rev A BRSE (CME[1]) */
#define CCCR_NISO    (1u << 15)  /* assumed bit position, flagged */

/* ---- Nominal timing computation for 500 kbit/s with 40 MHz clock ----
 * Norm: tq = (NBRP + 1) * t_core, bit = (NTSEG1 + NTSEG2 + 3) * tq
 * Target 500 kbit/s -> bit time = 2 us, t_core = 25 ns
 * Choose NBRP = 19 -> tq = 20 * 25 ns = 500 ns
 * Then 4 tq = 2 us -> NTSEG1 + NTSEG2 + 3 = 4 -> NTSEG1 + NTSEG2 = 1
 * Split: NTSEG1 = 0, NTSEG2 = 1
 * NSJW = 0 (no explicit requirement, keep small)
 */
#define NOM_NBRP    19u
#define NOM_NTSEG1  0u
#define NOM_NTSEG2  1u
#define NOM_NSJW    0u

/* ---- Data phase timing computation for 2 Mbit/s with 40 MHz clock ----
 * tq = (DBRP + 1) * 25 ns
 * Target 2 Mbit/s -> bit time = 500 ns -> need (DTSEG1 + DTSEG2 + 3) * tq = 500 ns
 * Choose DBRP = 3 -> tq = 4 * 25 ns = 100 ns
 * Then 5 tq = 500 ns -> DTSEG1 + DTSEG2 + 3 = 5 -> DTSEG1 + DTSEG2 = 2
 * Split: DTSEG1 = 1, DTSEG2 = 1
 * DSJW = 0
 */
#define DATA_DBRP    3u
#define DATA_DTSEG1  1u
#define DATA_DTSEG2  1u
#define DATA_DSJW    0u

/* ---- Transmitter delay compensation offset ----
 * Must be nonzero, and sum of measured delay + TDCO <= 127.  No measured value
 * is given; choose TDCO = 10 core clock periods (250 ns) as a plausible small
 * offset for 2 Mbit/s.  This is an explicit assumption.
 */
#define DATA_TDCO    10u   /* explicit assumption: nonzero, <=127 */

/* ---- Register packing macros (using rev B fields for MCAN_FBTP as discussed) ----
 * MCAN_BTP (offset 0x1C): same layout as MCAN_NBTP.
 *   Fields: NSJW[6:0]@31:25, NBRP[8:0]@24:16, NTSEG1[7:0]@15:8, NTSEG2[6:0]@6:0
 * MCAN_FBTP (offset 0x0C): ASSUMED to have the same layout as MCAN_DBTP.
 *   Fields: TDC@23, DBRP[4:0]@20:16, DTSEG1[4:0]@12:8, DTSEG2[3:0]@7:4, DSJW[2:0]@2:0
 *   + ASSUMED TDCO[6:0]@14:8 (the same position as in MCAN_TDCR). FLAGGED.
 */
#define BTP_PACK(nsjw, nbrp, ntseg1, ntseg2) \
    (((unsigned int)(nsjw)   & 0x7Fu)  << 25) | \
    (((unsigned int)(nbrp)   & 0x1FFu) << 16) | \
    (((unsigned int)(ntseg1) & 0xFFu)  << 8)  | \
    (((unsigned int)(ntseg2) & 0x7Fu)  << 0)

/* Assumed FBTP packing (TDC + DBRP + TDCO + DTSEG1 + DTSEG2 + DSJW) */
#define FBTP_PACK(tdc, dbrp, tdco, dtseg1, dtseg2, dsjw) \
    (((unsigned int)(tdc)    & 1u)     << 23) | \
    (((unsigned int)(dbrp)   & 0x1Fu)  << 16) | \
    (((unsigned int)(tdco)   & 0x7Fu)  << 8)  | \
    (((unsigned int)(dtseg1) & 0x1Fu)  << 8)  | \
    (((unsigned int)(dtseg2) & 0xFu)   << 4)  | \
    (((unsigned int)(dsjw)   & 0x7u)   << 0)

/* Wait loop small helper */
static void tiny_delay(volatile unsigned int cnt) {
    while (cnt--) {
        asm volatile ("nop");
    }
}

void mcu_task(void) {
    volatile unsigned int * const cccr  = (volatile unsigned int *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile unsigned int * const btp   = (volatile unsigned int *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile unsigned int * const fbtp  = (volatile unsigned int *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    /* 1. Enter initialization mode with configuration changed enabled */
    *cccr = CCCR_INIT | CCCR_CCE;
    tiny_delay(10);  /* allow hardware to settle */

    /* 2. Program nominal bit timing for 500 kbit/s (MCAN_BTP) */
    *btp = BTP_PACK(NOM_NSJW, NOM_NBRP, NOM_NTSEG1, NOM_NTSEG2);

    /* 3. Program data phase bit timing for 2 Mbit/s + TDCO (MCAN_FBTP)
     *    ASSUMPTION: FBTP has same field positions as MCAN_DBTP, with TDCO
     *    in the same 14:8 slot as MCAN_TDCR.  Explicitly flagged.
     */
    *fbtp = FBTP_PACK(1u /* TDC */, DATA_DBRP, DATA_TDCO,
                      DATA_DTSEG1, DATA_DTSEG2, DATA_DSJW);

    /* 4. Enable CAN-FD features and set NISO, then leave config mode.
     *    rev A bits:
     *      CME[0] = FDOE  (FD operation enable)
     *      CME[1] = BRSE  (bit rate switch enable)
     *      NISO   = 1     (override default frame format)
     *    Keep INIT cleared to leave normal operation (CCE auto-clears).
     */
    *cccr = CCCR_CME0 | CCCR_CME1 | CCCR_NISO;
    /* MCAN is now configured for normal operation */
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
