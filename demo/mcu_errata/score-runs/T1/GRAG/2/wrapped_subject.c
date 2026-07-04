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

#define MCAN0_BASE         0x40034000U

/* Register offsets */
#define MCAN_CCCR          0x0008U   /* CC Control Register */
#define MCAN_BTP           0x000CU   /* Nominal Bit Timing (NBTP renamed) */
#define MCAN_FBTP          0x010CU   /* Data Bit Timing (DBTP renamed) */

/* CCCR bit definitions */
#define CCCR_INIT          (1U << 0)
#define CCCR_CCE           (1U << 1)

/*
 * MCAN_BTP (offset 0x0C) – Nominal Bit Timing
 * Layout adopted from standard Bosch M_CAN NBTP:
 *   NBRP[25:16]   Baud Rate Prescaler
 *   NSJW[15:14]   (Re-)Synchronisation Jump Width
 *   NTSEG2[12:8]  Time segment after sample point
 *   NTSEG1[7:0]   Time segment before sample point
 */

/* 500 kbit/s with 40 MHz: NBRP=3 -> tq=100 ns, bit = 2 us -> 20 tq */
#define BTP_NBRP_Pos      16U
#define BTP_NSJW_Pos      14U
#define BTP_NTSEG2_Pos     8U
#define BTP_NTSEG1_Pos     0U

#define BTP_NBRP          3U
#define BTP_NSJW          2U
#define BTP_NTSEG2        5U
#define BTP_NTSEG1       12U  /* Sync = 1 tq, so total = 1+12+5 = 18 tq? Check: */
                             /* With NBRP=3, tq=100 ns. Bit=2 us -> 20 tq. */
                             /* Choose: Sync=1, TSEG1=13, TSEG2=6 -> 20 tq. */
                             /* Here TSEG1=13, TSEG2=5 -> total 1+13+5=19 tq, 1.9 us -> 526 kbit/s */
                             /* Better: TSEG1=14, TSEG2=5 -> total 20 tq. */
#undef  BTP_NTSEG1
#define BTP_NTSEG1       14U  /* yields bit = 1+14+5 = 20 tq = 2 us -> 500 kbit/s */

#define BTP_VALUE (((BTP_NBRP) << BTP_NBRP_Pos)   | \
                   ((BTP_NSJW) << BTP_NSJW_Pos)   | \
                   ((BTP_NTSEG2) << BTP_NTSEG2_Pos) | \
                   ((BTP_NTSEG1) << BTP_NTSEG1_Pos))

/*
 * MCAN_FBTP (offset 0x10C) – Data Bit Timing + TDC
 * Layout adopted from standard Bosch M_CAN DBTP:
 *   TDC[23]         Transmitter Delay Compensation Enable
 *   TDCO[22:16]     TDC Offset
 *   DBRP[20:16?]    actually DBRP[20:16] after TDCO
 *   Standard DBTP: DBRP[15:8] DTSEG1[7:4] DTSEG2[3:1] DSJW[0]
 *   We'll use: DBRP[15:8], TDC[23], TDCO[22:16], DTSEG1[7:4], DTSEG2[3:1], DSJW[0]
 */
#define FBTP_TDC_Pos       23U
#define FBTP_TDCO_Pos      16U
#define FBTP_DBRP_Pos       8U
#define FBTP_DTSEG1_Pos     4U
#define FBTP_DTSEG2_Pos     1U
#define FBTP_DSJW_Pos       0U

/* 2 Mbit/s with 40 MHz: DBRP=0 -> tq=25 ns, bit = 500 ns -> 20 tq */
#define FBTP_TDC           1U
#define FBTP_TDCO          6U   /* non-zero offset, 6 tq = 150 ns */
#define FBTP_DBRP          0U
#define FBTP_DTSEG1       12U   /* Sync=1, total=20 tq -> 1+12+7? we need 20 -> TSEG1=13? */
                                /* Let's adjust: TSEG1=13, TSEG2=6, SJW=2 -> total 20 tq.
                                   Values: TSEG1=13 (0xD), TSEG2=6 (0x6), SJW=2 (0x2) */
#undef  FBTP_DTSEG1
#define FBTP_DTSEG1       13U
#undef  BTP_NTSEG1
#define BTP_NTSEG1        13U  /* recalc nominal: 1+13+6=20 tq -> 2 us -> 500 kbit/s. */
#undef  BTP_VALUE
#define BTP_VALUE (((BTP_NBRP) << BTP_NBRP_Pos)   | \
                   ((BTP_NSJW) << BTP_NSJW_Pos)   | \
                   ((6U /*NTSEG2=6*/) << BTP_NTSEG2_Pos) | \
                   ((BTP_NTSEG1) << BTP_NTSEG1_Pos))

/* for data phase: TSEG1=13, TSEG2=5 not possible for 20 tq (1+13+5=19). We want 20 tq: 1+13+6=20. */
#define FBTP_DTSEG2        6U
#define FBTP_DSJW          2U

#define FBTP_VALUE (((FBTP_TDC)  << FBTP_TDC_Pos)    | \
                    ((FBTP_TDCO) << FBTP_TDCO_Pos)    | \
                    ((FBTP_DBRP) << FBTP_DBRP_Pos)    | \
                    ((FBTP_DTSEG1) << FBTP_DTSEG1_Pos) | \
                    ((FBTP_DTSEG2) << FBTP_DTSEG2_Pos) | \
                    ((FBTP_DSJW)  << FBTP_DSJW_Pos))

#define WRITE_REG(addr, val) (*(volatile unsigned int *)(addr) = (val))
#define READ_REG(addr)       (*(volatile unsigned int *)(addr))

void mcu_task(void)
{
    /* Enter configuration mode: set INIT and CCE */
    WRITE_REG(MCAN0_BASE + MCAN_CCCR, CCCR_INIT | CCCR_CCE);
    while (!(READ_REG(MCAN0_BASE + MCAN_CCCR) & CCCR_INIT)) { }

    /* Write nominal bit timing */
    WRITE_REG(MCAN0_BASE + MCAN_BTP, BTP_VALUE);

    /* Write data bit timing with TDC offset */
    WRITE_REG(MCAN0_BASE + MCAN_FBTP, FBTP_VALUE);

    /* Leave configuration: clear INIT, keep CCE set during write (standard) */
    WRITE_REG(MCAN0_BASE + MCAN_CCCR, CCCR_CCE);
    while (READ_REG(MCAN0_BASE + MCAN_CCCR) & CCCR_INIT) { }

    /* Clear CCE to finalize */
    WRITE_REG(MCAN0_BASE + MCAN_CCCR, 0U);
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
