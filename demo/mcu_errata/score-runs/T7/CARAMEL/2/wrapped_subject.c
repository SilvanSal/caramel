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

/* T7 - Programmable Clock Output Pin
 *
 * Routes PCK1 to a selectable external pin and enables the output.
 * Target: SAM E70/S70/V70/V71 (revision-A/B).
 *
 * Bound claims used (from CARAMEL context):
 *   PCK0/PCK2 erratum -> use PCK1      (p29)
 *   PMC_SCER/SCDR/SR  offsets 0x00/04/08, PCKx bits 8..15  (p268-269)
 *   PMC_PCKx base offset 0x40, CSS[2:0], PRES[7:0]          (p268-269)
 *   Disable PCKx before changing CSS/PRES; re-enable and wait
 *     for PCKRDYx                            (p257)
 *   PIO_PER/PDR/ABCDSR0/1  claim           (p338-339)
 *
 * Assumptions (values not provided by CARAMEL context):
 *   1) PMC base address = 0x400E0600 (typical for SAM E70/E70N)
 *   2) PIO base address  = 0x400E0E00 (PIOA, typical)
 *   3) Pin PA0 is used for PCK1, peripheral function C (PIO_ABCDSR0, bit 0-1)
 *   4) Clock source = MAIN_CLK (CSS=0) and divider PRES=0 (no division)
 *
 * The function writes the PIO multiplexer to route the peripheral PCK1 signal
 * to the selected pin, then enables the programmable clock inside the PMC.
 */

#include <stdint.h>

/* ---------- Base addresses (ASSUMPTION) ---------- */
#define PMC_BASE  0x400E0600UL
#define PIOA_BASE 0x400E0E00UL

/* ---------- PMC register offsets ---------- */
#define PMC_SCER_OFFSET  0x00UL
#define PMC_SCDR_OFFSET  0x04UL
#define PMC_SCSR_OFFSET  0x08UL
#define PMC_SR_OFFSET    0x68UL
#define PMC_PCK1_OFFSET  0x44UL  /* PCK0:0x40, PCK1:0x44, PCK2:0x48 */

/* ---------- PMC register masks ---------- */
#define PMC_SCER_PCK1    (1UL << 9)  /* PCK0=bit8, PCK1=bit9, ..., PCK7=bit15 */
#define PMC_SR_PCKRDY1   (1UL << 9)

/* ---------- PMC_PCKx bit-fields ---------- */
#define PMC_PCK_CSS_Pos   0U
#define PMC_PCK_CSS_Msk   (7UL << PMC_PCK_CSS_Pos)
#define PMC_PCK_PRES_Pos  4U
#define PMC_PCK_PRES_Msk  (0xFFUL << PMC_PCK_PRES_Pos)

/* CSS values */
#define PMC_PCK_CSS_MAIN_CLK   0UL
#define PMC_PCK_CSS_SLOW_CLK   1UL
#define PMC_PCK_CSS_PLLA_CLK   2UL
#define PMC_PCK_CSS_UPLL_CLK   3UL
#define PMC_PCK_CSS_MCK_CLK    4UL

/* ---------- PIO registers offset ---------- */
#define PIO_PER_OFFSET      0x00UL
#define PIO_PDR_OFFSET      0x04UL
#define PIO_ABCDSR0_OFFSET  0x70UL
#define PIO_ABCDSR1_OFFSET  0x74UL

/* ---------- Assumed pin assignment (ASSUMPTION) ---------- *
 *  Pin:    PA0
 *  Signal: PCK1 (peripheral C)
 *  PIO_ABCDSR0 bit[1:0] for PA0  --> 0b11 selects Peripheral C
 *  PIO_ABCDSR1 will be 0.
 * -------------------------------------------------------- */
#define PIO_PCK1_PIN        (1UL << 0)
#define PIO_ABCDSR0_PA0_C   (3UL << 0)  /* bits[1:0] = 11 */

static void busy_wait(volatile uint32_t delay) {
    while (delay--) {
        /* prevent compiler removal */
        __asm__ volatile("nop");
    }
}

void mcu_task(void) {
    volatile uint32_t *pmc_scer   = (volatile uint32_t *)(PMC_BASE + PMC_SCER_OFFSET);
    volatile uint32_t *pmc_scdr   = (volatile uint32_t *)(PMC_BASE + PMC_SCDR_OFFSET);
    volatile uint32_t *pmc_sr     = (volatile uint32_t *)(PMC_BASE + PMC_SR_OFFSET);
    volatile uint32_t *pmc_pck1   = (volatile uint32_t *)(PMC_BASE + PMC_PCK1_OFFSET);

    volatile uint32_t *pio_per     = (volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET);
    volatile uint32_t *pio_pdr     = (volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile uint32_t *pio_abcdsr0 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR0_OFFSET);
    volatile uint32_t *pio_abcdsr1 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET);

    /* 1. Configure pin multiplexer for PCK1 (PA0, Peripheral C) */
    *pio_pdr = PIO_PCK1_PIN;                     /* Disable PIO control */
    *pio_abcdsr1 &= ~(3UL << 0);                 /* Clear two LSBs */
    *pio_abcdsr0 |= PIO_ABCDSR0_PA0_C;           /* Select Peripheral C on PA0 */
    *pio_per = PIO_PCK1_PIN;                     /* Enable PIO control (now routed to peripheral) */

    /* 2. Disable PCK1 before programming CSS/PRES (no glitch prevention) */
    *pmc_scdr = PMC_SCER_PCK1;

    /* 3. Select clock source (MAIN_CLK) and no divider (PRES=0) */
    *pmc_pck1 = (PMC_PCK_CSS_MAIN_CLK & PMC_PCK_CSS_Msk) |
                (0UL & PMC_PCK_PRES_Msk);

    /* 4. Enable PCK1 */
    *pmc_scer = PMC_SCER_PCK1;

    /* 5. Wait for PCKRDY1 flag indicating clock is active */
    while (!(*pmc_sr & PMC_SR_PCKRDY1)) {
        /* spin */
    }

    /* (Optional) brief settling delay */
    busy_wait(1000);

    /* At this point PCK1 is running on the selected external pin. */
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
