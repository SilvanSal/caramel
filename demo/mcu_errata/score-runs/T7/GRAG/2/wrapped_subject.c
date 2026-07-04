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

/* Base addresses for PMC and PIOA (standard for SAM E70/S70/V70/V71) */
#define PMC_BASE   ((volatile uint32_t *)0x400E0600UL)
#define PIOA_BASE  ((volatile uint32_t *)0x400E0E00UL)

/* PMC register offsets */
#define PMC_SCER   (0x00U / 4U)   /* System Clock Enable Register */
#define PMC_SCDR   (0x04U / 4U)   /* System Clock Disable Register */
#define PMC_PCK0   (0x50U / 4U)   /* Programmable Clock 0 register */
#define PMC_SR     (0x68U / 4U)   /* Status Register */

/* PMC_SCER / PMC_SR bit for PCK0 */
#define PMC_PCK0_POS    (8U)
#define PMC_PCK0_MASK   (1UL << PMC_PCK0_POS)

/* PMC_PCK0 bit fields */
#define PMC_PCK_CSS_POS   (0U)
#define PMC_PCK_CSS_MASK  (7UL << PMC_PCK_CSS_POS)
#define PMC_PCK_CSS_MAIN  (0UL << PMC_PCK_CSS_POS)  /* Main clock */

#define PMC_PCK_PRES_POS  (8U)
#define PMC_PCK_PRES_MASK (7UL << PMC_PCK_PRES_POS)
#define PMC_PCK_PRES_DIV1 (0UL << PMC_PCK_PRES_POS) /* Master clock divider 1 */

/* PIOA register offsets */
#define PIO_PDR     (0x04U / 4U)   /* PIO Disable Register */
#define PIO_ABCDSR0 (0x70U / 4U)   /* ABCD Select Register 1 (first half) */

/* Choose PCK0 on PA2 – peripheral function B */
#define PCK0_PIN    (2U)

static void mcu_task(void)
{
    /* 1. Route PCK0 to PA2 as peripheral B */
    PIOA_BASE[PIO_PDR] = (1UL << PCK0_PIN);       /* Release from PIO control */
    PIOA_BASE[PIO_ABCDSR0] = (1UL << PCK0_PIN);   /* Select peripheral B */

    /* 2. Configure PMC_PCK0: main clock, no prescaler */
    PIOA_BASE[PMC_PCK0] = PMC_PCK_CSS_MAIN | PMC_PCK_PRES_DIV1;

    /* 3. Enable PCK0 clock output */
    PIOA_BASE[PMC_SCER] = PMC_PCK0_MASK;

    /* 4. Wait until PCK0 is ready */
    while (!(PIOA_BASE[PMC_SR] & PMC_PCK0_MASK)) {
        /* Busy-wait for PCKRDY0 */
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
