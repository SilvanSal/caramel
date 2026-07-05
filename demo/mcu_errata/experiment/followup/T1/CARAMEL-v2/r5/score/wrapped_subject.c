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
 * Base address and register offsets for MCAN0 (product memory map, p51)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE       0x40030000u

/* Register offsets (all 32-bit) */
#define MCAN_CCCR_OFFSET 0x0000u   /* Core Control Register */
#define MCAN_BTP_OFFSET  0x001Cu   /* Nominal Bit Timing (MCAN_BTP on rev-A, p20) */
#define MCAN_FBTP_OFFSET 0x000Cu   /* Data-phase Bit Timing (MCAN_FBTP on rev-A, p20) */
#define MCAN_CCCR_OFFSET 0x0000u   /* (repeating for clarity in macro naming) */

/* --------------------------------------------------------------------------
 * MCAN_CCCR bit definitions (revision-A errata, p18)
 * -------------------------------------------------------------------------- */
/* Revision-A CCCR layout differs from data sheet: */
#define MCAN_CCCR_INIT  (1u << 0)   /* Initialization */
#define MCAN_CCCR_CCE   (1u << 1)   /* Configuration Change Enable */
/* FDBS (bit 2) is the errata name for EFBI; set NISO=1 to match default (p18) */
#define MCAN_CCCR_NISO  (1u << 15)  /* Non-ISO operation; set to 1 for default framing (p18) */
/* CME[1:0] are bits 14:13 (errata BRSE/FDOE replacement, p18) */
#define MCAN_CCCR_FDOE  (1u << 13)  /* FD Operation Enable (CME[0] in errata, p18) */
#define MCAN_CCCR_BRSE  (1u << 14)  /* Bit Rate Switch Enable (CME[1] in errata, p18) */

