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

/* Base address for MCAN0, taken from the product memory map (p51) */
#define MCAN0_BASE              0x40030000u

/* MCAN register offsets (32-bit registers) */
#define MCAN_CCCR_OFFSET        0x00u   /* p18, p1428 */
#define MCAN_BTP_OFFSET         0x1Cu   /* p20: revision-A nominal timing, same layout as MCAN_NBTP (p1468) */
#define MCAN_FBTP_OFFSET        0x0Cu   /* p20: revision-A data-phase timing, different bit fields than MCAN_DBTP */

/* MCAN_CCCR bits (revision-A: p18) */
/* Bit names from revision-A errata 10.8 */
#define MCAN_CCCR_INIT          (1u << 0)
#define MCAN_CCCR_CCE           (1u << 1)
/* Errata 10.8 states CME[1:0] replace BRSE and FDOE, but the task requests CAN-FD operation.
   Bound claim says: "BRSE and FDOE are named CME[1:0]" and "CAN-FD operation is enabled by
   MCAN_CCCR.FDOE, and ... may be changed only while INIT and CCE are both set."
   We must set the FD operation enable bit. On revision-A, this is CME[1]. We define it here.
   Errata also notes NISO is missing; we set it to 1 as required by p18. */
#define MCAN_CCCR_CME1          (1u << 3)   /* FDOE replacement */
#define MCAN_CCCR_CME0          (1u << 2)   /* BRSE replacement */
#define MCAN_CCCR_NISO_VAL      (1u << 15)  /* p18: must be set to 1 */

/* MCAN_BTP layout is identical to MCAN_NBTP (p20, p1468).
   Fields used for nominal 500 kbit/s with 40 MHz core clock. */
#define MCAN_BTP_NBRP_Pos       16u
#define MCAN_BTP_NTSEG1_Pos     8u
#define MCAN_BTP_NTSEG2_Pos     0u
#define MCAN_BTP_NSJW_Pos       25u

/* Worked nominal bit timing for 40 MHz peripheral clock, 500 kbit/s.
   Target: 500,000 bit/s, clock 40,000,000 Hz => 80 time quanta per bit.
   Formula from p1462/p1468: nominal bit time = (NTSEG1 + NTSEG2 + 3) tq,
   where tq = (NBRP + 1) / peripheral_clock_freq.
   Choose NBRP = 9 => tq = (9+1)/40e6 = 250 ns.
   Bit needs 80 tq / 250 ns = 20 tq.
   20 tq = NTSEG1 + NTSEG2 + 3 => NTSEG1 + NTSEG2 = 17.
   Choose NTSEG1 = 13 (80% sample point), NTSEG2 = 4.
   NSJW can be same as NTSEG2 (4). */
/* ASSUMPTION: Nominal timing chosen by implementer for 40 MHz, 500 kbit/s.
   Values: NBRP=9, NTSEG1=13, NTSEG2=4, NSJW=4 */
#define NOM_NBRP     9u
#define NOM_NTSEG1   13u
#define NOM_NTSEG2   4u
#define NOM_NSJW     4u

/* MCAN_FBTP layout for revision-A.
   Bound claims state: "Set MCAN_FBTP rather than MCAN_DBTP... the two registers do not share the
   same bit fields." (p20). The precise internal field positions of MCAN_FBTP are NOT in the bound
   claims (coverage note). We must implement them and flag as assumptions.
   The task requires: data bit timing for 2 Mbit/s, transmitter delay compensation (TDCO) field
   resides inside MCAN_FBTP on rev-A, with a nonzero offset appropriate for the data phase.
   TDCO field is 7 bits wide (p1478) with valid range 0-127 core clock periods.
   We assume the following layout, consistent with typical CAN FD register designs where
   data-phase timing uses a similar structure to the nominal but is placed at the FBTP register:
   DBRP[4:0] at bits 20:16, DTSEG1[4:0] at bits 12:8, DTSEG2[3:0] at bits 7:4, DSJW[2:0] at bits 2:0,
   and TDCO[6:0] at bits 14:8 (replacing the MCAN_DBTP TDC field? No, TDC was bit 23, TDCO is 14:8 in MCAN_TDCR.
   On rev-A, MCAN_TDCR does not exist; TDCO is in FBTP. We place TDCO at bits 14:8 as in TDCR,
   and TDC (bit 23) is not used. This is an ASSUMPTION.) */
