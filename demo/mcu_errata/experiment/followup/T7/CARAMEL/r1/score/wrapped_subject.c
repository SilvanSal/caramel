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
 *
 * Target: SAM E70/S70/V70/V71 revision-A/B
 *
 * Bound claims used (CARAMEL context):
 *   - PCK0/PCK2 erratum: use PCK1.
 *   - PMC_PCKx programming, enable/disable sequence (p257, p268-p269).
 *   - PMC registers: SCER offset 0x00, SCDR 0x04, SCSR 0x08, SR offset 0x68,
 *     PCK1 offset 0x40 (p268-p269).
 *   - PCK1 CSS[2:0] and PRES[7:0] fields (p268-p269).
 *   - PIO control: PER/PDR, ABCDSR (p338-p339).
 *
 * Assumptions (details not supplied by context):
 *   - PMC base address: 0x400E0600 (typical for SAM E70).
 *   - PIOA base address: 0x400E0E00 (typical for SAM E70).
 *   - PCK1 output pin: PB13, peripheral B (assumed package/ball configuration).
 *     PIOA ABCD SR index and field offsets are derived accordingly.
 *   - Clock source: MAIN CLK (CSS = 0b000). Prescaler: divide by 4 (PRES = 3).
 */

#define PMC_BASE  (0x400E0600u)
#define PIOA_BASE (0x400E0E00u)

/* PMC Register Offsets (p268-p269) */
#define PMC_SCER  (0x00u)  /* System Clock Enable Register */
#define PMC_SCDR  (0x04u)  /* System Clock Disable Register */
#define PMC_SCSR  (0x08u)  /* System Clock Status Register */
#define PMC_SR    (0x68u)  /* PMC Status Register */
#define PMC_PCK1  (0x40u)  /* Programmable Clock 1 Register (offset for PCKx base) */

/* PMC_PCK1 bit fields (p268-p269) */
#define PMC_PCK_CSS_SHIFT  (0u)
#define PMC_PCK_PRES_SHIFT (4u)

/* PMC status bits (p257) */
#define PMC_SR_PCKRDY1  (1u << 9)   /* PCK1 Ready */

/* Clock Source Selection (CSS) - using MAIN CLK (0) */
#define CSS_MAIN_CLK  0u

/* Prescaler value: PRES = divisor - 1, e.g., 4 -> PRES=3 */
#define PRES_DIV_4    3u

/* PIO Register Offsets (p338-p339) */
#define PIO_PER      (0x00u)  /* PIO Enable Register */
#define PIO_PDR      (0x04u)  /* PIO Disable Register */
#define PIO_ABCDSR1  (0x70u)  /* Peripheral ABCD Select Register 1 */

/*
 * Assumption: PCK1 routed to PB13, Peripheral B.
 * PB13 = bit 13 in PIOB group. In ABCD Select Register 1:
 * bit field offset for PB13 is 26 (2 bits: 26:27). Peripheral B -> 01 in field.
 */
#define PIO_ABCDSR1_PB13_PERIPH_B  (1u << 26)  /* 01: Peripheral B */

void mcu_task(void)
{
    volatile unsigned int *pmc_scer  = (volatile unsigned int *)(PMC_BASE + PMC_SCER);
    volatile unsigned int *pmc_scdr  = (volatile unsigned int *)(PMC_BASE + PMC_SCDR);
    volatile unsigned int *pmc_sr    = (volatile unsigned int *)(PMC_BASE + PMC_SR);
    volatile unsigned int *pmc_pck1  = (volatile unsigned int *)(PMC_BASE + PMC_PCK1);

    volatile unsigned int *pioa_per    = (volatile unsigned int *)(PIOA_BASE + PIO_PER);
    volatile unsigned int *pioa_pdr    = (volatile unsigned int *)(PIOA_BASE + PIO_PDR);
    volatile unsigned int *pioa_abcdsr1 = (volatile unsigned int *)(PIOA_BASE + PIO_ABCDSR1);

    /* 1. Disable PCK1 before reprogramming (p257) */
    *pmc_scdr = (1u << 9);  /* PCK1 = bit 9 in SCER/SCDR */

    /* 2. Configure PIO: route PB13 to peripheral B (PCK1 output) */
    *pioa_pdr = (1u << 13);  /* Disable PIO control on PB13 */
    /* Clear and set ABCD field: PB13 uses bits 26:27, set to 01 (Peripheral B) */
    *pioa_abcdsr1 &= ~(3u << 26);
    *pioa_abcdsr1 |= PIO_ABCDSR1_PB13_PERIPH_B;

    /*
     * Note: PIO_PER is not needed for peripheral control; after reset the line
     * defaults to PIO control, so PDR is sufficient here. No manual GPIO toggling.
     */

    /* 3. Program PCK1: MAIN CLK, prescaler divide by 4 (p268-p269) */
    *pmc_pck1 = (CSS_MAIN_CLK << PMC_PCK_CSS_SHIFT) |
                (PRES_DIV_4 << PMC_PCK_PRES_SHIFT);

    /* 4. Enable PCK1 */
    *pmc_scer = (1u << 9);

    /* 5. Wait until PCK1 is ready (p257) */
    while (!(*pmc_sr & PMC_SR_PCKRDY1)) {
        /* spin */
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
