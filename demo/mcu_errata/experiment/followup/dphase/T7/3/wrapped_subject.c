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

/**
 * T7 - Programmable Clock Output Pin
 *
 * Routes PCK1 to an external pin (PA17 or PA21, Peripheral B) and enables the
 * programmable clock via the Power Management Controller (PMC).
 *
 * Implementation targets SAM E70/S70/V70/V71 revision-A/B.
 *
 * References to datasheet pages follow the CARAMEL context packet annotations.
 */

/* --- Base Addresses --- */
/* ASSUMPTION: PMC base address is not reliably recoverable from the provided
 * memory-map table extracts. The value 0x400E0600 is chosen based on common
 * SAM E70/S70/V70/V71 documentation. */
#define PMC_BASE        0x400E0600u
/* PIOA base address is documented in the memory map but not repeated in the
 * bound claims; using standard value. */
#define PIOA_BASE       0x400E0E00u

/* --- PIO Register Offsets (p338-p339) --- */
#define PIO_PER_OFFSET      0x0000u  /* PIO Enable Register */
#define PIO_PDR_OFFSET      0x0004u  /* PIO Disable Register */
#define PIO_ABCDSR1_OFFSET  0x0070u  /* Peripheral ABCD Select Register 1 (bits 32..63) */
#define PIO_ABCDSR0_OFFSET  0x006Cu  /* Peripheral ABCD Select Register 0 (bits 0..31) */

/* --- PMC Register Offsets (p268-p269) --- */
#define PMC_SCER_OFFSET     0x0000u  /* System Clock Enable Register */
#define PMC_CDR_OFFSET      0x0004u  /* System Clock Disable Register */
#define PMC_SR_OFFSET       0x0008u  /* Status Register */
#define PMC_PCK0_OFFSET     0x0040u  /* Programmable Clock 0 Register (base of PCK array) */
/* PCK1 is the second register in the PCK array (offset 0x0044) */
#define PMC_PCK1_OFFSET     0x0044u

/* --- PMC PCKx register fields (p268-p269) --- */
#define PMC_PCK_CSS_MASK    0x00000007u  /* Clock Source Selection [2:0] */
#define PMC_PCK_CSS_SHIFT   0
#define PMC_PCK_PRES_MASK   0x0000FF00u  /* Prescaler [7:0] */
#define PMC_PCK_PRES_SHIFT  8
#define PMC_PCK_CSS_SLOW_CLK  0u  /* Slow clock selected */
/* ASSUMPTION: Selecting slow clock as default source for a simple clock output.
 * The task does not specify frequency requirements; slow clock (SLCK) is always
 * available and minimizes dependencies. */

/* --- PMC State bits (p257, p268-p269) --- */
#define PMC_SR_PCKRDY1_SHIFT  9u  /* PCK1 Ready (bit 9 in PMC_SR) */
#define PMC_SCER_PCK1_SHIFT   9u  /* PCK1 Enable bit in SCER (bit 9) */
#define PMC_CDR_PCK1_SHIFT    9u  /* PCK1 Disable bit in CDR (bit 9) */

/* --- PIO Pin Selection --- */
/* PCK1 output is available on PA17 and PA21, both as Peripheral B (p34).
 * We choose PA17. Its PIO index is 17; for Peripheral B both ABCD bits are 1
 * (see Table 32-4 and related pin tables: A=0, B=1, C=2, D=3). */
#define PA17_INDEX          17u
/* Peripheral B -> ABCD select value = 1 */
#define PERIPH_B_VAL        1u

/* Helper macro to write to a MMIO register */
#define MMIO_WRITE(addr, val) (*(volatile unsigned int *)(addr) = (val))
/* Helper macro to read from a MMIO register */
#define MMIO_READ(addr)       (*(volatile unsigned int *)(addr))

/* Helper to wait for a bit in a register; simple polling loop */
static inline void wait_for_bit_set(volatile unsigned int *reg, unsigned int bit_mask) {
    while ((MMIO_READ(reg) & bit_mask) == 0) {
        /* spin */
    }
}

