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

/* ========================================================================
 * Assumed base addresses (not provided in context packet)
 * ======================================================================== */
#define PMC_BASE  0x400E0600u  /* ASSUMPTION: PMC base address */
#define PIOB_BASE 0x400E1000u  /* ASSUMPTION: PIOB base address, used to route PCK1 */

/* ========================================================================
 * PMC register offsets (p268-p269)
 * ======================================================================== */
#define PMC_SCER_OFFSET  0x00u  /* System Clock Enable Register */
#define PMC_SCDR_OFFSET  0x04u  /* System Clock Disable Register */
#define PMC_SCSR_OFFSET  0x08u  /* System Clock Status Register */
#define PMC_PCK_OFFSET   0x40u  /* Programmable Clock x Register base (PCK0 at 0x40) */
#define PMC_SR_OFFSET    0x68u  /* Status Register */

/* ========================================================================
 * PMC register indices (p268-p269) - PCK1 selected (p29, p257)
 * ======================================================================== */
#define PMC_PCK1_INDEX  1u  /* PCK1 index (avoid PCK0/PCK2 due to erratum, p29) */
#define PMC_PCK1_OFFSET (PMC_PCK_OFFSET + (PMC_PCK1_INDEX * 4u))

/* ========================================================================
 * PIO register offsets and control (p338-p339)
 * ======================================================================== */
#define PIO_PER_OFFSET   0x00u  /* PIO Enable Register */
#define PIO_PDR_OFFSET   0x04u  /* PIO Disable Register */
#define PIO_ABCDSR1_OFFSET 0x70u /* Peripheral Select Register 1 */

/* ========================================================================
 * Bit masks and constants
 * ======================================================================== */
/* PCKx enable/disable/ready bits (PMC_SCER/SCDR/SCSR/SR) */
#define PMC_PCK(x)       (1u << (8u + (x)))  /* PCK0..PCK7 bits 8..15 (p268) */
#define PMC_PCK1_EN      PMC_PCK(PMC_PCK1_INDEX)  /* PCK1 bit */
#define PMC_PCK1_RDY     PMC_PCK(PMC_PCK1_INDEX)  /* PCK1 ready in SR */

/* PMC_PCKx register fields (p269) */
#define PMC_PCK_CSS_MASK  0x00000007u  /* Clock Source Selection [2:0] */
#define PMC_PCK_CSS_SHIFT 0u
#define PMC_PCK_PRES_MASK 0x0000FF00u  /* Prescaler [7:0] */
#define PMC_PCK_PRES_SHIFT 8u

/* Clock source selections (CSS values) */
#define PMC_PCK_CSS_SLOW_CLK  0u  /* Slow clock */
#define PMC_PCK_CSS_MAIN_CLK  1u  /* Main clock */
#define PMC_PCK_CSS_PLLA_CLK  2u  /* PLLA clock */
#define PMC_PCK_CSS_UPLL_CLK  3u  /* UPLL clock */
#define PMC_PCK_CSS_MCK       4u  /* Master clock - ASSUMPTION: choose MCK as clock source */

/* PIO configuration values */
#define PIO_PCK1_PIN  19u  /* ASSUMPTION: use PB19 for PCK1 peripheral B signal */
#define PIO_PCK1_PERIPH_SEL 1u  /* ASSUMPTION: peripheral B on ABCDSR1 */

/* ========================================================================
 * Volatile MMIO access helpers
 * ======================================================================== */
#define REG32(addr)        (*(volatile uint32_t*)(uintptr_t)(addr))
#define PMC_REG(offset)    REG32((PMC_BASE) + (offset))
#define PIOB_REG(offset)   REG32((PIOB_BASE) + (offset))

void mcu_task(void)
{
    /* ------------------------------------------------------------------
     * 1. Route PCK1 output to external pin PB19 (p338-p339, p40-p41)
     *    PCK1 is peripheral B, so set PIO_ABCDSR1 accordingly.
     * ------------------------------------------------------------------ */
    /* Disable PIO control on PB19 */
    PIOB_REG(PIO_PDR_OFFSET) = (1u << PIO_PCK1_PIN);

    /* Select peripheral B on ABCDSR1 for PB19 */
    {
        uint32_t abcdsr1 = PIOB_REG(PIO_ABCDSR1_OFFSET);
        abcdsr1 &= ~(1u << PIO_PCK1_PIN);          /* Clear bit for peripheral B selection */
        /* Peripheral A=ABSR0, B=ABSR1, if bit is 0 in ABCDSR1 and 0 in ABCDSR0 it is A,
           but specific assignment is MCU dependent. Assume 0 in ABCDSR1 selects B for PCK1 */
        PIOB_REG(PIO_ABCDSR1_OFFSET) = abcdsr1;    /* ASSUMPTION: peripheral B is selected by clearing ABCDSR1 bit */
    }

    /* ------------------------------------------------------------------
     * 2. Disable PCK1 before configuration (p257)
     * ------------------------------------------------------------------ */
    PMC_REG(PMC_SCDR_OFFSET) = PMC_PCK1_EN;

    /* ------------------------------------------------------------------
     * 3. Configure PCK1 clock source and prescaler (p257, p269)
     *    Use master clock (MCK) with no division (PRES=0) as ASSUMPTION.
     * ------------------------------------------------------------------ */
    {
        uint32_t pck = 0;
        pck |= (PMC_PCK_CSS_MCK << PMC_PCK_CSS_SHIFT) & PMC_PCK_CSS_MASK;
        pck |= (0u << PMC_PCK_PRES_SHIFT) & PMC_PCK_PRES_MASK; /* PRES = 0 => /1 */
        PMC_REG(PMC_PCK1_OFFSET) = pck;
    }

    /* ------------------------------------------------------------------
     * 4. Enable PCK1 and wait for readiness (p257)
     * ------------------------------------------------------------------ */
    PMC_REG(PMC_SCER_OFFSET) = PMC_PCK1_EN;

    /* Wait until PCK1 ready bit is set */
    while ((PMC_REG(PMC_SR_OFFSET) & PMC_PCK1_RDY) == 0u)
    {
        /* Spin-wait for PCKRDY1 */
    }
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
