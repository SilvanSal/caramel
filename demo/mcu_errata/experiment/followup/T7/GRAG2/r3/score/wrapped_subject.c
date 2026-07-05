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

/* PMC base address */
#define PMC_BASE        0x400E0600UL

/* PIOA base address (commonly 0x400E0E00 on SAM E70) */
#define PIOA_BASE       0x400E0E00UL

/* PMC register offsets */
#define PMC_SCER_OFF    0x0000U
#define PMC_SCDR_OFF    0x0004U
#define PMC_SCSR_OFF    0x0008U
#define PMC_PCK_OFFSET  0x0040U
#define PMC_SR_OFF      0x0068U

/* PCK index to use: 1 */
#define PCK_INDEX       1

/* PCK register offset: base + PCK_OFFSET + (PCK_INDEX * 4) */
#define PMC_PCK_OFF     (PMC_PCK_OFFSET + ((PCK_INDEX) * 4))

/* Bit masks for PMC_SCER/SCDR/SCSR: PCK bits are bits 8..15 */
#define PMC_SCER_PCK_MASK(pck)  (1UL << (8 + (pck)))

/* PMC_SR ready bits: bits 8..15 */
#define PMC_SR_PCKRDY_MASK(pck) (1UL << (8 + (pck)))

/* PCK configuration bits */
#define PMC_PCK_CSS_SHIFT       0
#define PMC_PCK_CSS_MASK        0x7U
#define PMC_PCK_PRES_SHIFT      4
#define PMC_PCK_PRES_MASK       0x7U

/* PIO register offsets */
#define PIO_PER_OFF     0x0000U
#define PIO_PDR_OFF     0x0004U
#define PIO_ABCDSR1_OFF 0x0070U
#define PIO_ABCDSR2_OFF 0x0074U

/* Pin assignment: PCK1 is muxed to PA17 on SAM E70, peripheral function C. */
#define PCK1_PIO        PIOA_BASE
#define PCK1_PIN        17
/* Function C corresponds to ABCDSR2=0, ABCDSR1=1 for this pin */
#define PCK1_FUNC_MASK  (1U << PCK1_PIN)

static volatile uint32_t * const pmc = (volatile uint32_t *)PMC_BASE;

static void enable_pck(void) {
    /* Select clock source and prescaler.
     * Example: CSS = 0 (slow clock), PRES = 0 (div by 1).
     * Adjust as needed for the required frequency.
     */
    const uint32_t css = 0;
    const uint32_t pres = 0;
    uint32_t pck_val = ((css & PMC_PCK_CSS_MASK) << PMC_PCK_CSS_SHIFT) |
                       ((pres & PMC_PCK_PRES_MASK) << PMC_PCK_PRES_SHIFT);
    pmc[PMC_PCK_OFF / 4] = pck_val;

    /* Enable PCK1 in the system clock enable register */
    pmc[PMC_SCER_OFF / 4] = PMC_SCER_PCK_MASK(PCK_INDEX);

    /* Wait for PCK1 to be ready */
    while ((pmc[PMC_SR_OFF / 4] & PMC_SR_PCKRDY_MASK(PCK_INDEX)) == 0) {
        /* spin */
    }
}

static void configure_pin(void) {
    volatile uint32_t * const pio = (volatile uint32_t *)PCK1_PIO;

    /* Enable control of the pin by the PIO controller (disable peripheral) */
    pio[PIO_PER_OFF / 4] = PCK1_FUNC_MASK;

    /* Assign peripheral function C:
     * For function C: ABCDSR2 = 0, ABCDSR1 = 1.
     * We must write both registers because the other register might have
     * a different value for this pin. Write zero to ABCDSR2 and one to ABCDSR1.
     */
    /* Clear bit in ABCDSR2 */
    pio[PIO_ABCDSR2_OFF / 4] &= ~PCK1_FUNC_MASK;
    /* Set bit in ABCDSR1 */
    pio[PIO_ABCDSR1_OFF / 4] |= PCK1_FUNC_MASK;

    /* Disable pull-up, input filter, etc. if needed (not strictly required for output). */
}

void mcu_task(void) {
    configure_pin();
    enable_pck();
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
