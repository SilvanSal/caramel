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

/*
 * T7 - Programmable Clock Output Pin
 * Target: SAM E70/S70/V70/V71 revision-A/B
 *
 * Erratum (p29): PCK0 and PCK2 external outputs are not supported; use PCK1.
 *
 * Assumptions (not supplied by context):
 * - PMC base address: 0x400E0600
 *   (standard for SAME70/V71 series; not from supplied claim set)
 * - PIOA base address: 0x400E0E00
 *   (standard; PIOA is chosen because PCK1 can be routed to PA23 / PD24.
 *    Here we assume PA23, peripheral B. The exact pin and PIO instance are
 *    assumptions.)
 * - Pin PCK1_PA23 uses PIO peripheral B (ABCDSR1 bit),
 *   PIO_ABCDSR1 offset 0x70, PIO_ABCDSR2 offset 0x74 (not in claims).
 * - System clock source is main crystal oscillator with frequency suitable
 *   for our divider; clock source selection and divider values are examples.
 */

#include <stdint.h>

/* ------------------------------------------------------------------ */
/* Base addresses (assumptions, not from supplied claims)              */
/* ------------------------------------------------------------------ */
#define PMC_BASE     0x400E0600u
#define PIOA_BASE    0x400E0E00u

/* ------------------------------------------------------------------ */
/* PMC register offsets (p268-p269)                                   */
/* ------------------------------------------------------------------ */
#define PMC_SCER    (PMC_BASE + 0x0000u) /* System Clock Enable Register */
#define PMC_SCDR    (PMC_BASE + 0x0004u) /* System Clock Disable Register*/
#define PMC_SCSR    (PMC_BASE + 0x0008u) /* System Clock Status Register */
#define PMC_PCK1    (PMC_BASE + 0x0044u) /* Programmable Clock 1 Register (PCKx start at 0x40, PCK1 is +4) */

/* ------------------------------------------------------------------ */
/* PMC register fields (p268-p269)                                    */
/* ------------------------------------------------------------------ */
#define PMC_SCER_PCK1   (1u << 9)   /* Enable PCK1 (bits 15:8 for PCK7:0) */
#define PMC_SCDR_PCK1   (1u << 9)   /* Disable PCK1 */
#define PMC_SR_PCKRDY1  (1u << 9)   /* PCK1 Ready (same bit position in status reg) */
#define PMC_PCK_CSS_Msk (0x7u)      /* CSS[2:0] */
#define PMC_PCK_CSS_MAIN_CLK (0u)   /* Main clock selected (assumption) */
#define PMC_PCK_PRES_Msk (0xFFu << 4)
#define PMC_PCK_PRES_Pos 4

/* ------------------------------------------------------------------ */
/* PIOA register offsets (p338-p339, not all offsets supplied)        */
/* ------------------------------------------------------------------ */
#define PIOA_PER      (PIOA_BASE + 0x0000u) /* PIO Enable Register */
#define PIOA_PDR      (PIOA_BASE + 0x0004u) /* PIO Disable Register */
#define PIOA_ABCDSR1  (PIOA_BASE + 0x0070u) /* Peripheral Select Reg 1 (assumption) */
#define PIOA_ABCDSR2  (PIOA_BASE + 0x0074u) /* Peripheral Select Reg 2 (assumption) */

/* Pin selection */
#define PCK1_PIN      23u       /* Assumption: using PA23 */
#define PCK1_PERIPH_B 1u        /* Peripheral B selects PCK1 on PA23 (assumption) */

/* ------------------------------------------------------------------ */
/* Helper: volatile 32-bit access                                      */
/* ------------------------------------------------------------------ */
static inline void mmio_write32(uintptr_t addr, uint32_t value) {
    *(volatile uint32_t *)addr = value;
}

static inline uint32_t mmio_read32(uintptr_t addr) {
    return *(volatile uint32_t *)addr;
}

/* ------------------------------------------------------------------ */
/* mcu_task: route PCK1 to PA23 and enable it                          */
/* ------------------------------------------------------------------ */
void mcu_task(void) {
    uint32_t pck1_val;

    /* 1. Configure PIOA pin for peripheral B (PCK1)                   */
    /*    Disable PIO control on PA23 so peripheral can drive it        */
    mmio_write32(PIOA_PDR, (1u << PCK1_PIN));

    /* Select peripheral B: clear ABCD regs for pin, then set B bits    */
    /* ABCD registers use 2 bits per pin:                               */
    /*   ABCD_SR1 = bit 0 of pair, ABCD_SR2 = bit 1 of pair.           */
    uint32_t mask = (1u << PCK1_PIN);
    /* Clear both select bits first (optional; out of reset they are 0) */
    mmio_write32(PIOA_ABCDSR1, mmio_read32(PIOA_ABCDSR1) & ~mask);
    mmio_write32(PIOA_ABCDSR2, mmio_read32(PIOA_ABCDSR2) & ~mask);
    /* Set bit 0 (ABCDSR1) to select peripheral B (B = 01, bit0=1, bit1=0)*/
    mmio_write32(PIOA_ABCDSR1, mmio_read32(PIOA_ABCDSR1) | mask);

    /* 2. Disable PCK1 before changing its configuration (p257)        */
    mmio_write32(PMC_SCDR, PMC_SCDR_PCK1);

    /* 3. Configure PCK1: clock source and prescaler                    */
    /*    Choose CSS = 0 (Main Clock) and PRES = 0 (no division),      */
    /*    adjust PRES as needed for target frequency (assumption).      */
    pck1_val = PMC_PCK_CSS_MAIN_CLK;               /* CSS = 0 */
    pck1_val |= (10u << PMC_PCK_PRES_Pos);          /* PRES = 10 (example divider) */
    mmio_write32(PMC_PCK1, pck1_val);

    /* 4. Enable PCK1 and wait for PCKRDY1 (p257)                      */
    mmio_write32(PMC_SCER, PMC_SCER_PCK1);
    while (!(mmio_read32(PMC_SCSR) & PMC_SR_PCKRDY1)) {
        /* spin until clock is active */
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
