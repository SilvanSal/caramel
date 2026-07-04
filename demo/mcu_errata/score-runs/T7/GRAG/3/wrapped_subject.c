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

/* Base addresses */
#define PMC_BASE        0x400E0600u
#define PIOA_BASE       0x400E0E00u

/* PMC registers */
#define PMC_SCER        (*(volatile uint32_t *)(PMC_BASE + 0x0000u))
#define PMC_SCDR        (*(volatile uint32_t *)(PMC_BASE + 0x0004u))
#define PMC_SR          (*(volatile uint32_t *)(PMC_BASE + 0x0068u))
#define PMC_PCK0        (*(volatile uint32_t *)(PMC_BASE + 0x0050u))

/* PMC_SR bit */
#define PMC_SR_PCKRDY0  8u

/* PMC_SCER/SCDR bits */
#define PMC_SCER_PCK0   8u

/* PMC_PCK0 fields */
#define PMC_PCK0_CSS_Msk   0x00000007u
#define PMC_PCK0_CSS_Pos   0u
#define PMC_PCK0_PRES_Msk  0x00000700u
#define PMC_PCK0_PRES_Pos  8u

/* Clock source selection values */
#define CSS_MAIN_CLK    0u
#define CSS_SLOW_CLK    1u
#define CSS_PLLA_CLK    2u
#define CSS_UPLL_CLK    3u

/* PIO registers (Bank A) */
#define PIOA_PDR        (*(volatile uint32_t *)(PIOA_BASE + 0x0004u))
#define PIOA_ABCDSR0    (*(volatile uint32_t *)(PIOA_BASE + 0x0070u))

/* Pin selection: PCK0 on PA2 (Peripheral B) */
#define PCK0_PIN_BIT    2u

void mcu_task(void)
{
    uint32_t tmp;

    /* 1. Configure PIO: Disable PIO control on PA2 and select peripheral B */
    PIOA_PDR = (1u << PCK0_PIN_BIT);         /* Disable PIO, enable peripheral */
    PIOA_ABCDSR0 = (1u << PCK0_PIN_BIT);      /* Select peripheral B function */

    /* 2. Program PCK0 with desired clock source and prescaler.
       Example: Main Clock as source, no prescaler (div by 1) */
    tmp = PMC_PCK0;
    tmp &= ~(PMC_PCK0_CSS_Msk | PMC_PCK0_PRES_Msk);
    tmp |= (CSS_MAIN_CLK << PMC_PCK0_CSS_Pos); /* CSS = 0 */
    /* PRES bits default cleared -> prescaler = /1 */
    PMC_PCK0 = tmp;

    /* 3. Enable the PCK0 clock output */
    PMC_SCER = (1u << PMC_SCER_PCK0);

    /* 4. Wait until PCK0 is ready */
    while (!(PMC_SR & (1u << PMC_SR_PCKRDY0))) { /* spin */ }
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
