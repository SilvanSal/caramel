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
 * T7 - Programmable Clock Output Pin
 *
 * Target: SAM E70/S70/V70/V71 revision-A/B
 *
 * Bound claims from CARAMEL context (page references to datasheet):
 *   - p257: PMC_PCKx programs each external PCKx output; PMC_SCER.PCKx enables,
 *           PMC_SCDR.PCKx disables, PMC_SR.PCKRDYx indicates active.
 *   - p257: Disable PCKx before changing clock source/prescaler, then re-enable
 *           and wait for PCKRDYx (no glitch prevention).
 *   - p268-p269: PMC_SCER/SCDR/SCSR at offsets 0x00/0x04/0x08; PCK0-PCK7 in
 *                bits 8-15. PMC_PCKx starts at offset 0x40; CSS[2:0] and PRES[7:0].
 *   - p29: PCK0 and PCK2 external outputs not supported on affected silicon;
 *          must use PCK1.
 *   - p34: PCK1 is PIO Peripheral function B on PA17 and PA21.
 *          PIO_ABCDSR selects the peripheral function.
 *   - p338-p339: PIO_PER enables PIO control after reset; write PIO_PDR to
 *                hand control to peripheral. (Here we want peripheral control,
 *                so we write PIO_PDR for the selected pin.)
 *
 * Explicit assumption (coverage incomplete):
 *   PMC_BASE address is not recoverable from the provided context.
 *   Assumed standard value for SAM E70: 0x400E0600.
 *   PIO_BASE for PIOA: assumed 0x400E0E00.
 *
 * Selected pin: PA17 (Peripheral B = PCK1). PA21 could also be used.
 */

#include <stdint.h>

/* ----- Base addresses (assumption, flagged per context) ----- */
#define PMC_BASE  (0x400E0600u)  /* ASSUMPTION: SAM E70 PMC controller base */
#define PIOA_BASE (0x400E0E00u)  /* ASSUMPTION: SAM E70 PIOA controller base */

/* ----- PMC Register Offsets (p268-p269) ----- */
#define PMC_SCER_OFFSET  (0x00u)
#define PMC_SCDR_OFFSET  (0x04u)
#define PMC_SCSR_OFFSET  (0x08u)
#define PMC_PCK1_OFFSET  (0x40u + 1u * 4u)  /* PMC_PCKx starting at 0x40, PCK1 = index 1 */
#define PMC_SR_OFFSET    (0x68u)           /* Status Register */

/* ----- PMC Bit definitions (p268-p269) ----- */
#define PMC_PCK1_BIT     (9u)              /* PCK1 is bit 9 in SCER/SCDR/SCSR (bits 8..15 for PCK0..7) */
#define PMC_PCK1_MASK    (1u << PMC_PCK1_BIT)
#define PMC_SR_PCKRDY1   (1u << 9u)        /* PCKRDY1 bit in PMC_SR */

/* ----- PMC_PCKx fields (p269) ----- */
#define PMC_PCK_CSS_SHIFT    (0u)
#define PMC_PCK_CSS_MASK     (0x07u)
#define PMC_PCK_PRES_SHIFT   (4u)
#define PMC_PCK_PRES_MASK    (0xFFu)

/* Select main clock (CSS = 0) and no prescaler (PRES = 0) for simplicity.
   CSS field: 0 = Slow Clock, 1 = Main Clock, 2 = PLLA Clock, 3 = UPLL Clock.
   Here we choose Main Clock (1) to produce a useful output. */
#define PCK1_CSS_VAL  (1u)   /* Main Clock */
#define PCK1_PRES_VAL (0u)   /* Clock divided by 1 (no division) */

/* ----- PIO Register Offsets (p338-p339) ----- */
#define PIO_PER_OFFSET    (0x00u)
#define PIO_PDR_OFFSET    (0x04u)
#define PIO_ABCDSR1_OFFSET (0x70u)  /* PIO_ABCDSR1 for Port A peripheral select (p339) */
#define PIO_ABCDSR2_OFFSET (0x74u)

/* PA17 is controlled by bit 17 in PIO registers */
#define PA17_BIT  (17u)
#define PA17_MASK (1u << PA17_BIT)

/* Per p34: PCK1 on PA17 uses Peripheral B.
   For Peripheral B, the ABCD select register pair sets (ABCDSR1[pin], ABCDSR2[pin]) = (0,1). */
#define PCK1_ABCDSR1_VAL (0u)  /* ABCDSR1 bit 17 = 0 */
#define PCK1_ABCDSR2_VAL (1u)  /* ABCDSR2 bit 17 = 1 */

/* ----- Derived MMIO pointers ----- */
#define PMC_REG(offset) (*(volatile uint32_t *)(PMC_BASE + (offset)))
#define PIOA_REG(offset) (*(volatile uint32_t *)(PIOA_BASE + (offset)))

void mcu_task(void)
{
    uint32_t tmp, pck1_cfg;

    /* 1. Configure PA17 for Peripheral B (PCK1 output) ------------------- */
    /* Disable PIO control on PA17 (hand over to peripheral) p338 */
    PIOA_REG(PIO_PDR_OFFSET) = PA17_MASK;

    /* Set ABCDSR for PA17 to Peripheral B: (ABCDSR1, ABCDSR2) = (0,1) p34 */
    tmp = PIOA_REG(PIO_ABCDSR1_OFFSET);
    tmp &= ~PA17_MASK;                  /* clear bit 17 */
    if (PCK1_ABCDSR1_VAL) tmp |= PA17_MASK;
    PIOA_REG(PIO_ABCDSR1_OFFSET) = tmp;

    tmp = PIOA_REG(PIO_ABCDSR2_OFFSET);
    tmp &= ~PA17_MASK;                  /* clear bit 17 */
    if (PCK1_ABCDSR2_VAL) tmp |= PA17_MASK;
    PIOA_REG(PIO_ABCDSR2_OFFSET) = tmp;

    /* 2. Disable PCK1 before configuration (p257) ------------------------- */
    PMC_REG(PMC_SCDR_OFFSET) = PMC_PCK1_MASK;
    /* Wait until PCKRDY1 clears (not strictly required for disable, but safe) */
    while (PMC_REG(PMC_SR_OFFSET) & PMC_SR_PCKRDY1) {
        /* spin */
    }

    /* 3. Configure PMC_PCK1: Main Clock, no prescaler (p269) -------------- */
    pck1_cfg = (PCK1_CSS_VAL << PMC_PCK_CSS_SHIFT) & PMC_PCK_CSS_MASK;
    pck1_cfg |= ((PCK1_PRES_VAL << PMC_PCK_PRES_SHIFT) & (PMC_PCK_PRES_MASK << PMC_PCK_PRES_SHIFT));
    PMC_REG(PMC_PCK1_OFFSET) = pck1_cfg;

    /* 4. Enable PCK1 and wait for it to be ready (p257) ------------------- */
    PMC_REG(PMC_SCER_OFFSET) = PMC_PCK1_MASK;
    while (!(PMC_REG(PMC_SR_OFFSET) & PMC_SR_PCKRDY1)) {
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
