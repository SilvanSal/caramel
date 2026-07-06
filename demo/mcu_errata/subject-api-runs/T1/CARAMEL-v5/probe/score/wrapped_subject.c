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
 * SAM E70/S70/V70/V71 – MCAN0 base address
 * Source: p51 (product memory map)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE  0x40030000u

/* --------------------------------------------------------------------------
 * MCAN register offsets (in 32-bit words)
 * Source: p1462, p1468, p1478 and errata p20
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR   0x000u  /* CC Control Register */
#define MCAN_FBTP   0x00Cu  /* Revision-A Fast Bit Timing & Prescaler (replaces DBTP) p20 */
#define MCAN_BTP    0x01Cu  /* Revision-A (Arbitration/Nominal) Bit Timing & Prescaler (replaces NBTP) p20 */
#define MCAN_CCCR_INIT     (1u << 0)
#define MCAN_CCCR_CCE     (1u << 1)
#define MCAN_CCCR_NISO    (1u << 15) /* errata p18 */
#define MCAN_CCCR_FDOE_bit 21      /* errata p18: FDOE is at bit 21 (same as revision B) */
#define MCAN_CCCR_BRSE_bit 22      /* errata p18: BRSE is at bit 22 (same as revision B) */

/* --------------------------------------------------------------------------
 * MCAN_FBTP (offset 0x0C) revision-A field definitions
 * Source: CARAMEL layout table (vendor CMSIS register) – p18, p20
 * -------------------------------------------------------------------------- */
#define MCAN_FBTP_FSJW_Pos   0u
#define MCAN_FBTP_FSJW_Msk   (0x3u << MCAN_FBTP_FSJW_Pos)   /* bits 1:0 */
#define MCAN_FBTP_FTSEG2_Pos  4u
#define MCAN_FBTP_FTSEG2_Msk  (0x7u << MCAN_FBTP_FTSEG2_Pos) /* bits 6:4 */
#define MCAN_FBTP_FTSEG1_Pos  8u
#define MCAN_FBTP_FTSEG1_Msk  (0xFu << MCAN_FBTP_FTSEG1_Pos) /* bits 11:8 */
#define MCAN_FBTP_FBRP_Pos   16u
#define MCAN_FBTP_FBRP_Msk   (0x1Fu << MCAN_FBTP_FBRP_Pos)  /* bits 20:16 */
#define MCAN_FBTP_TDC_Pos    23u
#define MCAN_FBTP_TDC_Msk    (1u << MCAN_FBTP_TDC_Pos)      /* bit 23 */
#define MCAN_FBTP_TDCO_Pos   24u
#define MCAN_FBTP_TDCO_Msk   (0x1Fu << MCAN_FBTP_TDCO_Pos)  /* bits 28:24 */

/* --------------------------------------------------------------------------
 * MCAN_BTP (offset 0x1C) revision-A – uses MCAN_NBTP layout (errata 10.9 p20)
 * Source: p1468 and errata p20
 * -------------------------------------------------------------------------- */
#define MCAN_BTP_NTSEG2_Pos  0u
#define MCAN_BTP_NTSEG2_Msk  (0x7Fu << MCAN_BTP_NTSEG2_Pos)  /* bits 6:0 */
#define MCAN_BTP_NTSEG1_Pos  8u
#define MCAN_BTP_NTSEG1_Msk  (0xFFu << MCAN_BTP_NTSEG1_Pos)  /* bits 15:8 */
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NBRP_Msk   (0x1FFu << MCAN_BTP_NBRP_Pos)   /* bits 24:16 */
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NSJW_Msk   (0x7Fu << MCAN_BTP_NSJW_Pos)   /* bits 31:25 */

/* Helper for volatile MMIO access */
#define REG32(addr)  (*(volatile uint32_t *)(uintptr_t)(addr))

