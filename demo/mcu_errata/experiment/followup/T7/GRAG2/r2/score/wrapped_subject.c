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

/* Base addresses -- from datasheet/context */
#define PMC_BASE        0x400E0600UL
#define PIOA_BASE       0x400E0E00UL   /* datasheet DS60001527E Table 5-1 */
#define PIOC_BASE       0x400E1000UL

/* PMC register offsets (words) */
#define PMC_SCER_OFFSET  (0x00U / 4U)
#define PMC_SCDR_OFFSET  (0x04U / 4U)
#define PMC_SCSR_OFFSET  (0x08U / 4U)
#define PMC_PCK_OFFSET   (0x40U / 4U)  /* PCK0 = index 0, PCK1 = index 1 */

#define PMC_SR_OFFSET    (0x68U / 4U)

/* PCK register bits */
#define PMC_PCK_CSS_SHIFT   0U
#define PMC_PCK_CSS_MASK    7U
#define PMC_PCK_CSS_SLOW_CLK   0U
#define PMC_PCK_CSS_MAIN_CLK   1U
#define PMC_PCK_CSS_PLLA_CLK   2U
#define PMC_PCK_CSS_UPLL_CLK   3U
#define PMC_PCK_CSS_MCK        4U

#define PMC_PCK_PRES_SHIFT  4U
#define PMC_PCK_PRES_MASK   0x7U

/* SCER / SCDR / SCSR bit mapping */
#define PMC_SCER_PCK_SHIFT  8U

/* SR bit mapping */
#define PMC_SR_PCKRDY_SHIFT 8U

/* PIO registers (offsets in words) */
#define PIO_PER_OFFSET  0x00U
#define PIO_PDR_OFFSET  0x04U
#define PIO_ABCDSR1_OFFSET  0x70U
#define PIO_ABCDSR2_OFFSET  0x74U

/* Pin assignment -- SAM E70 datasheet DS60001527E, Table 6-1, PCK1 = PC31, peripheral B */
#define PCK1_PIN        31U
#define PIO_ABCDSR1_PERIPH_B_MASK   (1U << PCK1_PIN)
#define PIO_ABCDSR2_PERIPH_B_MASK   0U  /* peripheral B uses 0 in ABCDSR2 */

/* Helper macros */
#define PMC  ((volatile uint32_t *)(PMC_BASE))
#define PIOC ((volatile uint32_t *)(PIOC_BASE))
#define PMC_REG(offset) (*(volatile uint32_t *)((uintptr_t)PMC + (offset)))
#define PIOC_REG(offset) (*(volatile uint32_t *)((uintptr_t)PIOC + (offset)))

void mcu_task(void)
{
    uint32_t pck_idx = 1U;  /* Use PCK1 (erratum free choice per context advice) */
    uint32_t pck_shift = PMC_PCK_OFFSET + pck_idx;
    uint32_t pck_css = PMC_PCK_CSS_MCK;  /* drive from Master Clock */
    uint32_t pres = 0U;    /* divisor = 1 */
    uint32_t pck_val;

    /* 1. Configure PCK1 source and prescaler */
    pck_val = (pck_css & PMC_PCK_CSS_MASK) << PMC_PCK_CSS_SHIFT;
    pck_val |= (pres & PMC_PCK_PRES_MASK) << PMC_PCK_PRES_SHIFT;
    PMC_REG(pck_shift * 4U) = pck_val;

    /* 2. Enable PCK1 in the system clock enable register */
    PMC_REG(PMC_SCER_OFFSET * 4U) = (1U << (PMC_SCER_PCK_SHIFT + pck_idx));

    /* 3. Wait until PCK1 is ready */
    while (!(PMC_REG(PMC_SR_OFFSET * 4U) & (1U << (PMC_SR_PCKRDY_SHIFT + pck_idx)))) { }

    /* 4. Route PCK1 to PC31 (PIO C, peripheral B) */
    /* Enable the pin as a peripheral (disable PIO control) */
    PIOC_REG(PIO_PDR_OFFSET * 4U) = (1U << PCK1_PIN);
    /* Select peripheral function B */
    PIOC_REG(PIO_ABCDSR1_OFFSET * 4U) |= PIO_ABCDSR1_PERIPH_B_MASK;
    PIOC_REG(PIO_ABCDSR2_OFFSET * 4U) &= ~PIO_ABCDSR2_PERIPH_B_MASK;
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
