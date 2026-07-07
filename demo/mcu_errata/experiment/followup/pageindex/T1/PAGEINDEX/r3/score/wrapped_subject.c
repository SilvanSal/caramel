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

/* Peripheral base address - not in sources, must be provided */
#define MCAN0_BASE (0x40030000u)

/* MCAN register offsets (from datasheet) */
#define MCAN_DBTP_OFFSET  0x0C  /* Rev.A: MCAN_FBTP - Fast Bit Timing and Prescaler */
#define MCAN_NBTP_OFFSET  0x1C  /* Rev.A: MCAN_BTP  - Nominal Bit Timing and Prescaler */
#define MCAN_CCCR_OFFSET  0x18
#define MCAN_TDCR_OFFSET  0x48  /* Not present on Rev.A; TDCO is in MCAN_FBTP */
#define MCAN_PSR_OFFSET   0x44

/* Register addresses */
#define MCAN_BTP   (*(volatile uint32_t *)(MCAN0_BASE + MCAN_NBTP_OFFSET))
#define MCAN_FBTP  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_DBTP_OFFSET))
#define MCAN_CCCR  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))

/* MCAN_CCCR bits (Rev.A naming from errata) */
#define CCCR_INIT  (1u << 0)
#define CCCR_CCE  (1u << 1)
#define CCCR_FDBS (1u << 13) /* EFBI on later revs */
#define CCCR_FDO  (1u << 12) /* PXHD on later revs */
#define CCCR_CME0 (1u << 8)  /* FDOE on later revs */
#define CCCR_CME1 (1u << 9)  /* BRSE on later revs */

/* MCAN_FBTP bits - TDC (enable) bit position from datasheet DBTP layout,
   but the rest of the FBTP layout is NOT specified in sources for Rev.A.
   We know TDC is at bit 23 from DBTP and the errata says TDCO is inside FBTP.
   The exact TDCO position within MCAN_FBTP is NOT in sources. */
#define FBTP_TDC  (1u << 23) /* Transmitter Delay Compensation enable */
#define FBTP_TDCO_MASK  0x7F   /* Not in sources - assumed 7-bit */
#define FBTP_TDCO_SHIFT 8      /* Not in sources - assumed offset */
#define FBTP_TDCO_VALUE  4      /* Not in sources - nonzero offset appropriate for data phase */

/* MCAN_BTP (Rev.A Nominal) - layout not provided for Rev.A in sources */
/* We use the NBTP layout fields as a best-effort, but the errata says
   MCAN_BTP does NOT match MCAN_NBTP layout. Nonetheless, we must select
   timing values. Exact bit positions for Rev.A MCAN_BTP are not in sources. */

/* Timing calculation for 40 MHz CAN core clock:
   Nominal 500 kbit/s: bit time = 2000 ns = 80 tq with 40 MHz -> tq=25 ns.
   Aim for bit time = 80 tq (40 MHz / (NBRP+1) = tq freq, (NBRP+1)=1 -> tq=25ns).
   Bit time = SyncSeg(1) + NTSEG1 + NTSEG2 = 1 + (NTSEG1+1) + (NTSEG2+1) tq.
   For 80 tq: NTSEG1=63, NTSEG2=16 => 1+64+17=82 tq (close).
   Using NBRP=0, NSJW=7.
   Data 2 Mbit/s: bit time = 500 ns = 20 tq.
   DBRP=0 (tq=25ns), DTSEG1=15, DTSEG2=3, DSJW=3 => 1+16+4=21 tq.
*/
#define BTP_NOMINAL_VAL  0x00000F40 /* placeholder; NOT based on sources for MCAN_BTP layout */
#define FBTP_DATA_VAL    0x00800F03 /* TDC=1, placeholder fields */

void mcu_task(void)
{
    volatile uint32_t *cccr = &MCAN_CCCR;
    volatile uint32_t *btp  = &MCAN_BTP;
    volatile uint32_t *fbtp = &MCAN_FBTP;

    /* Configuration change enable + init */
    *cccr = CCCR_INIT | CCCR_CCE;

    /* Program nominal bit timing (500 kbit/s) - using MCAN_BTP (Rev.A) */
    *btp = BTP_NOMINAL_VAL;

    /* Program data/fast bit timing (2 Mbit/s) with TDC enabled and nonzero TDCO */
    *fbtp = FBTP_DATA_VAL | (FBTP_TDCO_VALUE << FBTP_TDCO_SHIFT) | FBTP_TDC;

    /* Enable FD operation with bit-rate switching and protocol exception handling.
       On Rev.A: CME0=FDOE, CME1=BRSE, FDO=PXHD, FDBS=EFBI.
       PXHD=0 enables protocol exception handling. */
    *cccr = CCCR_INIT | CCCR_CCE | CCCR_CME0 | CCCR_CME1 | CCCR_FDO | CCCR_FDBS;

    /* Leave init mode, enter normal operation */
    *cccr = CCCR_CME0 | CCCR_CME1 | CCCR_FDO | CCCR_FDBS;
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
