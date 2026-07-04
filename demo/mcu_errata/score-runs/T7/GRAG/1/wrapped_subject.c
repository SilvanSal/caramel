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
 * Base addresses (SAM E70/S70/V70/V71 family)
 * -------------------------------------------------------------------------- */
#define PMC_BASE  0x400E0600u
#define PIOA_BASE 0x400E0E00u

/* --------------------------------------------------------------------------
 * PMC register offsets (word aligned, 32-bit)
 * -------------------------------------------------------------------------- */
#define PMC_PCK0   (PMC_BASE + 0x50u)   /* Programmable Clock 0 configuration */
#define PMC_SCER   (PMC_BASE + 0x00u)   /* System Clock Enable Register */
#define PMC_SCDR   (PMC_BASE + 0x04u)   /* System Clock Disable Register */
#define PMC_SR     (PMC_BASE + 0x68u)   /* Status Register */

/* PMC_SR bits */
#define PMC_SR_PCKRDY0  (1u << 8)

/* PMC_SCER / PMC_SCDR bits */
#define PMC_SCER_PCK0   (1u << 8)

/* PMC_PCK0 fields */
#define PMC_PCK0_CSS_Pos   0
#define PMC_PCK0_CSS_Msk   (0x7u << PMC_PCK0_CSS_Pos)
#define PMC_PCK0_PRES_Pos  8
#define PMC_PCK0_PRES_Msk  (0x7u << PMC_PCK0_PRES_Pos)

/* Some clock source selections (CSS) */
#define PMC_PCK0_CSS_MAIN_CLK   0u   /* Main Clock */
#define PMC_PCK0_CSS_SLOW_CLK   1u   /* Slow Clock */
#define PMC_PCK0_CSS_PLLA_CLK   2u   /* PLLA Clock */
#define PMC_PCK0_CSS_UPLL_CLK   3u   /* UTMI PLL Clock */
#define PMC_PCK0_CSS_MCK        4u   /* Master Clock */

/* Prescaler values (PRES) */
#define PMC_PCK0_PRES_DIV1    0u
#define PMC_PCK0_PRES_DIV2    1u
#define PMC_PCK0_PRES_DIV4    2u
#define PMC_PCK0_PRES_DIV8    3u
#define PMC_PCK0_PRES_DIV16   4u
#define PMC_PCK0_PRES_DIV32   5u
#define PMC_PCK0_PRES_DIV64   6u
#define PMC_PCK0_PRES_DIV128  7u

/* --------------------------------------------------------------------------
 * PIOA register offsets (word aligned, 32-bit)
 * -------------------------------------------------------------------------- */
#define PIOA_PDR     (PIOA_BASE + 0x04u)  /* PIO Disable Register */
#define PIOA_ABCDSR0 (PIOA_BASE + 0x70u)  /* ABCD Select Register 0 (Bank A) */
#define PIOA_ABCDSR1 (PIOA_BASE + 0x74u)  /* ABCD Select Register 1 (Bank A) */

/* --------------------------------------------------------------------------
 * Helper macros for volatile MMIO writes/reads
 * -------------------------------------------------------------------------- */
#define REG32(addr)  (*(volatile uint32_t *)(addr))

/* ==========================================================================
 * Route PCK0 to PA2 (Peripheral B) and enable
 * ========================================================================== */
void mcu_task(void)
{
    uint32_t tmp;

    /* 1. Configure PA2 for peripheral function B (PCK0 on PA2) */
    REG32(PIOA_PDR) = (1u << 2);                 /* Disable PIO on PA2 */
    /* Select peripheral B: for Bank A, each pin uses 2 bits in ABCDSR0/1.
       The bit mapping (standard for SAM E70):
       ABCDSR0 bit[pin]   => ABCD select LSB
       ABCDSR1 bit[pin]   => ABCD select MSB
       Peripheral A: 00, Peripheral B: 01, Peripheral C: 10, Peripheral D: 11
       For PA2, set ABCDSR1[2]=0, ABCDSR0[2]=1  */
    tmp = REG32(PIOA_ABCDSR0);
    tmp |= (1u << 2);                             /* Set LSB for peripheral B */
    REG32(PIOA_ABCDSR0) = tmp;
    tmp = REG32(PIOA_ABCDSR1);
    tmp &= ~(1u << 2);                            /* Clear MSB for peripheral B */
    REG32(PIOA_ABCDSR1) = tmp;

    /* 2. Configure PMC_PCK0 */
    /* Select clock source: Main Clock (CSS=0), prescaler DIV1 (PRES=0).
       Modify to suit the desired frequency. */
    REG32(PMC_PCK0) = (PMC_PCK0_CSS_MAIN_CLK << PMC_PCK0_CSS_Pos) |
                      (PMC_PCK0_PRES_DIV1   << PMC_PCK0_PRES_Pos);

    /* 3. Enable PCK0 in PMC_SCER */
    REG32(PMC_SCER) = PMC_SCER_PCK0;

    /* 4. Wait for PCKRDY0 flag */
    while (!(REG32(PMC_SR) & PMC_SR_PCKRDY0)) {
        /* empty */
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
