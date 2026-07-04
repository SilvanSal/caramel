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

#define __IO volatile

/* PMC base address */
#define PMC_BASE 0x400E0600u

/* PMC register offsets */
#define PMC_SCER_OFFSET  0x0000u
#define PMC_SCDR_OFFSET  0x0004u
#define PMC_SCSR_OFFSET  0x0008u
#define PMC_PCK1_OFFSET  0x0040u
#define PMC_SR_OFFSET    0x0068u

/* PMC registers */
#define PMC_SCER  ((__IO uint32_t*)(PMC_BASE + PMC_SCER_OFFSET))
#define PMC_SCDR  ((__IO uint32_t*)(PMC_BASE + PMC_SCDR_OFFSET))
#define PMC_SCSR  ((__IO uint32_t*)(PMC_BASE + PMC_SCSR_OFFSET))
#define PMC_PCK1  ((__IO uint32_t*)(PMC_BASE + PMC_PCK1_OFFSET))
#define PMC_SR    ((__IO uint32_t*)(PMC_BASE + PMC_SR_OFFSET))

/* PMC_SCER/SCDR/SCSR bit: PCK1 enable */
#define PMC_PCK1_EN  (1u << 9)

/* PMC_PCK1 fields */
#define PMC_PCK1_CSS_Pos  0u
#define PMC_PCK1_CSS_Msk  0x7u
#define PMC_PCK1_PRES_Pos 4u
#define PMC_PCK1_PRES_Msk 0x7u

/* CSS values for PCK1 (source selection) */
#define CSS_SLCK     0u
#define CSS_MAINCK   1u
#define CSS_PLLACK   2u
#define CSS_UPLLCKDIV 3u
#define CSS_MCK      4u

/* PMC_SR bit: PCKRDY1 */
#define PMC_SR_PCKRDY1 (1u << 9)

/* PIO base addresses */
#define PIOA_BASE 0x400E0E00u
#define PIOB_BASE 0x400E1000u
#define PIOC_BASE 0x400E1200u
#define PIOD_BASE 0x400E1400u

/* PIO register offsets (common to all ports) */
#define PIO_PER_OFFSET  0x0000u
#define PIO_PDR_OFFSET  0x0004u
#define PIO_ABCDSR1_OFFSET 0x0070u
#define PIO_ABCDSR2_OFFSET 0x0074u

/* PIO registers for port B (PCK1 is on PB14, peripheral B) */
#define PIOB_PER    ((__IO uint32_t*)(PIOB_BASE + PIO_PER_OFFSET))
#define PIOB_PDR    ((__IO uint32_t*)(PIOB_BASE + PIO_PDR_OFFSET))
#define PIOB_ABCDSR1 ((__IO uint32_t*)(PIOB_BASE + PIO_ABCDSR1_OFFSET))
#define PIOB_ABCDSR2 ((__IO uint32_t*)(PIOB_BASE + PIO_ABCDSR2_OFFSET))

void mcu_task(void)
{
    /* 1. Configure PB14 for peripheral B (PCK1) */
    *PIOB_PDR = (1u << 14);            /* Disable PIO control on PB14 */
    *PIOB_ABCDSR1 &= ~(1u << 14);      /* Clear bit for peripheral B */
    *PIOB_ABCDSR2 &= ~(1u << 14);      /* Clear bit for peripheral B */
    /* With both ABCD bits cleared, the pin is assigned to peripheral A.
       PCK1 on PB14 requires peripheral B, so we need ABCD=01:
       ABCDSR1 bit = 0, ABCDSR2 bit = 1.
       Alternatively we can set both to the correct value directly. */
    *PIOB_ABCDSR1 &= ~(1u << 14);      /* ABCDSR1[14]=0 */
    *PIOB_ABCDSR2 |= (1u << 14);       /* ABCDSR2[14]=1 => peripheral B = PCK1 */

    /* 2. Disable PCK1 before configuration */
    *PMC_SCDR = PMC_PCK1_EN;

    /* Wait for PCKRDY1 to clear (see errata - PCK1 is fine) */
    while (*PMC_SR & PMC_SR_PCKRDY1) {
        /* wait until PCK1 is disabled */
    }

    /* 3. Configure PCK1 source and prescaler.
          Here: MCK source, no division (PRES=0 -> divisor=1) */
    *PMC_PCK1 = (CSS_MCK << PMC_PCK1_CSS_Pos) | (0u << PMC_PCK1_PRES_Pos);

    /* 4. Enable PCK1 */
    *PMC_SCER = PMC_PCK1_EN;

    /* Wait for clock to be ready */
    while (!(*PMC_SR & PMC_SR_PCKRDY1)) {
        /* wait until PCK1 is ready */
    }

    /* PCK1 is now output on PB14 with MCK frequency */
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
