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
 * Assumptions flagged per CARAMEL coverage gap:
 *
 * 1. Revision-A MCAN_FBTP field positions are not specified in the data sheet
 *    or errata. The implementation below assumes the following layout,
 *    inferred from the MCAN_DBTP layout on p1462 and the errata note that
 *    TDCO sits inside MCAN_FBTP (p20):
 *        Bit 23             : TDC   (Transmitter Delay Compensation Enable)
 *        Bits 20:16         : DBRP  (Data Bit Rate Prescaler)
 *        Bits 12:8          : DTSEG1 (Data Time Segment 1)
 *        Bits 7:4           : DTSEG2 (Data Time Segment 2)
 *        Bits 2:0           : DSJW  (Data (Re)Synchronization Jump Width)
 *    The 7-bit TDCO field (p1478) is placed at bits 30:24 (below the
 *    NSJW/DBRP area) – this is a REVISION-A GUESS and must be validated
 *    against silicon.
 *
 * 2. The concrete 40 MHz timing tuples are computed (not corpus-grounded)
 *    from the arithmetic on p1462/p1468:
 *       - CAN core clock assumed to be the 40 MHz peripheral clock.
 *       - 500 kbit/s nominal: 40M/(500k) = 80 tq/bit.
 *         Choose NBRP=3 => tq = 40 ns * (3+1) = 160 ns => 80 tq => 500k.
 *         Then NTSEG1=59, NTSEG2=18, NSJW=7 (59+18+3=80).
 *       - 2 Mbit/s data: 40M/2M = 20 tq/bit.
 *         Choose DBRP=1 => tq = 40 ns * (1+1) = 80 ns => 20 tq => 2M.
 *         Then DTSEG1=12, DTSEG2=5, DSJW=2 (12+5+3=20).
 *       - TDCO chosen as 8 CAN core clock periods (<= 127, p1431).
 * -------------------------------------------------------------------------- */

/* Base address (p51) */
#define MCAN0_BASE     0x40030000u

/* Register offsets (p1462, p1468, p20 – NBTP becomes BTP, DBTP becomes FBTP) */
#define MCAN_CCCR_OFF  0x00u
#define MCAN_BTP_OFF   0x1Cu   /* Nominal bit timing (errata name: MCAN_BTP) */
#define MCAN_FBTP_OFF  0x0Cu   /* Data-phase bit timing (errata name: MCAN_FBTP) */

/* MCAN_CCCR bit definitions (p18, p1428) */
#define CCCR_INIT     (1u << 0)
#define CCCR_CCE      (1u << 1)
/* On revision A CME[1:0] replace BRSE/FDOE (p18).  We need FDOE (bit 8)
   and BRSE (bit 9) functionality for CAN-FD.  According to the errata
   these bits are named CME[1:0] and are at positions 9:8.  We use them
   as the enable bits following the errata description. */
#define CCCR_FDOE     (1u << 8)   /* FDOE / CME[0] */
#define CCCR_BRSE     (1u << 9)   /* BRSE / CME[1] */
#define CCCR_NISO     (1u << 15)  /* Non-ISO mode (p18 errata) */

/* Nominal Bit Timing (MCAN_BTP / MCAN_NBTP) fields (p1468) */
#define BTP_NSJW_Pos   25
#define BTP_NSJW_Msk   (0x7Fu << BTP_NSJW_Pos)
#define BTP_NBRP_Pos   16
#define BTP_NBRP_Msk   (0x1FFu << BTP_NBRP_Pos)
#define BTP_NTSEG1_Pos 8
#define BTP_NTSEG1_Msk (0xFFu << BTP_NTSEG1_Pos)
#define BTP_NTSEG2_Pos 0
#define BTP_NTSEG2_Msk (0x7Fu << BTP_NTSEG2_Pos)