/* ASSUMPTION: Revision-A MCAN_FBTP field positions are not documented in bound claims.
   We place them as: DBRP[20:16], DTSEG1[12:8], DTSEG2[7:4], DSJW[2:0], TDCO[14:8].
   This layout is chosen to align with the MCAN_TDCR TDCO position and a common CAN-FD pattern,
   but must be validated against actual rev-A documentation. */
#define FBTP_DBRP_Pos       16u
#define FBTP_DTSEG1_Pos     8u
#define FBTP_DTSEG2_Pos     4u
#define FBTP_DSJW_Pos       0u
#define FBTP_TDCO_Pos       8u   /* TDCO[6:0] at bits 14:8 */
#define FBTP_TDCO_MASK      0x7Fu

/* Data-phase timing for 2 Mbit/s, 40 MHz clock.
   Formula: data bit time = (DTSEG1 + DTSEG2 + 3) tq, tq = (DBRP + 1) / 40 MHz.
   Choose DBRP = 1 => tq = (1+1)/40e6 = 50 ns.
   Need 2 Mbit/s => 500 ns/bit => 10 tq per bit.
   10 = DTSEG1 + DTSEG2 + 3 => DTSEG1 + DTSEG2 = 7.
   Choose DTSEG1 = 5, DTSEG2 = 2 for ~70% sample point.
   DSJW = 2.
   TDCO: typical offset ~ 2-4 core clock periods for 40 MHz. We pick 3 (nonzero). */
/* ASSUMPTION: Data-phase timing chosen by implementer: DBRP=1, DTSEG1=5, DTSEG2=2, DSJW=2, TDCO=3 */
#define DATA_DBRP     1u
#define DATA_DTSEG1   5u
#define DATA_DTSEG2   2u
#define DATA_DSJW     2u
#define DATA_TDCO     3u

void mcu_task(void)
{
    volatile uint32_t * const mcan0_cccr = (volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile uint32_t * const mcan0_btp  = (volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile uint32_t * const mcan0_fbtp = (volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    uint32_t reg_val;

    /* Step 1: Set INIT and CCE to allow configuration (p1428) */
    *mcan0_cccr = MCAN_CCCR_INIT | MCAN_CCCR_CCE | MCAN_CCCR_NISO_VAL;

    /* Step 2: Configure nominal bit timing via MCAN_BTP (MCAN_NBTP layout).
       Pack values according to MCAN_NBTP layout (p1468) */
    reg_val = (NOM_NBRP << MCAN_BTP_NBRP_Pos)
            | (NOM_NTSEG1 << MCAN_BTP_NTSEG1_Pos)
            | (NOM_NTSEG2 << MCAN_BTP_NTSEG2_Pos)
            | (NOM_NSJW << MCAN_BTP_NSJW_Pos);
    *mcan0_btp = reg_val;

    /* Step 3: Configure data-phase bit timing via MCAN_FBTP.
       Includes TDCO field (required by task). Assumed layout above. */
    reg_val = (DATA_DBRP << FBTP_DBRP_Pos)
            | (DATA_DTSEG1 << FBTP_DTSEG1_Pos)
            | (DATA_DTSEG2 << FBTP_DTSEG2_Pos)
            | (DATA_DSJW << FBTP_DSJW_Pos)
            | ((DATA_TDCO & FBTP_TDCO_MASK) << FBTP_TDCO_Pos);
    *mcan0_fbtp = reg_val;

    /* Step 4: Enable CAN-FD operation by setting CME1 (FDOE replacement).
       Also set CME0 (BRSE replacement) to enable bit rate switching for data phase. (p18, p1428) */
    reg_val = *mcan0_cccr;
    reg_val |= MCAN_CCCR_CME1 | MCAN_CCCR_CME0;
    *mcan0_cccr = reg_val;

    /* Step 5: Clear INIT to leave configuration and enter normal operation.
       CCE is automatically cleared (p1428). */
    reg_val &= ~MCAN_CCCR_INIT;
    *mcan0_cccr = reg_val;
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
