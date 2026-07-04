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

#define PMC_BASE      0x400E0600u
#define PIOC_BASE     0x400E1000u

/* PMC registers */
#define PMC_SCER      (*(volatile uint32_t *)(PMC_BASE + 0x0000u))
#define PMC_SCDR      (*(volatile uint32_t *)(PMC_BASE + 0x0004u))
#define PMC_SCSR      (*(volatile uint32_t *)(PMC_BASE + 0x0008u))
#define PMC_PCK1      (*(volatile uint32_t *)(PMC_BASE + 0x0040u))
#define PMC_SR        (*(volatile uint32_t *)(PMC_BASE + 0x0068u))
#define PMC_WPMR      (*(volatile uint32_t *)(PMC_BASE + 0x00E4u))

/* PIO registers */
#define PIO_WPMR      (*(volatile uint32_t *)(PIOC_BASE + 0x00E4u))
#define PIO_PER       (*(volatile uint32_t *)(PIOC_BASE + 0x0000u))
#define PIO_PDR       (*(volatile uint32_t *)(PIOC_BASE + 0x0004u))
#define PIO_ABCDSR1   (*(volatile uint32_t *)(PIOC_BASE + 0x0070u))
#define PIO_ABCDSR2   (*(volatile uint32_t *)(PIOC_BASE + 0x0074u))

/* Bit definitions */
#define PMC_WPMR_WPKEY     0x504D4301u
#define PMC_WPMR_WPEN      0x00000001u

#define PIO_WPMR_WPKEY     0x50494F00u
#define PIO_WPMR_WPEN      0x00000001u

#define PMC_SCER_PCK1      (1u << 9)
#define PMC_SCDR_PCK1      (1u << 9)
#define PMC_SR_PCKRDY1     (1u << 9)

#define PMC_PCK1_CSS_MCK   0x00000004u
#define PMC_PCK1_PRES(x)   ((uint32_t)(x) << 4)

/* PCK1 is on PIOC pin PC15, peripheral C */
#define PIOC_P15_PERIPH_C  0x00000002u  /* ABCD2=1, ABCD1=0 */

void mcu_task(void)
{
    /* Disable write protection for PMC */
    PMC_WPMR = PMC_WPMR_WPKEY | PMC_WPMR_WPEN;

    /* Disable write protection for PIOC */
    PIO_WPMR = PIO_WPMR_WPKEY | PIO_WPMR_WPEN;

    /* Configure PIOC PC15 as PCK1 (Peripheral C) */
    PIO_ABCDSR1 &= ~(1u << 15);
    PIO_ABCDSR2 |= (1u << 15);
    PIO_PER |= (1u << 15);

    /* Disable PCK1 before configuring */
    PMC_SCDR = PMC_SCER_PCK1;

    /* Configure PCK1: source MCK, divider 1 (no division) */
    PMC_PCK1 = PMC_PCK1_CSS_MCK | PMC_PCK1_PRES(0);

    /* Enable PCK1 */
    PMC_SCER = PMC_SCER_PCK1;

    /* Wait until PCK1 is ready */
    while (!(PMC_SR & PMC_SR_PCKRDY1)) { }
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