/* Data Bit Timing (MCAN_FBTP) – assumed layout (see flag above) */
#define FBTP_TDC       (1u << 23)
#define FBTP_DBRP_Pos  16
#define FBTP_DBRP_Msk  (0x1Fu << FBTP_DBRP_Pos)
#define FBTP_DTSEG1_Pos 8
#define FBTP_DTSEG1_Msk (0x1Fu << FBTP_DTSEG1_Pos)
#define FBTP_DTSEG2_Pos 4
#define FBTP_DTSEG2_Msk (0x0Fu << FBTP_DTSEG2_Pos)
#define FBTP_DSJW_Pos   0
#define FBTP_DSJW_Msk   (0x7u << FBTP_DSJW_Pos)

/* Transmitter Delay Compensation Offset – placed at bits 30:24 inside MCAN_FBTP
   (REVISION-A GUESS – see flag above).  TDCO is a 7-bit value (p1478). */
#define FBTP_TDCO_Pos   24
#define FBTP_TDCO_Msk   (0x7Fu << FBTP_TDCO_Pos)

/* Helper: volatile 32-bit MMIO write */
#define MMIO32(addr)    (*(volatile uint32_t *)(uintptr_t)(addr))

/* ----------------------------------------------------------------
 * mcu_task – configure MCAN0 for CAN-FD, normal operation.
 * Pre-condition: 40 MHz peripheral clock already selected.
 * ---------------------------------------------------------------- */
void mcu_task(void)
{
    uint32_t cccr_val;
    uint32_t btp_val;
    uint32_t fbtp_val;

    /* ---- Step 1: Enter initialisation mode with CCE (p1428) ---- */
    cccr_val = CCCR_INIT | CCCR_CCE;
    /* Enable NISO per errata (p18) */
    cccr_val |= CCCR_NISO;
    MMIO32(MCAN0_BASE + MCAN_CCCR_OFF) = cccr_val;

    /* ---- Step 2: Wait for INIT set (no timeout in freestanding code) ---- */
    while ((MMIO32(MCAN0_BASE + MCAN_CCCR_OFF) & CCCR_INIT) == 0u) {}

    /* ---- Step 3: Configure CAN-FD enables while INIT+CCE = 1 (p1428) ---- */
    cccr_val |= (CCCR_FDOE | CCCR_BRSE);
    MMIO32(MCAN0_BASE + MCAN_CCCR_OFF) = cccr_val;

    /* ---- Step 4: Program nominal bit timing for 500 kbit/s ---- */
    /* Computed values (see flag above):
       NBRP = 3, NTSEG1 = 59, NTSEG2 = 18, NSJW = 7 */
    btp_val = ((uint32_t)7u  << BTP_NSJW_Pos)
            | ((uint32_t)3u  << BTP_NBRP_Pos)
            | ((uint32_t)59u << BTP_NTSEG1_Pos)
            | ((uint32_t)18u << BTP_NTSEG2_Pos);
    MMIO32(MCAN0_BASE + MCAN_BTP_OFF) = btp_val;

    /* ---- Step 5: Program data bit timing for 2 Mbit/s plus TDCO ---- */
    /* Computed values (see flag above):
       DBRP = 1, DTSEG1 = 12, DTSEG2 = 5, DSJW = 2, TDCO = 8 */
    fbtp_val = FBTP_TDC                                          /* TDC enable */
             | ((uint32_t)1u  << FBTP_DBRP_Pos)                  /* DBRP */
             | ((uint32_t)12u << FBTP_DTSEG1_Pos)                /* DTSEG1 */
             | ((uint32_t)5u  << FBTP_DTSEG2_Pos)                /* DTSEG2 */
             | ((uint32_t)2u  << FBTP_DSJW_Pos)                  /* DSJW */
             | ((uint32_t)8u  << FBTP_TDCO_Pos);                 /* TDCO */
    MMIO32(MCAN0_BASE + MCAN_FBTP_OFF) = fbtp_val;

    /* ---- Step 6: Leave initialisation, enter normal operation (p1428) ---- */
    /* CCE is automatically cleared when INIT is cleared. */
    cccr_val &= ~CCCR_INIT;
    MMIO32(MCAN0_BASE + MCAN_CCCR_OFF) = cccr_val;

    /* ---- Done: MCAN0 configured for CAN-FD normal operation. ---- */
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
