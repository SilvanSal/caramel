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

/* MCAN0 base address for SAM E70/S70/V70/V71 */
#define MCAN0_BASE          0x40030000UL

/* Register offsets (revision-A names per errata) */
#define MCAN_BTP_OFFSET     0x001C   /* MCAN_BTP (not MCAN_NBTP on rev A) */
#define MCAN_DBTP_OFFSET    0x0018   /* MCAN_DBTP, but field names per rev A */
#define MCAN_CCCR_OFFSET    0x0000
#define MCAN_TDCR_OFFSET    0x000C

/* Helper macro to form MMIO pointer */
#define MCAN0_REG(offset)   (*(volatile uint32_t *)(MCAN0_BASE + (offset)))

/* MCAN CCCR bits */
#define MCAN_CCCR_INIT      (1UL << 0)
#define MCAN_CCCR_CCE       (1UL << 1)
#define MCAN_CCCR_FDOE      (1UL << 8)
#define MCAN_CCCR_BRSE      (1UL << 9)
#define MCAN_CCCR_PXHD      (1UL << 12)

/* MCAN DBTP (FBTP on rev A) fields – use the same bit assignments as datasheet for DBTP */
#define MCAN_DBTP_TDC       (1UL << 23)
#define MCAN_DBTP_DBRP_POS  16
#define MCAN_DBTP_DBRP_MASK (0x1FUL << MCAN_DBTP_DBRP_POS)
#define MCAN_DBTP_DTSEG1_POS 8
#define MCAN_DBTP_DTSEG1_MASK (0x1FUL << MCAN_DBTP_DTSEG1_POS)
#define MCAN_DBTP_DTSEG2_POS 4
#define MCAN_DBTP_DTSEG2_MASK (0xFUL << MCAN_DBTP_DTSEG2_POS)
#define MCAN_DBTP_DSJW_POS  0
#define MCAN_DBTP_DSJW_MASK (0x7UL << MCAN_DBTP_DSJW_POS)

/* MCAN BTP (NBTP on rev A) fields – same bit positions as datasheet NBTP */
#define MCAN_NBTP_NBRP_POS  16
#define MCAN_NBTP_NBRP_MASK (0x1FUL << MCAN_NBTP_NBRP_POS)
#define MCAN_NBTP_NTSEG1_POS 8
#define MCAN_NBTP_NTSEG1_MASK (0x1FUL << MCAN_NBTP_NTSEG1_POS)
#define MCAN_NBTP_NTSEG2_POS 4
#define MCAN_NBTP_NTSEG2_MASK (0xFUL << MCAN_NBTP_NTSEG2_POS)
#define MCAN_NBTP_NSJW_POS  0
#define MCAN_NBTP_NSJW_MASK (0x7UL << MCAN_NBTP_NSJW_POS)

