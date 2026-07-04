#define PMC_BASE            0x400E0600u
#define PMC_SCER            (PMC_BASE + 0x00u)
#define PMC_PCK_BASE        (PMC_BASE + 0x40u)
#define PMC_PCK_OFFSET      0x20u
#define PMC_PCK0            (PMC_PCK_BASE)
#define PMC_PCK1            (PMC_PCK_BASE + PMC_PCK_OFFSET)
#define PMC_PCK2            (PMC_PCK_BASE + 2u * PMC_PCK_OFFSET)

#define PMC_SCER_PCK0       (1u << 8)
#define PMC_SCER_PCK1       (1u << 9)
#define PMC_SCER_PCK2       (1u << 10)

#define PMC_PCK_CSS_PLA     (4u << 0)
#define PMC_PCK_PRES_MASK   (0x7u << 4)
#define PMC_PCK_PRES_DIV1   (0u << 4)
#define PMC_PCK_PRES_DIV2   (1u << 4)
#define PMC_PCK_PRES_DIV4   (2u << 4)
#define PMC_PCK_PRES_DIV8   (3u << 4)
#define PMC_PCK_PRES_DIV16  (4u << 4)
#define PMC_PCK_PRES_DIV32  (5u << 4)
#define PMC_PCK_PRES_DIV64  (6u << 4)

#define PIO_BASE            0x400E0E00u
#define PIO_ABCDSR1_OFFSET  0x6Cu
#define PIO_ABCDSR2_OFFSET  0x70u
#define PIO_PDR_OFFSET      0x04u

#define PIOA_BASE           (PIO_BASE)
#define PIOB_BASE           (PIO_BASE + 0x200u)
#define PIOC_BASE           (PIO_BASE + 0x400u)
#define PIOD_BASE           (PIO_BASE + 0x600u)

static void route_pck_to_pin(volatile unsigned int *pio_base, unsigned int pin_mask, unsigned int pck_line) {
    volatile unsigned int *pio_pdr   = (volatile unsigned int *)((unsigned char *)pio_base + PIO_PDR_OFFSET);
    volatile unsigned int *pio_abcdsr1 = (volatile unsigned int *)((unsigned char *)pio_base + PIO_ABCDSR1_OFFSET);
    volatile unsigned int *pio_abcdsr2 = (volatile unsigned int *)((unsigned char *)pio_base + PIO_ABCDSR2_OFFSET);

    *pio_pdr = pin_mask;

    /* PCK peripheral function is mux B (ABCDSR1=1, ABCDSR2=0) */
    *pio_abcdsr1 |= pin_mask;
    *pio_abcdsr2 &= ~pin_mask;
}

void mcu_task(void) {
    volatile unsigned int *pmc_scer  = (volatile unsigned int *)PMC_SCER;
    volatile unsigned int *pmc_pck1  = (volatile unsigned int *)PMC_PCK1;

    /* Route PCK1 to PB1 */
    route_pck_to_pin((volatile unsigned int *)PIOB_BASE, (1u << 1), 1);

    /* Configure PCK1: PLA clock source, no divider */
    *pmc_pck1 = PMC_PCK_CSS_PLA | PMC_PCK_PRES_DIV1;

    /* Enable PCK1 clock in PMC */
    *pmc_scer = PMC_SCER_PCK1;
}
