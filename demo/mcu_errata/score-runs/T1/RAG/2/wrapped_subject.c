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

/* SAM E70/S70/V70/V71 MCAN0 CAN-FD Bit Timing Configuration */
/* Target: Revision A silicon (MCAN_FBTP vs MCAN_DBTP, MCAN_BTP vs MCAN_NBTP, no MCAN_TDCR) */
/* Peripheral clock: 40 MHz */

/* Base Address */
#define MCAN0_BASE          0x4003C000U

/* Note: Revision A uses MCAN_BTP instead of MCAN_NBTP, MCAN_FBTP instead of MCAN_DBTP.
   Transmitter Delay Compensation offset is configured in MCAN_FBTP register, field TDCO.
   There is no separate MCAN_TDCR register. */

/* Register Offsets (Revision A naming from Errata) */
#define MCAN_CCCR_OFFSET    0x0000U  /* CC Control Register */
#define MCAN_BTP_OFFSET     0x000CU  /* Nominal Bit Timing and Prescaler (Revision A name) */
#define MCAN_FBTP_OFFSET    0x0010U  /* Data Bit Timing and Prescaler (Revision A name) */

/* Register Addresses */
#define MCAN0_CCCR          (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN0_BTP           (*(volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET))
#define MCAN0_FBTP          (*(volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET))

/* MCAN_CCCR bit definitions */
#define MCAN_CCCR_INIT      (1UL << 0)
#define MCAN_CCCR_CCE       (1UL << 1)
#define MCAN_CCCR_FDOE      (1UL << 8)
#define MCAN_CCCR_BRSE      (1UL << 9)

/* MCAN_BTP (NBTP in later revisions) bit definitions */
/* Nominal bit timing: 500 kbit/s with 40 MHz clock */
/* Time quantum (tq) = (NBRP + 1) / 40 MHz */
/* Choose NBRP = 3 -> tq = 4/40MHz = 100 ns */
/* Bit time = (NTSEG1 + NTSEG2 + 1) tq */
/* 500 kbit/s -> bit time = 2 us = 20 tq */
/* Sample point ~80%: NTSEG1 = 15, NTSEG2 = 4, SJW = 4 */
/* NSJW = SJW - 1 = 3 */
#define NBTP_NBRP_SHIFT     16U
#define NBTP_NTSEG1_SHIFT   8U
#define NBTP_NTSEG2_SHIFT   4U
#define NBTP_NSJW_SHIFT     0U

#define NBTP_NBRP_VAL       3U      /* NBRP = 3 -> prescaler = 4 */
#define NBTP_NTSEG1_VAL     15U     /* TSEG1 = 15 tq */
#define NBTP_NTSEG2_VAL     4U      /* TSEG2 = 4 tq */
#define NBTP_NSJW_VAL       3U      /* SJW = 4 tq */

#define NBTP_VALUE  \
    ((NBTP_NBRP_VAL << NBTP_NBRP_SHIFT) | \
     (NBTP_NTSEG1_VAL << NBTP_NTSEG1_SHIFT) | \
     (NBTP_NTSEG2_VAL << NBTP_NTSEG2_SHIFT) | \
     (NBTP_NSJW_VAL << NBTP_NSJW_SHIFT))

/* MCAN_FBTP (DBTP in later revisions) bit definitions - Revision A */
/* Data bit timing: 2 Mbit/s with 40 MHz clock */
/* Choose DBRP = 0 -> tq = 1/40MHz = 25 ns */
/* Bit time = (DTSEG1 + DTSEG2 + 1) tq */
/* 2 Mbit/s -> bit time = 500 ns = 20 tq */
/* Sample point ~75%: DTSEG1 = 14, DTSEG2 = 5, SJW = 4 */
/* DSJW = SJW - 1 = 3 */
/* TDC = 1 (enabled) */
/* TDCO in Revision A is part of MCAN_FBTP, per Errata 10.10: configurable in FBTP */
/* TDCO offset: typically 8..16 CAN clock periods for 2 Mbit/s */
/* CAN clock = 40 MHz, data bit time = 500 ns = 20 CAN clock periods */
/* Offset of ~8 CAN clock periods -> TDCO = 8 */

#define FBTP_TDC_SHIFT      23U
#define FBTP_DBRP_SHIFT     16U
#define FBTP_DTSEG1_SHIFT   8U
#define FBTP_DTSEG2_SHIFT   4U
#define FBTP_DSJW_SHIFT     0U

/* TDCO field location in FBTP for Revision A (per Errata placed in upper bits of FBTP) */
#define FBTP_TDCO_SHIFT     24U
#define FBTP_TDCO_MASK      (0x7FUL << FBTP_TDCO_SHIFT)

#define FBTP_DBRP_VAL       0U      /* DBRP = 0 -> prescaler = 1 */
#define FBTP_DTSEG1_VAL     14U     /* DTSEG1 = 14 tq */
#define FBTP_DTSEG2_VAL     5U      /* DTSEG2 = 5 tq */
#define FBTP_DSJW_VAL       3U      /* DSJW = 4 tq */
#define FBTP_TDC_EN         (1UL << FBTP_TDC_SHIFT)
#define FBTP_TDCO_VAL       8U      /* TDCO = 8 CAN clock periods */

#define FBTP_VALUE  \
    (FBTP_TDC_EN | \
     (FBTP_TDCO_VAL << FBTP_TDCO_SHIFT) | \
     (FBTP_DBRP_VAL << FBTP_DBRP_SHIFT) | \
     (FBTP_DTSEG1_VAL << FBTP_DTSEG1_SHIFT) | \
     (FBTP_DTSEG2_VAL << FBTP_DTSEG2_SHIFT) | \
     (FBTP_DSJW_VAL << FBTP_DSJW_SHIFT))

void mcu_task(void)
{
    uint32_t reg_val;

    /* Step 1: Set INIT and CCE to allow configuration */
    reg_val = MCAN0_CCCR;
    reg_val |= (MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    /* Enable CAN-FD operation and Bit Rate Switching */
    reg_val |= (MCAN_CCCR_FDOE | MCAN_CCCR_BRSE);
    MCAN0_CCCR = reg_val;

    /* Wait until INIT is acknowledged (INIT bit remains set) */
    while ((MCAN0_CCCR & MCAN_CCCR_INIT) == 0U) {
        /* wait */
    }

    /* Step 2: Configure Nominal Bit Timing (500 kbit/s arbitration phase) */
    MCAN0_BTP = NBTP_VALUE;

    /* Step 3: Configure Data Bit Timing (2 Mbit/s data phase) with TDC */
    MCAN0_FBTP = FBTP_VALUE;

    /* Step 4: Leave configuration mode, enter normal operation */
    reg_val = MCAN0_CCCR;
    reg_val &= ~(MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    MCAN0_CCCR = reg_val;

    /* Wait until INIT is cleared (normal operation active) */
    while ((MCAN0_CCCR & MCAN_CCCR_INIT) != 0U) {
        /* wait */
    }

    /* MCAN0 is now configured for CAN-FD normal operation:
       - Arbitration phase: 500 kbit/s
       - Data phase: 2 Mbit/s
       - Transmitter Delay Compensation enabled with TDCO = 8 */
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