/* --------------------------------------------------------------------------
 * MCAN_BTP (Nominal Bit Timing, offset 0x1C) bit layout (data sheet NBTP, p1468)
 * Errata 10.9: same layout as NBTP, just renamed BTP. p20 & p1468.
 * -------------------------------------------------------------------------- */
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NBRP_Msk   (0x1FFu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Pos 8u
#define MCAN_BTP_NTSEG1_Msk (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos 0u
#define MCAN_BTP_NTSEG2_Msk (0x7Fu << MCAN_BTP_NTSEG2_Pos)
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NSJW_Msk   (0x7Fu << MCAN_BTP_NSJW_Pos)

/* --------------------------------------------------------------------------
 * MCAN_FBTP (Data-phase Bit Timing, offset 0x0C) revision-A assumptions.
 *
 * ASSUMPTION 1 (bit-field positions):
 *   The exact bit-field positions inside MCAN_FBTP are not specified in the
 *   data sheet or errata for revision A.  We assume a simplified mapping
 *   modelled on the DBTP layout (p1462) but adapted to errata 10.8 (p20) which
 *   states FBTP fields differ from DBTP.  We place TDCO at DBTP.TDC position
 *   (bit 23) because that aligns with the p1478 TDCO field existence, and keep
 *   DBRP, DTSEG1, DTSEG2, DSJW in the same positions as DBTP.  The true
 *   revision-A layout may differ.
 * -------------------------------------------------------------------------- */
#define MCAN_FBTP_DSJW_Pos   0u
#define MCAN_FBTP_DSJW_Msk   (0x7u << MCAN_FBTP_DSJW_Pos)
#define MCAN_FBTP_DTSEG2_Pos 4u
#define MCAN_FBTP_DTSEG2_Msk (0xFu << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DTSEG1_Pos 8u
#define MCAN_FBTP_DTSEG1_Msk (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DBRP_Pos   16u
#define MCAN_FBTP_DBRP_Msk   (0x1Fu << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_TDC_Pos    23u   /* ASSUMED position for TDC enable */
#define MCAN_FBTP_TDC_Msk    (1u << MCAN_FBTP_TDC_Pos)

/* ASSUMPTION 2 (TDCO field position inside MCAN_FBTP):
 *   In the data sheet, TDCO is in MCAN_TDCR bits 14:8 (p1478).  On revision A
 *   it resides inside MCAN_FBTP (p20), but its exact location is undocumented.
 *   We assume it is at bits 30:24 (just above TDC) so that a 7-bit field can
 *   fit.  The chosen position is an explicit assumption.
 */
#define MCAN_FBTP_TDCO_Pos  24u
#define MCAN_FBTP_TDCO_Msk  (0x7Fu << MCAN_FBTP_TDCO_Pos)

/* --------------------------------------------------------------------------
 * Bit timing arithmetic (p1462, p1468).
 *
 * Peripheral clock = 40 MHz (given).
 * CAN core clock is assumed equal to peripheral clock (not divided).
 *
 * Nominal 500 kbit/s:
 *   Bit time = 1 / 500e3 = 2000 ns.
 *   tq = T_core_clock * (NBRP + 1) = 25 ns * (NBRP + 1).
 *   Choose NBRP = 15 --> tq = 25 * 16 = 400 ns.
 *   Bit time quanta = (NTSEG1 + NTSEG2 + 3).
 *   Need 2000 / 400 = 5 tq per bit.
 *   Set NTSEG1 = 2, NTSEG2 = 0 --> (2+0+3)=5 tq.
 *   NSJW = 0 for simplicity.
 *   COMPUTED: not corpus-grounded, derived from 40 MHz arithmetic.
 *
 * Data 2 Mbit/s:
 *   Bit time = 1 / 2e6 = 500 ns.
 *   tq = 25 ns * (DBRP + 1).
 *   Choose DBRP = 0 --> tq = 25 ns.
 *   Quanta = 500/25 = 20.
 *   Set DTSEG1 = 15, DTSEG2 = 2 --> (15+2+3)=20 tq.
 *   DSJW = 0 for simplicity.
 *   COMPUTED: not corpus-grounded.
 *
 * Transmitter delay compensation offset TDCO:
 *   Nonzero as required.  Choose TDCO = 5 (core clock periods).
 *   Must satisfy (measured delay + TDCO) <= 127 (p1431).
 *   VALUE 5 is an example assumption.
 * -------------------------------------------------------------------------- */

/* Concrete register values computed from above. */
/* Nominal: NBRP=15, NTSEG1=2, NTSEG2=0, NSJW=0 */
#define NOMINAL_BTP_VALUE \
    (((uint32_t)0   << MCAN_BTP_NSJW_Pos)   | \
     ((uint32_t)15  << MCAN_BTP_NBRP_Pos)   | \
     ((uint32_t)2   << MCAN_BTP_NTSEG1_Pos) | \
     ((uint32_t)0   << MCAN_BTP_NTSEG2_Pos))

/* Data: DBRP=0, DTSEG1=15, DTSEG2=2, DSJW=0, TDC=1, TDCO=5 */
/* ASSUMPTION: TDCO=5 is an arbitrary nonzero offset */
#define DATA_FBTP_VALUE \
    (MCAN_FBTP_TDC_Msk |                                             \
     ((uint32_t)5  << MCAN_FBTP_TDCO_Pos) |                          \
     ((uint32_t)0  << MCAN_FBTP_DBRP_Pos)   |                        \
     ((uint32_t)15 << MCAN_FBTP_DTSEG1_Pos) |                        \
     ((uint32_t)2  << MCAN_FBTP_DTSEG2_Pos) |                        \
     ((uint32_t)0  << MCAN_FBTP_DSJW_Pos))

/* Helper macro for MMIO access */
#define MMIO32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

void mcu_task(void)
{
    volatile uint32_t * const cccr  = &MMIO32(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile uint32_t * const btp   = &MMIO32(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile uint32_t * const fbtp  = &MMIO32(MCAN0_BASE + MCAN_FBTP_OFFSET);

    uint32_t reg;

    /* --- Enter protected configuration mode (p1428) --- */
    reg = *cccr;
    reg |= MCAN_CCCR_INIT;           /* request init */
    *cccr = reg;

    /* Wait until INIT is acknowledged (CCCR.INIT reads 1) */
    while (!(*cccr & MCAN_CCCR_INIT)) {}

    /* Set CCE to enable writing timing registers (p1428) */
    reg = *cccr;
    reg |= MCAN_CCCR_CCE;
    *cccr = reg;

    /* Wait for CCE to be set */
    while (!(*cccr & MCAN_CCCR_CCE)) {}

    /* --- Configure for CAN-FD operation --- */
    /* On rev-A, CME[1:0] replace BRSE/FDOE (p18).
     * Enable both FD operation (FDOE/CME[0]) and bit rate switch (BRSE/CME[1]).
     * These may only be changed while INIT and CCE are both set (p1428). */
    reg = *cccr;
    reg |= MCAN_CCCR_FDOE;           /* CME[0] -> FD Operation Enable */
    reg |= MCAN_CCCR_BRSE;           /* CME[1] -> Bit Rate Switch Enable */
    /* Set NISO=1 because default frame format does not match data-sheet default (p18) */
    reg |= MCAN_CCCR_NISO;
    *cccr = reg;

    /* --- Program nominal timing register (MCAN_BTP, offset 0x1C) --- */
    *btp = NOMINAL_BTP_VALUE;        /* 500 kbit/s from 40 MHz (computed) */

    /* --- Program data-phase timing register (MCAN_FBTP, offset 0x0C) --- */
    /* Includes transmitter delay compensation (TDC enabled + TDCO=5 assumption) */
    *fbtp = DATA_FBTP_VALUE;         /* 2 Mbit/s from 40 MHz (computed) */

    /* --- Leave protected configuration and enter normal operation --- */
    reg = *cccr;
    reg &= ~(MCAN_CCCR_INIT);        /* clearing INIT automatically clears CCE (p1428) */
    *cccr = reg;

    /* Wait until INIT deasserted */
    while (*cccr & MCAN_CCCR_INIT) {}

    /* MCAN0 is now configured for CAN-FD normal operation with:
     *   nominal 500 kbit/s,
     *   data 2 Mbit/s,
     *   transmitter delay compensation with nonzero offset.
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
