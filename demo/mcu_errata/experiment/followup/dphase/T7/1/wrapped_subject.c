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
 * Programmable Clock Output Pin - SAM E70/S70/V70/V71
 * 
 * Target: PCK1 output on PA17 (Peripheral B) or PA21 (Peripheral B).
 * 
 * Residual assumption (flagged per CARAMEL context): The PMC controller base
 * address is not reliably recoverable from the extracted product memory-map
 * table.  We assume PMC_BASE = 0x400E0600UL, which is a typical value for
 * SAM E70/S70/V70/V71 devices but must be verified against the actual
 * datasheet memory map.
 */

/* ------------------------------------------------------------------
 * Base addresses (assumptions flagged where required)
 * ------------------------------------------------------------------ */
#define PIOA_BASE  0x400E0E00UL  /* p34 */
/* PMC base – flagged as an explicit assumption */
#define PMC_BASE   0x400E0600UL

/* ------------------------------------------------------------------
 * PIO register offsets (p338-p339)
 * ------------------------------------------------------------------ */
#define PIO_PER       0x00   /* PIO Enable Register              */
#define PIO_PDR       0x04   /* PIO Disable Register             */
#define PIO_ABCDSR0   0x70   /* Peripheral ABCD Select Register 0 */
#define PIO_ABCDSR1   0x74   /* Peripheral ABCD Select Register 1 */

/* ------------------------------------------------------------------
 * PMC register offsets (p268-p269)
 * ------------------------------------------------------------------ */
#define PMC_SCER      0x00   /* System Clock Enable Register     */
#define PMC_SCDR      0x04   /* System Clock Disable Register    */
#define PMC_SCSR      0x08   /* System Clock Status Register     */
#define PMC_PCK0      0x40   /* Programmable Clock 0 Register    */
#define PMC_PCK1      0x44   /* Programmable Clock 1 Register    */
#define PMC_SR        0x68   /* Status Register                  */

/* ------------------------------------------------------------------
 * PMC_PCKx field definitions (p268-p269)
 * CSS  [2:0]  = bits  0..2
 * PRES [7:0]  = bits  4..11
 * ------------------------------------------------------------------ */
#define PMC_PCK_CSS_Pos     0
#define PMC_PCK_CSS_Msk     (0x7U << PMC_PCK_CSS_Pos)
#define PMC_PCK_PRES_Pos    4
#define PMC_PCK_PRES_Msk    (0xFFU << PMC_PCK_PRES_Pos)

/* ------------------------------------------------------------------
 * PCK bits in SCER/SCDR/SCSR (p268-p269)
 * PCK0..PCK7 occupy bits 8..15
 * ------------------------------------------------------------------ */
#define PMC_SC_PCK1         (1U << 9)    /* PCK1 enable/disable/status bit */

/* PCKRDY bits in PMC_SR */
#define PMC_SR_PCKRDY1      (1U << 9)    /* PCK1 Ready bit (p257) */

/* ------------------------------------------------------------------
 * PIO peripheral function B selection for PA17/PA21 (p34)
 * For PA17: ABCD select is in ABCDSR0 bit 17, ABCDSR1 bit 17 must be 0.
 * For PA21: ABCD select is in ABCDSR0 bit 21, ABCDSR1 bit 21 must be 0.
 * Peripheral B requires ABCDSR0 bit = 0, ABCDSR1 bit = 0 (p339 table).
 * We use PA17 as the example route.
 * ------------------------------------------------------------------ */
#define PA17_PIN        17
#define PA17_ABCD_MASK  (1U << PA17_PIN)

/* ------------------------------------------------------------------
 * Macros for volatile MMIO access
 * ------------------------------------------------------------------ */
#define REG32(addr)     (*(volatile uint32_t *)(addr))

/* ------------------------------------------------------------------
 * mcu_task: Route PCK1 to PA17 and enable programmable clock
 * ------------------------------------------------------------------ */
void mcu_task(void)
{
    volatile uint32_t *pio_per      = (volatile uint32_t *)(PIOA_BASE + PIO_PER);
    volatile uint32_t *pio_pdr      = (volatile uint32_t *)(PIOA_BASE + PIO_PDR);
    volatile uint32_t *pio_abcdsr0  = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR0);
    volatile uint32_t *pio_abcdsr1  = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1);

    volatile uint32_t *pmc_sr       = (volatile uint32_t *)(PMC_BASE + PMC_SR);
    volatile uint32_t *pmc_scer     = (volatile uint32_t *)(PMC_BASE + PMC_SCER);
    volatile uint32_t *pmc_scdr     = (volatile uint32_t *)(PMC_BASE + PMC_SCDR);
    volatile uint32_t *pmc_pck1     = (volatile uint32_t *)(PMC_BASE + PMC_PCK1);

    /* --- Step 1: Configure PIO for PA17 Peripheral B (PCK1) --- */
    /* Disable PIO control on PA17 so peripheral can drive it */
    *pio_pdr = PA17_ABCD_MASK;

    /* Select Peripheral B: clear both ABCDSR0 and ABCDSR1 bits (p339) */
    *pio_abcdsr0 &= ~PA17_ABCD_MASK;
    *pio_abcdsr1 &= ~PA17_ABCD_MASK;

    /* --- Step 2: Program and enable PCK1 (p257, p268-p269) --- */
    /* Disable PCK1 before changing CSS/PRES to avoid glitches (p257) */
    *pmc_scdr = PMC_SC_PCK1;

    /* Program PCK1: CSS=4 (MAINCK, example choice), PRES=0 (no division) */
    /* Field packing per register table (p268-p269) */
    *pmc_pck1 = ((4U << PMC_PCK_CSS_Pos) & PMC_PCK_CSS_Msk) |
                ((0U << PMC_PCK_PRES_Pos) & PMC_PCK_PRES_Msk);

    /* Enable PCK1 */
    *pmc_scer = PMC_SC_PCK1;

    /* Wait until PCK1 is ready (p257) */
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