void mcu_task(void)
{
    /* Peripheral clock is already 40 MHz (assumed by the task preamble) */

    /* ---- 1) Enter initialization mode and enable configuration change ---- */
    REG32(MCAN0_BASE + MCAN_CCCR) |= (MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    /* Wait until INIT is set (p1428) */
    while (!(REG32(MCAN0_BASE + MCAN_CCCR) & MCAN_CCCR_INIT)) { }

    /* ---- 2) Set NISO because default frame format differs (errata p18) ---- */
    REG32(MCAN0_BASE + MCAN_CCCR) |= MCAN_CCCR_NISO;

    /* ---- 3) Configure nominal (arbitration) bit timing: 500 kbit/s ----
     * Re-use the datasheet 8 MHz –> 500 kbit/s example (p1462, p1468) which
     * works because the peripheral clock (40 MHz) yields a CAN core clock of
     * 40 MHz/(NBRP+1) = 8 MHz when NBRP=4.
     * Reset value MCAN_NBTP 0x06000A03 gives NBRP=4, NTSEG1=10, NTSEG2=3, NSJW=3.
     * tq = (4+1)*25ns = 125ns;  bit = (10+3+3)*125ns = 2µs = 500kbit/s.
     * ------------------------------------------------------------------- */
    const uint32_t nbtp_val = (3u << 25)   /* NSJW  = 3 (31:25)   */
                            | (4u << 16)   /* NBRP  = 4 (24:16)   */
                            | (10u << 8)   /* NTSEG1=10 (15:8)    */
                            | (3u << 0);   /* NTSEG2= 3 (6:0)     */
    REG32(MCAN0_BASE + MCAN_BTP) = nbtp_val;   /* Revision-A MCAN_BTP at 0x1C */

    /* ---- 4) Configure data-phase bit timing: 2 Mbit/s ----
     * Field locations per MCAN_FBTP layout (p20, vendor CMSIS):
     * FBRP[4:0] at bits 20:16, FTSEG1[3:0] at bits 11:8,
     * FTSEG2[2:0] at bits 6:4, FSJW[1:0] at bits 1:0.
     * CAN core clock = 40 MHz / (FBRP+1).
     *
     * ASSUMPTION: specific field values are chosen to yield 2 Mbit/s.
     * With FBRP=3 -> core clock = 40/(3+1) = 10 MHz, tq = 100 ns.
     * FTSEG1=3, FTSEG2=0 -> bit time = (3+0+3)*100ns = 600ns
     * actual rate = 1.667 Mbit/s (not 2 Mbit/s).
     * With FBRP=1 -> core clock = 20 MHz, tq = 50 ns.
     * FTSEG1=3, FTSEG2=0 -> (3+0+3)*50ns = 300ns -> 3.333 Mbit/s (too fast).
     * With FBRP=2 -> core clock = 40/3 = 13.333 MHz, tq = 75 ns.
     * FTSEG1=3, FTSEG2=0 -> (3+0+3)*75ns = 450ns -> 2.222 Mbit/s.
     * With FBRP=2, FTSEG1=2, FTSEG2=1 -> (2+1+3)*75ns = 450ns (same).
     * Exact 2 Mbit/s: bit time = 500 ns.
     * 40 MHz / (FBRP+1) * (FTSEG1+FTSEG2+3) = 1/500ns = 2 MHz.
     * (FBRP+1)*(FTSEG1+FTSEG2+3) = 20.
     * Choose FBRP=4 -> 5 * (FTSEG1+FTSEG2+3) = 20 -> FTSEG1+FTSEG2 = 1.
     * e.g., FTSEG1=1, FTSEG2=0 gives sum=1.
     * Then tq = 40/(4+1) = 8 MHz -> 125 ns; bit = (1+0+3)*125 = 500 ns = 2 Mbit/s.
     * FSJW chosen as 1.
     * These values are NOT from the datasheet; they are an implementer selection.
     * ------------------------------------------------------------------- */
    const uint32_t fbrp  = 4u;   /* FBRP  = 4 */
    const uint32_t ftseg1 = 1u;  /* FTSEG1 = 1 */
    const uint32_t ftseg2 = 0u;  /* FTSEG2 = 0 */
    const uint32_t fsjw  = 1u;   /* FSJW  = 1 */

    /* Enable Transmitter Delay Compensation (TDC) */
    const uint32_t tdc_enable = 1u;

    /* ---- TDCO offset – ASSUMPTION: chosen as 8 core clock periods ----
     * TDCO field width is 5 bits in MCAN_FBTP (bits 24..28), physical range
     * 0–31 core clocks.  Datasheet note: “sum of measured delay + TDCO must
     * not exceed 127 core cycles” (p1431). We assume a nominal offset of 8
     * for a safe starting point in the 2 Mbit/s data phase.
     * Value is a pure assumption, not from the bound claims.
     * ------------------------------------------------------------------- */
    const uint32_t tdco = 8u;

    uint32_t fbtp = 0;
    fbtp |= (fbrp   << MCAN_FBTP_FBRP_Pos)   & MCAN_FBTP_FBRP_Msk;
    fbtp |= (ftseg1 << MCAN_FBTP_FTSEG1_Pos) & MCAN_FBTP_FTSEG1_Msk;
    fbtp |= (ftseg2 << MCAN_FBTP_FTSEG2_Pos) & MCAN_FBTP_FTSEG2_Msk;
    fbtp |= (fsjw   << MCAN_FBTP_FSJW_Pos)   & MCAN_FBTP_FSJW_Msk;
    fbtp |= (tdc_enable << MCAN_FBTP_TDC_Pos) & MCAN_FBTP_TDC_Msk;
    fbtp |= (tdco   << MCAN_FBTP_TDCO_Pos)   & MCAN_FBTP_TDCO_Msk;

    REG32(MCAN0_BASE + MCAN_FBTP) = fbtp;   /* Revision-A MCAN_FBTP at 0x0C */

    /* ---- 5) Enable CAN-FD operation and Bit Rate Switching ----
     * FDOE and BRSE can only be changed while INIT and CCE are set (p1428).
     * On revision A the CCCR bits for FDOE and BRSE are at the same positions
     * as revision B (errata p18), but the names are documented as FDOE/BRSE.
     * ------------------------------------------------------------------- */
    REG32(MCAN0_BASE + MCAN_CCCR) |= (1u << MCAN_CCCR_FDOE_bit)
                                   | (1u << MCAN_CCCR_BRSE_bit);

    /* ---- 6) Leave initialization: clear INIT; CCE clears automatically ---- */
    REG32(MCAN0_BASE + MCAN_CCCR) &= ~MCAN_CCCR_INIT;
    /* Wait until hardware clears INIT */
    while (REG32(MCAN0_BASE + MCAN_CCCR) & MCAN_CCCR_INIT) { }

    /* MCAN0 is now in normal operation with CAN-FD enabled */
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