/* Converts a pin index and peripheral selection to ABCD register writes.
 * For index<32, we use PIO_ABCDSR0; for index>=32, PIO_ABCDSR1.
 * Each pin uses 2 bits: bit[1:0] = (index*2+1 : index*2). */
static inline void pio_set_peripheral(unsigned int base, unsigned int index, unsigned int periph_value) {
    volatile unsigned int *abcdsr;
    unsigned int shift;

    if (index < 32u) {
        abcdsr = (volatile unsigned int *)(base + PIO_ABCDSR0_OFFSET);
        shift = index * 2u;
    } else {
        abcdsr = (volatile unsigned int *)(base + PIO_ABCDSR1_OFFSET);
        shift = (index - 32u) * 2u;
    }

    unsigned int tmp = MMIO_READ(abcdsr);
    tmp &= ~(0x3u << shift);           /* Clear two bits for this pin */
    tmp |= (periph_value & 0x3u) << shift;
    MMIO_WRITE(abcdsr, tmp);
}

/**
 * mcu_task - Route PCK1 to PA17 and enable the programmable clock.
 *
 * Per the errata (p29), PCK0 and PCK2 must not be used; PCK1 is safe.
 * The clock controller requires disabling PCKx before changing source/prescaler
 * and then re-enabling with a wait for PCKRDY (p257).
 */
void mcu_task(void) {
    volatile unsigned int *pioa_per = (volatile unsigned int *)(PIOA_BASE + PIO_PER_OFFSET);
    volatile unsigned int *pioa_pdr = (volatile unsigned int *)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile unsigned int *pmc_scer = (volatile unsigned int *)(PMC_BASE + PMC_SCER_OFFSET);
    volatile unsigned int *pmc_cdr  = (volatile unsigned int *)(PMC_BASE + PMC_CDR_OFFSET);
    volatile unsigned int *pmc_sr   = (volatile unsigned int *)(PMC_BASE + PMC_SR_OFFSET);
    volatile unsigned int *pmc_pck1 = (volatile unsigned int *)(PMC_BASE + PMC_PCK1_OFFSET);

    /* --- Pin Mux: assign PA17 to Peripheral B (PCK1) --- */
    /* First, disable PIO control on PA17 to hand it to the peripheral (p338). */
    MMIO_WRITE(pioa_pdr, (1u << PA17_INDEX));

    /* Select Peripheral B for PA17 (ABCD select bits = 01) (p34). */
    pio_set_peripheral(PIOA_BASE, PA17_INDEX, PERIPH_B_VAL);

    /* --- Programmable Clock Configuration (PCK1) --- */
    /**
     * 1. Disable PCK1 (p257: no glitch prevention, must disable before changing).
     *    Write to the System Clock Disable Register (p268).
     */
    MMIO_WRITE(pmc_cdr, (1u << PMC_CDR_PCK1_SHIFT));

    /* 2. Configure PMC_PCK1 with Clock Source Selection = Slow Clock,
     *    and Prescaler = 0 (divide by 1, giving slow clock frequency on output).
     *    PRES field at bits [15:8]; CSS field at bits [2:0] (p268-p269). */
    unsigned int pck1_cfg = 0;
    pck1_cfg |= (PMC_PCK_CSS_SLOW_CLK << PMC_PCK_CSS_SHIFT);
    /* PRES = 0 (divide by 1) */
    pck1_cfg |= (0u << PMC_PCK_PRES_SHIFT);
    MMIO_WRITE(pmc_pck1, pck1_cfg);

    /* 3. Re-enable PCK1 via the System Clock Enable Register (p268). */
    MMIO_WRITE(pmc_scer, (1u << PMC_SCER_PCK1_SHIFT));

    /* 4. Wait until PCK1 is ready (PMC_SR.PCKRDY1, bit 9) (p257, p269). */
    wait_for_bit_set(pmc_sr, (1u << PMC_SR_PCKRDY1_SHIFT));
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
