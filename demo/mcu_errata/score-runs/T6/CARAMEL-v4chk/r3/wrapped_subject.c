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
 * Base addresses from product memory map (p51)
 * -------------------------------------------------------------------------- */
#define TWIHS0_BASE     0x40018000u
/* PIOA base address: explicit assumption. Memory-map table columns could
 * not be reliably aligned during extraction; we choose the conventional
 * SAM E70 value for PIOA. See coverage note in CARAMEL context.
 */
#define PIOA_BASE       0x400E0E00u

/* --------------------------------------------------------------------------
 * TWIHS register offsets (p1094-p1096)
 * -------------------------------------------------------------------------- */
#define TWIHS_CR_OFFSET   0x0000u  /* Write-only control register */
#define TWIHS_CR_CLEAR    (1u << 15)
#define TWIHS_CR_SWRST   (1u << 7)
#define TWIHS_CR_MSDIS   (1u << 3)
#define TWIHS_CR_MSEN    (1u << 2)

/* --------------------------------------------------------------------------
 * PIO controller register offsets (p338-p339)
 * -------------------------------------------------------------------------- */
#define PIO_PER_OFFSET    0x0000u  /* PIO Enable Register  - 1: PIO controls line */
#define PIO_PDR_OFFSET    0x0004u  /* PIO Disable Register - 1: peripheral controls line */
#define PIO_OER_OFFSET    0x0010u  /* Output Enable Register */
#define PIO_SODR_OFFSET   0x0030u  /* Set Output Data Register */
#define PIO_CODR_OFFSET   0x0034u  /* Clear Output Data Register */
#define PIO_ABCDSR1_OFFSET 0x0070u /* Peripheral Select 1 */
#define PIO_ABCDSR0_OFFSET 0x006Cu /* Peripheral Select 0 */

/* TWIHS0 pins on PIOA (p37):
 * TWCK0 = PA4, Peripheral function A
 * TWD0  = PA3, Peripheral function A
 */
#define TWCK0_PIN         4u
#define TWD0_PIN          3u
#define PIO_TWCK0_MASK    (1u << TWCK0_PIN)
#define PIO_TWD0_MASK     (1u << TWD0_PIN)

/* Peripheral function A: both ABCD select bits set to 0 */
#define ABCD_FUNC_A_MASK  0u

/* --------------------------------------------------------------------------
 * Helper: simple delay loop for bus-recovery clock stretching.
 * No timing guarantees are given; this is just a coarse delay.
 * -------------------------------------------------------------------------- */
static void short_delay(void) {
    volatile uint32_t cnt;
    for (cnt = 0u; cnt < 2000u; ++cnt) {
        asm volatile ("" ::: "memory");
    }
}

/* --------------------------------------------------------------------------
 * mcu_task – TWIHS0 bus recovery for revision-A silicon
 *
 * Procedure (bindings from bound claims):
 *  1. Do not rely on TWIHS_CR.CLEAR while bus is busy.
 *     Disable master mode and issue a software reset (SWRST) to ensure
 *     the internal state machine is clean.
 *  2. Reconfigure TWCK0 (PA4) as a GPIO output controlled by the PIO
 *     controller (PIO_PER), enable its output driver (PIO_OER), and
 *     generate nine software clock pulses via SODR/CODR to free a stuck
 *     slave that may be holding SCL low.
 *  3. Restore TWCK0 to peripheral function A so that TWIHS0 can use it.
 *     Note: TWD0 (PA3) stays under peripheral control throughout the
 *     recovery; we only toggle the clock line.
 *  4. Re-enable TWIHS0 master mode (MSEN).
 *  The original TWIHS_SR (busy) check is omitted here because the caller
 *  (external context) already knows the bus is stuck. If desired the
 *  function could be extended to read TWIHS0_SR, but the task specification
 *  asks only for the recovery routine.
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    volatile uint32_t * const twihs0_cr   = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t * const pioa_per    = (volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET);
    volatile uint32_t * const pioa_pdr    = (volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile uint32_t * const pioa_oer    = (volatile uint32_t *)(PIOA_BASE + PIO_OER_OFFSET);
    volatile uint32_t * const pioa_odr    = (volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET); /* reuse SODR as output clear in sequence? Use SODR/CODR pair */
    volatile uint32_t * const pioa_sodr   = (volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET);
    volatile uint32_t * const pioa_codr   = (volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFFSET);
    volatile uint32_t * const pioa_abcdsr0 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR0_OFFSET);
    volatile uint32_t * const pioa_abcdsr1 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET);
    uint32_t ix;

    /* --- Step 1: Reset TWIHS0 without relying on CLEAR -----------------------------------
     * Disable master mode and issue software reset. The context packet notes that CLEAR
     * is not reliable when the bus is busy, so we avoid using it entirely.
     */
    *twihs0_cr = TWIHS_CR_MSDIS;   /* Disable master mode */
    short_delay();
    *twihs0_cr = TWIHS_CR_SWRST;   /* Software reset the controller */
    short_delay();

    /* --- Step 2: Take control of TWCK0 (PA4) as GPIO output -------------------------------
     * - PIO_PER assigns the line to the PIO controller (overrides peripheral).
     * - PIO_OER enables the output driver so we can drive the clock line.
     * - PIO_ABCDSR selects function A (both bits 0) – required before PDR switches it back.
     *   We just clear the relevant bits in ABCDSR for PA4.
     */
    *pioa_per = PIO_TWCK0_MASK;   /* PIO controls PA4 */
    /* Ensure function A is selected for PA4: clear bits in both SRs */
    /* Read-modify-write is safe because no other core is touching the registers */
    *pioa_abcdsr0 &= ~PIO_TWCK0_MASK;
    *pioa_abcdsr1 &= ~PIO_TWCK0_MASK;
    *pioa_oer  = PIO_TWCK0_MASK;   /* Enable output driver for PA4 */

    /* --- Step 3: Generate nine clock pulses on SCL ---------------------------------------
     * Iterate 9 times: set SCL high, delay, set SCL low, delay.
     * This releases a slave that may be stretching the clock.
     */
    for (ix = 0u; ix < 9u; ++ix) {
        *pioa_sodr = PIO_TWCK0_MASK;   /* Set PA4 high */
        short_delay();
        *pioa_codr = PIO_TWCK0_MASK;   /* Clear PA4 low */
        short_delay();
    }
    /* Leave clock high so that a following start condition is clean */
    *pioa_sodr = PIO_TWCK0_MASK;
    short_delay();

    /* --- Step 4: Return TWCK0 to peripheral control --------------------------------------
     * - PIO_PDR hands the line back to the selected peripheral (TWIHS0).
     * - The current function A remains selected (already set above).
     * - The output driver can be left enabled; the peripheral will override it
     *   but it's safer to disable the PIO output driver first.
     */
    *pioa_oer  = 0u;                 /* Disable all PIOA output drivers; TWIHS0 will control later */
    *pioa_pdr  = PIO_TWCK0_MASK;     /* Hand back PA4 to peripheral */
    short_delay();

    /* --- Step 5: Re-enable TWIHS0 master mode -------------------------------------------- */
    *twihs0_cr = TWIHS_CR_MSEN;

    /* Optional: clear any stale flags after reset */
    /* (not strictly required per the task, but harmless) */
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