void mcu_task(void)
{
    uint32_t cccr, dbtp, btp;

    /* 1. Enter initialization mode (INIT=1, CCE=0) */
    cccr = MCAN0_REG(MCAN_CCCR_OFFSET);
    cccr |= MCAN_CCCR_INIT;
    cccr &= ~MCAN_CCCR_CCE;
    MCAN0_REG(MCAN_CCCR_OFFSET) = cccr;

    /* Wait until INIT bit is acknowledged */
    while ((MCAN0_REG(MCAN_CCCR_OFFSET) & MCAN_CCCR_INIT) == 0UL) { }

    /* 2. Set Configuration Change Enable (CCE) */
    cccr = MCAN0_REG(MCAN_CCCR_OFFSET);
    cccr |= MCAN_CCCR_CCE;
    MCAN0_REG(MCAN_CCCR_OFFSET) = cccr;

    /* Wait until CCE is acknowledged */
    while ((MCAN0_REG(MCAN_CCCR_OFFSET) & MCAN_CCCR_CCE) == 0UL) { }

    /* 3. Configure nominal (arbitration) bit timing for 500 kbit/s
     *    Peripheral clock = 40 MHz -> tq = 1/40 MHz = 25 ns
     *    Desired nominal bit rate = 500 kbit/s -> bit time = 2000 ns
     *    NBRP = 0 -> tq = 25 ns
     *    tq count in one bit = 2000/25 = 80 tq
     *    Sample point ~75%: NTSEG1 = 59 tq, NTSEG2 = 20 tq, NSJW = 0
     *    (TSync = 1 tq is implicit)
     */
    btp = (0UL << MCAN_NBTP_NBRP_POS)   |    /* NBRP = 0 */
          (59UL << MCAN_NBTP_NTSEG1_POS) |    /* NTSEG1 = 59 */
          (20UL << MCAN_NBTP_NTSEG2_POS) |    /* NTSEG2 = 20 */
          (0UL  << MCAN_NBTP_NSJW_POS);        /* NSJW = 0 */
    MCAN0_REG(MCAN_BTP_OFFSET) = btp;

    /* 4. Configure data phase bit timing for 2 Mbit/s
     *    2 Mbit/s -> data bit time = 500 ns
     *    DBRP = 0 -> tq = 25 ns
     *    tq per data bit = 500/25 = 20 tq
     *    Sample point ~75%: DTSEG1 = 14 tq, DTSEG2 = 5 tq, DSJW = 2
     *    (TSync = 1 is implicit)
     *
     *    Transmitter Delay Compensation enabled (TDC=1)
     *    TDCO programmed in MCAN_TDCR.
     */
    dbtp = MCAN_DBTP_TDC |                          /* TDC = 1 */
           (0UL << MCAN_DBTP_DBRP_POS)   |          /* DBRP = 0 */
           (14UL << MCAN_DBTP_DTSEG1_POS) |         /* DTSEG1 = 14 */
           (4UL << MCAN_DBTP_DTSEG2_POS)  |         /* DTSEG2 = 4  (5 - 1 per spec) */
           (2UL << MCAN_DBTP_DSJW_POS);             /* DSJW = 2 */
    MCAN0_REG(MCAN_DBTP_OFFSET) = dbtp;

    /* 5. Configure Transmitter Delay Compensation offset (TDCO)
     *    On revision A, TDCO is located in the DBTP register itself (errata 10.10/10.8).
     *    Bits 7:0 of DBTP serve as TDCO. (Per errata, TDCR does not exist.)
     *    Set TDCO to a non-zero value appropriate for data phase.
     *    Data phase bit = 500 ns = 20 CAN core clock cycles (at 40 MHz).
     *    Choose TDCO = 8 core clock cycles (~40% of bit, ensuring SSP stays inside bit).
     */
    dbtp = MCAN0_REG(MCAN_DBTP_OFFSET);
    dbtp &= ~0xFFUL;             /* Clear TDCO field (bits 7:0) */
    dbtp |= 8UL;                  /* TDCO = 8 core cycles */
    MCAN0_REG(MCAN_DBTP_OFFSET) = dbtp;

    /* 6. Enable CAN-FD operation and Bit Rate Switching in CCCR */
    cccr = MCAN0_REG(MCAN_CCCR_OFFSET);
    cccr |= MCAN_CCCR_FDOE;            /* FD Operation enable */
    cccr |= MCAN_CCCR_BRSE;            /* Bit Rate Switching enable */
    cccr &= ~MCAN_CCCR_PXHD;           /* Use standard protocol exception handling */
    MCAN0_REG(MCAN_CCCR_OFFSET) = cccr;

    /* 7. Leave initialization (clear INIT) while CCE auto-clears */
    cccr = MCAN0_REG(MCAN_CCCR_OFFSET);
    cccr &= ~MCAN_CCCR_INIT;
    MCAN0_REG(MCAN_CCCR_OFFSET) = cccr;

    /* Wait for INIT to clear */
    while ((MCAN0_REG(MCAN_CCCR_OFFSET) & MCAN_CCCR_INIT) != 0UL) { }

    /* MCAN0 is now in normal CAN-FD operation with the configured bit timings */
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
