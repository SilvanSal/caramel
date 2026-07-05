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

/* ---------------------------------------------------------------------------
 * Assumed base addresses (not present in the provided context; flagged)
 * Assumption: PMC_BASE = 0x400E0600 (typical for SAM E70/S70/V70/V71)
 * Assumption: PIOB_BASE = 0x400E1000 (typical for SAM E70, selected for PCK1
 *             on PB2, peripheral C – see flag below)
 * --------------------------------------------------------------------------- */
#define PMC_BASE    0x400E0600u
#define PIOB_BASE   0x400E1000u

/* ---------------------------------------------------------------------------
 * Register offsets (PMC – pages 268–269)
 * --------------------------------------------------------------------------- */
#define PMC_SCER    (PMC_BASE + 0x00u)   /* System Clock Enable Register    */
#define PMC_SCDR    (PMC_BASE + 0x04u)   /* System Clock Disable Register   */
#define PMC_SCSR    (PMC_BASE + 0x08u)   /* System Clock Status Register    */
#define PMC_PCK_BASE (PMC_BASE + 0x40u)  /* First PCK register (PCK0)      */
#define PMC_PCK1    (PMC_PCK_BASE + 0x04u) /* PCK1 register (page 269)      */

/* PCKx register fields (page 256) */
#define PMC_PCK_CSS_Msk  (0x7u << 0)
#define PMC_PCK_CSS_MAIN_CLK   0u
#define PMC_PCK_PRES_Msk (0xFFu << 4)
#define PMC_PCK_PRES_DIV1      0u          /* PRES = 0 => divisor 1         */

/* PMC status / enable / disable bit (page 257, 268–269) – PCK1 is bit 9 */
#define PMC_SC_PCK1     (1u << 9)

/* PIO I/O selection registers (page 338) */
#define PIO_PER         (PIOB_BASE + 0x00u)   /* PIO Enable Register        */
#define PIO_PDR         (PIOB_BASE + 0x04u)   /* PIO Disable Register       */
#define PIO_ABCDSR0     (PIOB_BASE + 0x70u)   /* Peripheral Select Register 0 */
#define PIO_ABCDSR1     (PIOB_BASE + 0x74u)   /* Peripheral Select Register 1 */

/* ---------------------------------------------------------------------------
 * Pin selection (flagged assumption, not present in context)
 * Assumption: PCK1 is routed to PB2, peripheral C.
 * PIO_ABCDSR0 = 0, PIO_ABCDSR1 = 1 gives peripheral C on PB2.
 * --------------------------------------------------------------------------- */
#define PCK1_PIN        2u   /* PB2 */

void mcu_task(void)
{
    /* 1. Disable PCK1 (page 257) so the PCK1 register can be safely changed */
    *((volatile uint32_t *)PMC_SCDR) = PMC_SC_PCK1;

    /* 2. Configure PCK1 divisor and source (page 256).
     *    CSS = MAIN_CLK, PRES = 0 -> divisor 1 */
    *((volatile uint32_t *)PMC_PCK1) = PMC_PCK_CSS_MAIN_CLK | PMC_PCK_PRES_DIV1;

    /* 3. Enable PCK1 in the PMC */
    *((volatile uint32_t *)PMC_SCER) = PMC_SC_PCK1;

    /* 4. Wait for PCK1 to be ready (PMC_SR.PCKRDY1) */
    while (!(*((volatile uint32_t *)(PMC_BASE + 0x68u)) & (1u << 9))) { }

    /* 5. Route the PCK1 output to the external pin (page 338)
     *    Disable PIO control on PCK1_PIN */
    *((volatile uint32_t *)PIO_PDR) = (1u << PCK1_PIN);

    /* 6. Select peripheral C for the pin.
     *    ABCD setting: SR0 = 0, SR1 = 1 -> peripheral C */
    volatile uint32_t *const sr0 = (volatile uint32_t *)PIO_ABCDSR0;
    volatile uint32_t *const sr1 = (volatile uint32_t *)PIO_ABCDSR1;

    *sr0 &= ~(1u << PCK1_PIN);
    *sr1 |=  (1u << PCK1_PIN);

    /* The pin is now driven by the PMC PCK1 output */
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
