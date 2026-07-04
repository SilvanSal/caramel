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
#define PMC_BASE       0x400E0600UL
#define PIOA_BASE      0x400E0E00UL

/* PMC register offsets */
#define PMC_SCER_OFF   0x0000
#define PMC_SCDR_OFF   0x0004
#define PMC_SCSR_OFF   0x0008
#define PMC_PCK_OFF(x) (0x0040 + ((x) * 0x04))
#define PMC_SR_OFF     0x0068

/* PIO register offsets */
#define PIO_PER_OFF    0x0000
#define PIO_PDR_OFF    0x0004
#define PIO_ABCDSR1_OFF 0x0070
#define PIO_ABCDSR2_OFF 0x0074

/* Bit positions */
#define PCK0    (1u << 8)
#define PCK1    (1u << 9)
#define PCK2    (1u << 10)
#define PCKRDY1 (1u << 9)

/* PMC_PCK register fields */
#define CSS_PLLACK  (3u << 0)
#define PRES(x)     (((x) - 1) << 4)
#define PCK_EN      0u

/* We use PCK1 per errata; output on PB0 */
#define PCK_OUT_PIO_BASE PIOB_BASE
#define PCK_OUT_PIN      0ul

/* PIO peripheral select: PB0 PCK1 is Peripheral B */
#define PIOB_PCKB_BIT 0ul
#define PIOB_ABCDSR1_MASK (1ul << PIOB_PCKB_BIT)

/* Check base */
#define PIOB_BASE (PIOA_BASE + 0x0200)

/* MMIO access helpers */
#define MMIO32(addr) (*(volatile uint32_t *)(addr))

void mcu_task(void)
{
    uint32_t reg;

    /* Disable PCK1 before configuration */
    MMIO32(PMC_BASE + PMC_SCDR_OFF) = PCK1;

    /* Wait for PCK1 to be disabled */
    while (MMIO32(PMC_BASE + PMC_SR_OFF) & PCKRDY1);

    /* Configure PCK1: source PLLACK, prescaler 1, enable */
    reg = CSS_PLLACK | PRES(1);
    MMIO32(PMC_BASE + PMC_PCK_OFF(1)) = reg;

    /* Configure PB0 as PCK1 peripheral */
    /* Disable PIO mode */
    MMIO32(PIOB_BASE + PIO_PER_OFF) = (1ul << PCK_OUT_PIN);
    /* Not writing PIO_PDR - we keep as peripheral by clearing ABCD? 
       Actually we need to set ABCD select for peripheral B */
    /* Peripheral select registers:
       PIO_ABCDSR1 selects between A/B (0 -> A, 1 -> B)
       PIO_ABCDSR2 selects between C/D (0 -> C, 1 -> D)
       PCK1 on PB0 is Peripheral B */
    /* Clear ABCD2 bit */
    MMIO32(PIOB_BASE + PIO_ABCDSR2_OFF) = 0;
    /* Set ABCD1 bit */
    MMIO32(PIOB_BASE + PIO_ABCDSR1_OFF) = PIOB_ABCDSR1_MASK;
    /* Disable PIO control: write to PIO_PDR */
    MMIO32(PIOB_BASE + PIO_PDR_OFF) = (1ul << PCK_OUT_PIN);

    /* Enable PCK1 */
    MMIO32(PMC_BASE + PMC_SCER_OFF) = PCK1;

    /* Wait for PCK1 ready */
    while (!(MMIO32(PMC_BASE + PMC_SR_OFF) & PCKRDY1));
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
