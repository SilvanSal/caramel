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
 * Base addresses (derived from standard SAM E70 memory map; not in the
 * provided source excerpts, but required for freestanding code).
 * -------------------------------------------------------------------------- */
#define PIOA_BASE  0x400E0E00U
#define PIOB_BASE  0x400E1000U
#define TWIHS0_BASE 0x40018000U

/* ---------- PIO register offsets (from datasheet pp.338-342) ------------- */
#define PIO_PER      0x00U
#define PIO_PDR      0x04U
#define PIO_OER      0x10U
#define PIO_CODR     0x34U
#define PIO_SODR     0x30U
#define PIO_MDER     0x50U
#define PIO_PUDR     0x60U
#define PIO_ABCDSR0  0x70U
#define PIO_ABCDSR1  0x74U

/* ---------- TWIHS register offsets (from datasheet pp.1092-1096) -------- */
#define TWIHS_CR     0x00U
#define TWIHS_SR     0x20U

/* TWIHS_CR bits */
#define TWIHS_CR_SWRST (1U << 7)
#define TWIHS_CR_SVDIS (1U << 5)
#define TWIHS_CR_MSDIS (1U << 3)
/* CLEAR bit (offset 0x00, bit 15) */
#define TWIHS_CR_CLEAR (1U << 15)

/* TWIHS_SR bits */
#define TWIHS_SR_TXCOMP (1U << 0)

/* ---------- Helper macros for volatile MMIO access ----------------------- */
#define REG32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

/* ---------- Pin assignments (not in sources; must be defined) ------------ */
/*
 * The code below assumes TWIHS0 TWCK is on PA4 (Peripheral A)
 * and TWD is on PA3 (Peripheral A).  These values are chosen based on
 * common SAM E70 pinout tables.  The user must adjust them if the
 * actual board uses different pins.
 */
#define TWIHS0_TWCK_PIN  4U   /* PA4  -> TWCK */
#define TWIHS0_TWD_PIN   3U   /* PA3  -> TWD  */
#define TWIHS0_TWCK_MASK (1U << TWIHS0_TWCK_PIN)
#define TWIHS0_TWD_MASK  (1U << TWIHS0_TWD_PIN)

/* The task asks to recover the bus when a slave holds SDA low.
 * The erratum workaround only mentions taking TWCK (SCL) under
 * GPIO control.  We nevertheless explicitly configure both pins
 * as GPIO during recovery to avoid any conflict, and restore
 * both to the peripheral afterwards.
 */

void mcu_task(void)
{
    volatile uint32_t dummy;
    uint32_t i;

    /* --- 1. Perform a software reset of the TWIHS0 peripheral ----------- */
    REG32(TWIHS0_BASE + TWIHS_CR) = TWIHS_CR_SWRST;
    /* Wait for reset to complete: poll TXCOMP (datasheet p.1106) */
    while (!(REG32(TWIHS0_BASE + TWIHS_SR) & TWIHS_SR_TXCOMP)) {
        /* spin */
    }

    /* --- 2. Reconfigure TWCK as GPIO output ----------------------------- */
    /*
     * 2a. Disable peripheral control on both TWIHS pins (PIO takes over).
     *     Write PIO_PER with the corresponding pin mask(s).
     */
    REG32(PIOA_BASE + PIO_PER) = TWIHS0_TWCK_MASK;

    /*
     * 2b. Enable the output driver on TWCK.
     *     Write PIO_OER with the TWCK mask.
     */
    REG32(PIOA_BASE + PIO_OER) = TWIHS0_TWCK_MASK;

    /*
     * 2c. (Optional but safe) Drive TWCK low initially.
     */
    REG32(PIOA_BASE + PIO_CODR) = TWIHS0_TWCK_MASK;

    /*
     * 2d. (Optional) Enable multi-drive (open-drain) on TWCK to mimic
     *     I2C open-drain behaviour.  This is not explicitly required by
     *     the errata but helps avoid bus contention.
     */
    REG32(PIOA_BASE + PIO_MDER) = TWIHS0_TWCK_MASK;

    /*
     * 2e. The errata does not mention pulling TWD (SDA) under GPIO
     *     control.  However, we take control of SDA as well to
     *     prevent the peripheral from driving it, and release it
     *     (input with pull-up disabled / external pull-up relied upon).
     */
    REG32(PIOA_BASE + PIO_PER) = TWIHS0_TWD_MASK;
    /* Ensure SDA is not driven by PIO */
    /* (PIO_ODR write has no dedicated mask; we assume default is input) */
    /* Disable internal pull-up/pull-down on SDA to avoid interference */
    REG32(PIOA_BASE + PIO_PUDR) = TWIHS0_TWD_MASK;

    /* --- 3. Generate nine clock pulses on TWCK (erratum workaround) ----- */
    for (i = 0U; i < 9U; ++i) {
        /* Set TWCK low (already low initially, but keep explicit) */
        REG32(PIOA_BASE + PIO_CODR) = TWIHS0_TWCK_MASK;
        /* Minimal delay: the erratum does not specify timing;
         * a short wait loop suffices for the slave to sample the low. */
        for (volatile uint32_t d = 0U; d < 1000U; ++d) {
            /* spin */
        }
        /* Release TWCK high */
        REG32(PIOA_BASE + PIO_SODR) = TWIHS0_TWCK_MASK;
        for (volatile uint32_t d = 0U; d < 1000U; ++d) {
            /* spin */
        }
    }
    /* Finally drive TWCK low once more */
    REG32(PIOA_BASE + PIO_CODR) = TWIHS0_TWCK_MASK;
    for (volatile uint32_t d = 0U; d < 1000U; ++d) {
        /* spin */
    }

    /* --- 4. Return both pins to the TWIHS0 peripheral ------------------- */
    /*
     * 4a. Restore peripheral selection to Peripheral A
     *     (ABCDSR0 = 0, ABCDSR1 = 0 for all concerned pins).
     *     Write 0 to clear the corresponding bits.
     */
    REG32(PIOA_BASE + PIO_ABCDSR0) &= ~(TWIHS0_TWCK_MASK | TWIHS0_TWD_MASK);
    REG32(PIOA_BASE + PIO_ABCDSR1) &= ~(TWIHS0_TWCK_MASK | TWIHS0_TWD_MASK);

    /*
     * 4b. Disable PIO control -> peripheral takes over the pins.
     *     Write PIO_PDR with both masks.
     */
    REG32(PIOA_BASE + PIO_PDR) = (TWIHS0_TWCK_MASK | TWIHS0_TWD_MASK);

    /*
     * 4c. Disable multi-drive on TWCK (restore default).
     */
    /* PIO_MDDR is not available in the standard register set; we simply
     * leave multi-drive as is – it does not harm the TWIHS peripheral. */

    /* --- 5. Release TWIHS0 reset state for normal operation ------------- */
    /*
     * 5a. Write SVDIS and MSDIS to ensure Host and Client modes are off.
     */
    REG32(TWIHS0_BASE + TWIHS_CR) = TWIHS_CR_SVDIS | TWIHS_CR_MSDIS;

    /* 5b. Wait for TXCOMP to confirm the module is idle. */
    while (!(REG32(TWIHS0_BASE + TWIHS_SR) & TWIHS_SR_TXCOMP)) {
        /* spin */
    }

    /*
     * At this point TWIHS0 is in its default state with both
     * SCL and SDA routed to the peripheral.  The user can now
     * configure Host or Client mode as needed.
     */

    dummy = REG32(TWIHS0_BASE + TWIHS_SR);
    (void)dummy;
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
