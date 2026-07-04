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
 * MCAN0 base address (SAM E70/S70/V70/V71 memory map)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE                      0x4000C000UL

/* --------------------------------------------------------------------------
 * Register offsets (all 32-bit) — Revision-A naming
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_OFS                   (0x008U)
#define MCAN_BTP_OFS                    (0x00CU)
#define MCAN_FBTP_OFS                   (0x010U)   /* Rev-A data bit-timing   */
#define MCAN_IR_OFS                     (0x020U)

/* --------------------------------------------------------------------------
 * MCAN_CCCR bit fields
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_INIT                  (1UL << 0)
#define MCAN_CCCR_CCE                   (1UL << 1)
#define MCAN_CCCR_ISO                   (1UL << 2)
#define MCAN_CCCR_BRSE                  (1UL << 3)
#define MCAN_CCCR_FDOE                  (1UL << 4)

/* --------------------------------------------------------------------------
 * MCAN_BTP  bit-field positions (for reference, used with hard-coded values)
 *   BRP[ 15:10]   TS1[19:16]   TS2[22:20]   SJW[27:24]
 * -------------------------------------------------------------------------- */
#define MCAN_BTP_BRP_Pos                (10U)
#define MCAN_BTP_TS1_Pos                (16U)
#define MCAN_BTP_TS2_Pos                (20U)
#define MCAN_BTP_SJW_Pos                (24U)

/* --------------------------------------------------------------------------
 * MCAN_FBTP bit-field positions (Rev-A data phase)
 *   FBRP[15:10]   FTSEG1[19:16]   FTSEG2[22:20]   FSJW[27:24]
 * -------------------------------------------------------------------------- */
#define MCAN_FBTP_FBRP_Pos              (10U)
#define MCAN_FBTP_FTSEG1_Pos            (16U)
#define MCAN_FBTP_FTSEG2_Pos            (20U)
#define MCAN_FBTP_FSJW_Pos              (24U)

/* --------------------------------------------------------------------------
 * Helper: volatile 32-bit register access
 * -------------------------------------------------------------------------- */
#define MCAN_REG(base, offset)          (*(volatile uint32_t *)((base) + (offset)))

/* --------------------------------------------------------------------------
 * MCAN0 register pointers
 * -------------------------------------------------------------------------- */
#define MCAN0_CCCR      MCAN_REG(MCAN0_BASE, MCAN_CCCR_OFS)
#define MCAN0_BTP       MCAN_REG(MCAN0_BASE, MCAN_BTP_OFS)
#define MCAN0_FBTP      MCAN_REG(MCAN0_BASE, MCAN_FBTP_OFS)
#define MCAN0_IR        MCAN_REG(MCAN0_BASE, MCAN_IR_OFS)

/* --------------------------------------------------------------------------
 * User may adjust these values to match desired baud rates.
 * The values below are illustrative examples.
 * -------------------------------------------------------------------------- */
#ifndef MCAN0_NOMINAL_BTP_VALUE
#define MCAN0_NOMINAL_BTP_VALUE \
    (  (0x0U  << MCAN_BTP_BRP_Pos)   \
     | (0x9U  << MCAN_BTP_TS1_Pos)   \
     | (0x4U  << MCAN_BTP_TS2_Pos)   \
     | (0x1U  << MCAN_BTP_SJW_Pos)   )
#endif

#ifndef MCAN0_DATA_FBTP_VALUE
#define MCAN0_DATA_FBTP_VALUE \
    (  (0x0U  << MCAN_FBTP_FBRP_Pos)  \
     | (0x4U  << MCAN_FBTP_FTSEG1_Pos)\
     | (0x2U  << MCAN_FBTP_FTSEG2_Pos)\
     | (0x1U  << MCAN_FBTP_FSJW_Pos)  )
#endif

/* --------------------------------------------------------------------------
 * Wait for a specific value of a bit in a register.
 * Implemented as a simple busy-loop read; no timeout is used (as requested).
 * -------------------------------------------------------------------------- */
static inline void wait_mcan_cccr_bit(uint32_t base, uint32_t mask, uint32_t expected)
{
    volatile uint32_t * const cccr = &MCAN_REG(base, MCAN_CCCR_OFS);
    while ((*cccr & mask) != expected) {
        /* spin */
    }
}

/* --------------------------------------------------------------------------
 * mcu_task() — put MCAN0 into configurable state, bring it up for ISO CAN-FD,
 * and then move it toward normal operation.
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    /* 1. Enter Initialization mode: set INIT and CCE */
    MCAN0_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    wait_mcan_cccr_bit(MCAN0_BASE, MCAN_CCCR_INIT, MCAN_CCCR_INIT);

    /* 2. Configure mode: ISO CAN-FD, bit-rate switching, FD operation enabled.
     *    Keep INIT and CCE asserted while writing. */
    MCAN0_CCCR = MCAN_CCCR_INIT
               | MCAN_CCCR_CCE
               | MCAN_CCCR_ISO
               | MCAN_CCCR_BRSE
               | MCAN_CCCR_FDOE;

    /* 3. Program nominal bit-timing (MCAN_BTP, Rev-A name) */
    MCAN0_BTP  = MCAN0_NOMINAL_BTP_VALUE;

    /* 4. Program data-phase bit-timing (MCAN_FBTP, Rev-A name) */
    MCAN0_FBTP = MCAN0_DATA_FBTP_VALUE;

    /* 5. Clear all pending interrupts */
    MCAN0_IR = 0xFFFFFFFFUL;

    /* 6. Exit Initialization: clear INIT and CCE, keep ISO/FD features active */
    MCAN0_CCCR = MCAN_CCCR_ISO
               | MCAN_CCCR_BRSE
               | MCAN_CCCR_FDOE;

    wait_mcan_cccr_bit(MCAN0_BASE, MCAN_CCCR_INIT, 0x0U);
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
